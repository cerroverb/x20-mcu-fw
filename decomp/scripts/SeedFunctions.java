// Disassemble and create a function at every address listed in the argument file (one hex address per line),
// for code reached only through pointer tables. Prints how many were new.
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import java.nio.file.Files;
import java.nio.file.Path;

public class SeedFunctions extends GhidraScript {
	@Override
	protected void run() throws Exception {
		int created = 0;
		for (String line : Files.readAllLines(Path.of(getScriptArgs()[0]))) {
			if (line.isBlank()) continue;
			Address a = toAddr(Long.parseLong(line.trim(), 16));
			if (getInstructionAt(a) == null) new DisassembleCommand(a, null, true).applyTo(currentProgram, monitor);
			if (getFunctionAt(a) == null && getInstructionAt(a) != null
					&& new CreateFunctionCmd(a).applyTo(currentProgram, monitor)) created++;
		}
		println("SEEDED " + created);
	}
}
