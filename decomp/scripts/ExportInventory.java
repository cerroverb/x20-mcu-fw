// Write one line per function: entry, body address ranges, body size, callers, callees, RAM and peripheral addresses read or written.
// Args: <output file>. Also creates functions at every call target that has none yet (objdump jal targets).
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.symbol.Reference;
import java.io.PrintWriter;
import java.util.TreeSet;

public class ExportInventory extends GhidraScript {
	@Override
	protected void run() throws Exception {
		for (Instruction ins : currentProgram.getListing().getInstructions(true)) {
			if (!ins.getFlowType().isCall()) continue;
			for (Address to : ins.getFlows())
				if (getFunctionAt(to) == null && getInstructionAt(to) != null)
					new CreateFunctionCmd(to).applyTo(currentProgram, monitor);
		}
		try (PrintWriter out = new PrintWriter(getScriptArgs()[0])) {
			for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
				TreeSet<String> callees = new TreeSet<>(), ram = new TreeSet<>(), periph = new TreeSet<>();
				for (Function c : f.getCalledFunctions(monitor)) callees.add(c.getEntryPoint().toString());
				for (Instruction ins : currentProgram.getListing().getInstructions(f.getBody(), true))
					for (Reference r : ins.getReferencesFrom()) {
						long a = r.getToAddress().getOffset();
						if (a >= 0x80000 && a < 0x84000) ram.add(Long.toHexString(a));
						else if (a >= 0xf00000) periph.add(Long.toHexString(a));
					}
				out.printf("%s body=%s size=%d callers=%d callees=%s ram=%s periph=%s%n", f.getEntryPoint(), f.getBody().toString().replace(" ", ""),
						f.getBody().getNumAddresses(), f.getCallingFunctions(monitor).size(), callees, ram, periph);
			}
		}
	}
}
