// Writes the decompiler debug XML (replayable with decomp_dbg) for a function.
// Args: address outfile
//@category PS2
import java.io.File;
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
public class DumpDecompilerXml extends GhidraScript {
	@Override
	public void run() throws Exception {
		String[] a = getScriptArgs();
		DecompInterface d = new DecompInterface();
		DecompileOptions o = new DecompileOptions();
		o.grabFromProgram(currentProgram);
		d.setOptions(o);
		d.openProgram(currentProgram);
		d.enableDebug(new File(a[1]));
		DecompileResults r = d.decompileFunction(getFunctionAt(toAddr(a[0])), 120, monitor);
		println("done: " + r.decompileCompleted() + " " + r.getErrorMessage());
		d.dispose();
	}
}
