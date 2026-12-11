// Runs the ghidra-emotionengine-reloaded STABS importer against an ELF on disk.
// Needed when the .mdebug section is not mapped into memory, so the STABS
// analyzer never enables itself.
// Usage (headless): -preScript RunStabsImport.java "/path/to/ELF"
// With no argument it uses the program's original executable path.
//@category PS2

import java.io.File;
import java.lang.reflect.Field;

import ghidra.app.script.GhidraScript;
import ghidra.app.util.importer.MessageLog;
import ghidra.emotionengine.symboltable.StabsImporter;

public class RunStabsImport extends GhidraScript {

	@Override
	public void run() throws Exception {
		String[] args = getScriptArgs();
		String elf = args.length > 0 ? args[0] : currentProgram.getExecutablePath();
		if (elf == null || !new File(elf).isFile()) {
			printerr("ELF not found: " + elf);
			return;
		}

		StabsImporter.ImportOptions opts = new StabsImporter.ImportOptions();
		Field f = StabsImporter.ImportOptions.class.getDeclaredField("overrideElfPath");
		f.setAccessible(true);
		f.set(opts, elf);
		// Optional 2nd argument: pre-generated (and fixed) stdump JSON to use
		// instead of running stdump on the ELF.
		if (args.length > 1 && !args[1].isEmpty()) {
			Field j = StabsImporter.ImportOptions.class.getDeclaredField("overrideJsonPath");
			j.setAccessible(true);
			j.set(opts, args[1]);
			println("Using STABS JSON: " + args[1]);
		}

		MessageLog log = new MessageLog();
		StabsImporter importer = new StabsImporter(currentProgram, opts, monitor, log);
		boolean ok;
		try {
			ok = importer.doImport();
		}
		finally {
			importer.cleanupTemporaryFiles();
		}
		println("STABS import from " + elf + ": " + (ok ? "OK" : "FAILED"));
		if (log.hasMessages()) {
			println(log.toString());
		}
		println("Functions now in program: " +
			currentProgram.getFunctionManager().getFunctionCount());
	}
}
