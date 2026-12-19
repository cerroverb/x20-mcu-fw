// Map the per-unit and settings flash 0x3c000-0x3ffff from a full-chip dump file (arg 1) into the program.
import ghidra.app.script.GhidraScript;
import java.io.ByteArrayInputStream;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.Arrays;

public class MapFlashData extends GhidraScript {
	@Override
	protected void run() throws Exception {
		byte[] dump = Files.readAllBytes(Path.of(getScriptArgs()[0]));
		byte[] data = Arrays.copyOfRange(dump, 0x3c000, 0x40000);
		var mem = currentProgram.getMemory();
		if (mem.getBlock(toAddr(0x3c000L)) == null) {
			var b = mem.createInitializedBlock("FLASHDATA", toAddr(0x3c000L), new ByteArrayInputStream(data), data.length, monitor, false);
			b.setRead(true); b.setWrite(true);
			println("mapped FLASHDATA");
		}
	}
}
