// Disassemble every per-tick routine from its entry and report bytes Ghidra's NDS32 module cannot decode.
// Args: list of hex entry addresses. Output: one line per entry, then the undecodable addresses.
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.Instruction;

public class CheckDecode extends GhidraScript {
	@Override
	protected void run() throws Exception {
		String[] args = getScriptArgs();
		int bad = 0;
		for (String a : args) {
			Address entry = toAddr(Long.parseLong(a, 16));
			DisassembleCommand cmd = new DisassembleCommand(entry, null, true);
			cmd.applyTo(currentProgram, monitor);
			AddressSet set = cmd.getDisassembledAddressSet();
			int count = 0;
			for (Instruction ins : currentProgram.getListing().getInstructions(set, true)) {
				count++;
			}
			println(String.format("entry %s instructions %d", a, count));
		}
		var it = currentProgram.getBookmarkManager().getBookmarksIterator("Error");
		while (it.hasNext()) {
			var bm = it.next();
			println("DECODE-ERROR " + bm.getAddress() + " " + bm.getComment());
			bad++;
		}
		println("decode errors " + bad);
	}
}
