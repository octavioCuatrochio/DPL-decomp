// Exports the whole program with Ghidra's C/C++ exporter: one header with every
// data type, global and function prototype, and one .c file with every
// decompiled function body. This is the starting point for compilable output.
// Usage (headless): -postScript ExportCompilableC.java /path/to/dpl.c
//@category PS2

import java.io.File;
import java.util.List;

import ghidra.app.script.GhidraScript;
import ghidra.app.util.Option;
import ghidra.app.util.exporter.CppExporter;

public class ExportCompilableC extends GhidraScript {
	@Override
	public void run() throws Exception {
		String out = getScriptArgs().length > 0 ? getScriptArgs()[0] : askString("Output .c", "");
		CppExporter exporter = new CppExporter();
		List<Option> options = exporter.getOptions(() -> currentProgram);
		for (Option o : options) {
			switch (o.getName()) {
				case CppExporter.CREATE_C_FILE, CppExporter.CREATE_HEADER_FILE,
						CppExporter.EMIT_TYPE_DEFINITONS, CppExporter.EMIT_REFERENCED_GLOBALS,
						CppExporter.USE_CPP_STYLE_COMMENTS -> o.setValue(Boolean.TRUE);
				default -> {
				}
			}
			println("CppExporter option: " + o.getName() + " = " + o.getValue());
		}
		exporter.setOptions(options);
		boolean ok = exporter.export(new File(out), currentProgram, null, monitor);
		println("ExportCompilableC: " + (ok ? "OK" : "FAILED") + " -> " + out);
	}
}
