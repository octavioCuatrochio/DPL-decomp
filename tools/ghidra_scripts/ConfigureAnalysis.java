// Pre-script: analysis options for this STABS-symbolized PS2 ELF.
//  - Apply Data Archives off: linking generic_clib makes Ghidra 12.2 fail to
//    reopen the program ("Attempted to modify sorted datatypes without write lock").
//  - Decompiler Parameter ID off: STABS already gives exact signatures; this
//    analyzer is slow and the extension README names it as a cause of
//    decompile failures.
//@category PS2

import java.util.Map;

import ghidra.app.script.GhidraScript;

public class ConfigureAnalysis extends GhidraScript {
	private static final String[][] OPTIONS = {
		{ "Apply Data Archives", "false" },
		{ "Decompiler Parameter ID", "false" },
		// Names are GCC 2.x style (Name__Q27physics9line_test...). The modern
		// demangler skips them, leaving ~80% of functions mangled and outside
		// their classes. Use the deprecated (v2.24) demangler in GNU format.
		{ "Demangler GNU.Use Deprecated Demangler", "true" },
		{ "Demangler GNU.Demangler Format", "GNU" },
		{ "Demangler GNU.Demangle Only Known Mangled Symbols", "false" },
		// Rename only: STABS signatures are exact, the demangled ones are not.
		{ "Demangler GNU.Apply Function Signatures", "false" },
		{ "Demangler GNU.Apply Function Calling Conventions", "false" },
	};

	@Override
	public void run() throws Exception {
		for (String[] o : OPTIONS) {
			setAnalysisOption(currentProgram, o[0], o[1]);
		}
		Map<String, String> now = getCurrentAnalysisOptionsAndValues(currentProgram);
		for (String[] o : OPTIONS) {
			println("ConfigureAnalysis: " + o[0] + " = " + now.get(o[0]));
		}
	}
}
