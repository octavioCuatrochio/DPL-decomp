// Gives every function with an "unknown" calling convention the compiler spec's
// default one (__stdcall on r5900). The STABS importer locks parameter storage
// but leaves the convention unknown, so the decompiler warns
// ("Unknown calling convention -- yet parameter storage is locked") and
// doesn't know which registers a call preserves or kills, which produces
// extraout_* / in_* artefacts around calls.
//@category PS2

import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;

public class SetDefaultCallingConvention extends GhidraScript {
	@Override
	public void run() throws Exception {
		String def = currentProgram.getCompilerSpec().getDefaultCallingConvention().getName();
		int changed = 0, total = 0;
		for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
			monitor.checkCancelled();
			total++;
			String cc = f.getCallingConventionName();
			if (cc == null || Function.UNKNOWN_CALLING_CONVENTION_STRING.equals(cc)) {
				f.setCallingConvention(def);
				changed++;
			}
		}
		println("SetDefaultCallingConvention: " + changed + " of " + total +
			" functions set to " + def);
	}
}
