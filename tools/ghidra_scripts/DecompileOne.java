// Prints the decompiled C of the functions at the given addresses.
//@category PS2
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
public class DecompileOne extends GhidraScript {
	@Override
	public void run() throws Exception {
		DecompInterface d = new DecompInterface();
		d.openProgram(currentProgram);
		for (String a : getScriptArgs()) {
			DecompileResults r = d.decompileFunction(getFunctionAt(toAddr(a)), 120, monitor);
			println("==== " + a + (r.decompileCompleted() ? "" : " FAILED: " + r.getErrorMessage()) + "\n" +
				(r.getDecompiledFunction() == null ? "" : r.getDecompiledFunction().getC()));
		}
		d.dispose();
	}
}
