// Print Ghidra's decoding and p-code of the instructions at the given hex addresses.
import ghidra.app.script.GhidraScript;
import ghidra.app.util.PseudoDisassembler;

public class ShowInsn extends GhidraScript {
	@Override
	protected void run() throws Exception {
		PseudoDisassembler pd = new PseudoDisassembler(currentProgram);
		for (String a : getScriptArgs()) {
			var ins = pd.disassemble(toAddr(Long.parseLong(a, 16)));
			println("INSN " + a + " " + ins + " len=" + ins.getLength());
			for (var op : ins.getPcode()) println("  PCODE " + op);
		}
	}
}
