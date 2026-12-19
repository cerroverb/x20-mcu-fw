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

public class EmuTrace2 extends GhidraScript {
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
					if (!emu.step(monitor)) { err = " ERR " + emu.getLastError(); break; }
					steps++; if (steps < 4 || steps > 24 && steps < 30) { long s=emu.readRegister("sp").longValue(); byte[] m=emu.readMemory(toAddr(s), 16); StringBuilder h=new StringBuilder(); for (byte x: m) h.append(String.format("%02x ", x)); println("PC " + emu.getExecutionAddress() + " sp=" + Long.toHexString(s) + " lp=" + emu.readRegister("lp").toString(16) + " mem " + h); }
				}
				long r0 = emu.readRegister("a0").longValue() & 0xffffffffL;
				println("IN " + line + " OUT r0=" + r0 + " steps=" + steps + err);
			}
		} finally {
			emu.dispose();
		}
	}
}
