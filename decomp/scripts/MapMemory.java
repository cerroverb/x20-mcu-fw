// Add the controller's RAM and peripheral windows to the program so the emulator can use them.
import ghidra.app.script.GhidraScript;

public class MapMemory extends GhidraScript {
	@Override
	protected void run() throws Exception {
		var mem = currentProgram.getMemory();
		long[][] blocks = { { 0x80000L, 0x4000L }, { 0xf01000L, 0x2000L } };
		String[] names = { "RAM", "PERIPH" };
		for (int i = 0; i < blocks.length; i++) {
			if (mem.getBlock(toAddr(blocks[i][0])) == null) {
				var b = mem.createInitializedBlock(names[i], toAddr(blocks[i][0]), blocks[i][1], (byte) 0, monitor, false);
				b.setRead(true); b.setWrite(true); b.setExecute(false);
				println("mapped " + names[i]);
			}
		}
	}
}
