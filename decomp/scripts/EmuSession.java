// Run a sequence of firmware calls in one emulator session with shared RAM.
// Args: <session file>. Commands, one per line:
//   mem ADDR B0 B1 ...        write bytes
//   copy DST SRC LEN          copy bytes (e.g. flash defaults into RAM)
//   adc V1 V2 ...             queue 12-bit ADC samples (each sample is read as two SPI bytes, MSB first)
//   call ENTRY [A0..A5]       run ENTRY with arguments until it returns; prints steps, divisions, r0
//   profile ENTRY [A0..A5]    as call, plus one PROF line per routine ENTRY calls directly (steps and divisions
//                             including everything that routine calls)
//   root ADDR                 later profile commands attribute to the direct callees of ADDR instead of ENTRY
//   dump ADDR LEN             print bytes
// SPI status 0xf02603 always reads 0x02 (transfer done, not busy). SPI data 0xf02600 returns queued bytes.
import ghidra.app.emulator.EmulatorHelper;
import ghidra.app.emulator.MemoryAccessFilter;
import ghidra.pcode.emulate.BreakCallBack;
import ghidra.pcode.pcoderaw.PcodeOpRaw;
import java.util.HashSet;
import java.util.Set;
import ghidra.app.script.GhidraScript;
import ghidra.app.util.PseudoDisassembler;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSpace;
import ghidra.program.model.listing.Instruction;
import java.math.BigInteger;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayDeque;
import java.util.Map;
import java.util.TreeMap;

public class EmuSession extends GhidraScript {
	private static final long RETURN_ADDR = 0x1fff0L;
	private static final long STACK_TOP = 0x83f00L;
	private static final int MAX_STEPS = 3000000;
	private final ArrayDeque<Integer> spiBytes = new ArrayDeque<>();
	private long profileRoot = -1;

	private class SpiFilter extends MemoryAccessFilter {
		@Override
		protected void processRead(AddressSpace space, long off, int size, byte[] values) {
			if (off == 0xf02603L && size == 1) values[0] = 0x02;
			if (off == 0xf02600L && size == 1) values[0] = (byte) (spiBytes.isEmpty() ? 0 : spiBytes.poll().intValue());
		}
		@Override
		protected void processWrite(AddressSpace space, long off, int size, byte[] values) { }
	}

	@Override
	protected void run() throws Exception {
		EmulatorHelper emu = new EmulatorHelper(currentProgram);
		emu.getEmulator().addMemoryAccessFilter(new SpiFilter());
		final Set<String> seen = new HashSet<>();
		/* Barriers, interrupt enable and system register moves are not modelled: no-op, outputs read 0. */
		emu.registerDefaultCallOtherCallback(new BreakCallBack() {
			@Override
			public boolean pcodeCallback(PcodeOpRaw op) {
				String name = ((ghidra.app.plugin.processors.sleigh.SleighLanguage) currentProgram.getLanguage()).getUserDefinedOpName((int) op.getInput(0).getOffset());
				if (seen.add(name)) println("CALLOTHER " + name);
				if (op.getOutput() != null) emulate.getMemoryState().setValue(op.getOutput(), 0);
				return true;
			}
		});
		try {
			for (String line : Files.readAllLines(Path.of(getScriptArgs()[0]))) {
				line = line.trim();
				if (line.isEmpty() || line.startsWith("#")) continue;
				String[] f = line.split("\\s+");
				switch (f[0]) {
				case "mem": {
					byte[] b = new byte[f.length - 2];
					for (int i = 2; i < f.length; i++) b[i - 2] = (byte) Long.decode(f[i]).intValue();
					emu.writeMemory(toAddr(Long.decode(f[1])), b);
					break;
				}
				case "copy":
					emu.writeMemory(toAddr(Long.decode(f[1])), emu.readMemory(toAddr(Long.decode(f[2])), Integer.decode(f[3])));
					break;
				case "adc":
					for (int i = 1; i < f.length; i++) { int v = Integer.decode(f[i]); spiBytes.add((v >> 8) & 0x0f); spiBytes.add(v & 0xff); }
					break;
				case "dump": {
					byte[] m = emu.readMemory(toAddr(Long.decode(f[1])), Integer.decode(f[2]));
					StringBuilder h = new StringBuilder();
					for (byte x : m) h.append(String.format("%02x ", x));
					println("DUMP " + f[1] + " " + h);
					break;
				}
				case "call":
					call(emu, f, line, false);
					break;
				case "profile":
					call(emu, f, line, true);
					break;
				case "root":
					profileRoot = Long.decode(f[1]);
					break;
				default:
					println("UNKNOWN " + line);
				}
			}
		} finally {
			emu.dispose();
		}
	}

	private void call(EmulatorHelper emu, String[] f, String line, boolean profile) throws Exception {
		long entry = Long.decode(f[1]);
		for (int i = 2; i < f.length && i < 8; i++)
			emu.writeRegister("a" + (i - 2), BigInteger.valueOf(Long.decode(f[i]) & 0xffffffffL));
		emu.writeRegister("sp", BigInteger.valueOf(STACK_TOP));
		emu.writeRegister("gp", BigInteger.valueOf(0x80000L));
		emu.writeRegister("lp", BigInteger.valueOf(RETURN_ADDR));
		emu.writeRegister(emu.getPCRegister(), BigInteger.valueOf(entry));
		Address ret = toAddr(RETURN_ADDR);
		PseudoDisassembler pseudo = new PseudoDisassembler(currentProgram);
		int steps = 0, divs = 0, muls = 0;
		Map<String, Integer> byMnemonic = new TreeMap<>();
		String err = "";
		/* Direct callees of ENTRY: each is open from its call until execution reaches the call's fall-through. */
		Map<String, int[]> byCallee = new TreeMap<>();
		String openCallee = null;
		long openReturn = -1;
		long rootReturn = profileRoot < 0 ? RETURN_ADDR : -1;
		while (steps < MAX_STEPS) {
			Address pc = emu.getExecutionAddress();
			if (pc.equals(ret)) break;
			if (pc.getOffset() == openReturn) openCallee = null;
			if (openCallee == null && pc.getOffset() == rootReturn) rootReturn = -1;
			if (openCallee == null && pc.getOffset() == profileRoot) rootReturn = emu.readRegister("lp").longValue();
			Instruction ins = currentProgram.getListing().getInstructionAt(pc);
			if (ins == null) ins = pseudo.disassemble(pc);
			String mn = ins.getMnemonicString();
			boolean div = mn.startsWith("div");
			if (div) divs++;
			if (mn.startsWith("mul") || mn.startsWith("madd")) muls++;
			byMnemonic.merge(mn, 1, Integer::sum);
			if (profile && rootReturn >= 0 && openCallee == null && ins.getFlowType().isCall()) {
				Address[] to = ins.getFlows();
				openCallee = (to.length > 0 ? to[0] : pc) + " from " + pc;
				openReturn = pc.getOffset() + ins.getLength();
			}
			if (openCallee != null) {
				int[] c = byCallee.computeIfAbsent(openCallee, k -> new int[2]);
				c[0]++;
				if (div) c[1]++;
			}
			if (popIfPop25(emu) || pushIfPush25(emu)) { steps++; continue; }
			if (!emu.step(monitor)) { err = " ERR " + emu.getLastError(); break; }
			steps++;
		}
		long r0 = emu.readRegister("a0").longValue() & 0xffffffffL;
		println("CALL " + line + " | r0=" + r0 + " steps=" + steps + " div=" + divs + " mul=" + muls + err);
		for (Map.Entry<String, int[]> e : byCallee.entrySet())
			println("PROF " + e.getKey() + " | steps=" + e.getValue()[0] + " div=" + e.getValue()[1]);
	}

	/* Ghidra 12.2's NDS32 pop25 is wrong; execute it here: sp += imm8u, lmw.bim r6..Re, fp, gp, lp; ret. */
	private boolean popIfPop25(EmulatorHelper emu) throws Exception {
		long pc = emu.getExecutionAddress().getOffset();
		byte[] b = emu.readMemory(toAddr(pc), 2);
		int hw = ((b[0] & 0xff) << 8) | (b[1] & 0xff);
		if ((hw & 0xff80) != 0xfc80) return false;
		int last = new int[] { 6, 8, 10, 14 }[(hw >> 5) & 3];
		long addr = emu.readRegister("sp").longValue() + ((hw & 0x1f) << 3);
		String[] sregs = { "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "s8" };
		for (int r = 6; r <= last; r++) { emu.writeRegister(sregs[r - 6], BigInteger.valueOf(load32(emu, addr))); addr += 4; }
		for (String r : new String[] { "fp", "gp", "lp" }) { emu.writeRegister(r, BigInteger.valueOf(load32(emu, addr))); addr += 4; }
		emu.writeRegister("sp", BigInteger.valueOf(addr));
		emu.writeRegister(emu.getPCRegister(), emu.readRegister("lp"));
		return true;
	}

	/* Ghidra 12.2's NDS32 push25 tests the value of r6 instead of the Re field and then overwrites r8.
	 * Execute push25 here: smw.adm r6..Re, fp, gp, lp; sp -= imm8u; r8 = pc & ~3 only when Re >= r8. */
	private boolean pushIfPush25(EmulatorHelper emu) throws Exception {
		long pc = emu.getExecutionAddress().getOffset();
		byte[] b = emu.readMemory(toAddr(pc), 2);
		int hw = ((b[0] & 0xff) << 8) | (b[1] & 0xff);
		if ((hw & 0xff80) != 0xfc00) return false;
		int re2 = (hw >> 5) & 3;
		int last = new int[] { 6, 8, 10, 14 }[re2];
		String[] sregs = { "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "s8" };
		java.util.List<String> regs = new java.util.ArrayList<>();
		for (int r = 6; r <= last; r++) regs.add(sregs[r - 6]);
		regs.add("fp"); regs.add("gp"); regs.add("lp");
		long sp = emu.readRegister("sp").longValue();
		long addr = sp - 4L * regs.size();
		for (String r : regs) { store32(emu, addr, emu.readRegister(r).longValue()); addr += 4; }
		emu.writeRegister("sp", BigInteger.valueOf(sp - 4L * regs.size() - ((hw & 0x1f) << 3)));
		if (re2 >= 1) emu.writeRegister("s2", BigInteger.valueOf(pc & ~3L));
		emu.writeRegister(emu.getPCRegister(), BigInteger.valueOf(pc + 2));
		return true;
	}

	private void store32(EmulatorHelper emu, long a, long v) throws Exception {
		emu.writeMemory(toAddr(a), new byte[] { (byte) v, (byte) (v >> 8), (byte) (v >> 16), (byte) (v >> 24) });
	}

	private long load32(EmulatorHelper emu, long a) throws Exception {
		byte[] m = emu.readMemory(toAddr(a), 4);
		return (m[0] & 0xffL) | (m[1] & 0xffL) << 8 | (m[2] & 0xffL) << 16 | (m[3] & 0xffL) << 24;
	}
}
