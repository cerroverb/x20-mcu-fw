// Emulate one firmware routine for many argument sets and print result and instruction count per call.
// Args: <entry hex> <input file>. Input file: one call per line, up to 6 decimal or 0x arguments (r0..r5).
// Optional lines "mem ADDR BYTE..." set RAM bytes before the following calls.
// Output: "IN <args> OUT r0=<v> steps=<n>" per call.
import ghidra.app.emulator.EmulatorHelper;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import java.math.BigInteger;
import java.nio.file.Files;
import java.nio.file.Path;

public class EmuCall extends GhidraScript {
	private static final long RETURN_ADDR = 0x1fff0L;   // inside the image, never executed
	private static final long STACK_TOP = 0x83f00L;
	private static final int MAX_STEPS = 200000;

	@Override
	protected void run() throws Exception {
		String[] args = getScriptArgs();
		long entry = Long.parseLong(args[0], 16);
		EmulatorHelper emu = new EmulatorHelper(currentProgram);
		try {
			for (String line : Files.readAllLines(Path.of(args[1]))) {
				line = line.trim();
				if (line.isEmpty() || line.startsWith("#")) continue;
				String[] f = line.split("\\s+");
				if (f[0].equals("mem")) {
					long a = Long.decode(f[1]);
					byte[] b = new byte[f.length - 2];
					for (int i = 2; i < f.length; i++) b[i - 2] = (byte) Long.decode(f[i]).intValue();
					emu.writeMemory(toAddr(a), b);
					continue;
				}
				for (int i = 0; i < f.length && i < 6; i++)
					emu.writeRegister("a" + i, BigInteger.valueOf(Long.decode(f[i]) & 0xffffffffL));
				emu.writeRegister("sp", BigInteger.valueOf(STACK_TOP));
				emu.writeRegister("gp", BigInteger.valueOf(0x80000L));
				emu.writeRegister("lp", BigInteger.valueOf(RETURN_ADDR));
				emu.writeRegister(emu.getPCRegister(), BigInteger.valueOf(entry));
				Address ret = toAddr(RETURN_ADDR);
				int steps = 0;
				String err = "";
				while (steps < MAX_STEPS) {
					if (emu.getExecutionAddress().equals(ret)) break;
					if (popIfPop25(emu)) { steps++; continue; }
					if (!emu.step(monitor)) { err = " ERR " + emu.getLastError(); break; }
					steps++;
				}
				long r0 = emu.readRegister("a0").longValue() & 0xffffffffL;
				println("IN " + line + " OUT r0=" + r0 + " steps=" + steps + err);
			}
		} finally {
			emu.dispose();
		}
	}

	/* Ghidra 12.2's NDS32 pop25 reads every register from the same stack slot and adds the stack
	 * adjustment after the loads. Execute pop25 here instead: sp += imm8u, lmw.bim r6..Re, fp, gp, lp; ret. */
	private boolean popIfPop25(EmulatorHelper emu) throws Exception {
		long pc = emu.getExecutionAddress().getOffset();
		byte[] b = emu.readMemory(toAddr(pc), 2);
		int hw = ((b[0] & 0xff) << 8) | (b[1] & 0xff);
		if ((hw & 0xff80) != 0xfc80) return false;
		int re2 = (hw >> 5) & 3;
		int imm = (hw & 0x1f) << 3;
		int last = new int[] { 6, 8, 10, 14 }[re2];
		long addr = emu.readRegister("sp").longValue() + imm;
		String[] sregs = { "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "s8" };
		for (int r = 6; r <= last; r++) { emu.writeRegister(sregs[r - 6], BigInteger.valueOf(load32(emu, addr))); addr += 4; }
		for (String r : new String[] { "fp", "gp", "lp" }) { emu.writeRegister(r, BigInteger.valueOf(load32(emu, addr))); addr += 4; }
		emu.writeRegister("sp", BigInteger.valueOf(addr));
		emu.writeRegister(emu.getPCRegister(), emu.readRegister("lp"));
		return true;
	}

	private long load32(EmulatorHelper emu, long a) throws Exception {
		byte[] m = emu.readMemory(toAddr(a), 4);
		return (m[0] & 0xffL) | (m[1] & 0xffL) << 8 | (m[2] & 0xffL) << 16 | (m[3] & 0xffL) << 24;
	}
}
