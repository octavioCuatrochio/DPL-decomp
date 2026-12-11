// Pre-script: turn off the "Apply Data Archives" analyzer.
// Linking the program to generic_clib makes Ghidra 12.2 fail to reopen this
// program ("Attempted to modify sorted datatypes without write lock"), because
// it re-syncs archive types against the STABS-imported ones on open.
//@category PS2

import ghidra.app.script.GhidraScript;

public class DisableDataArchives extends GhidraScript {
	@Override
	public void run() throws Exception {
		setAnalysisOption(currentProgram, "Apply Data Archives", "false");
		println("Apply Data Archives: " +
			getCurrentAnalysisOptionsAndValues(currentProgram).get("Apply Data Archives"));
	}
}
