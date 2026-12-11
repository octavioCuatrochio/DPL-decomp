// Parallel version of ccc's CCCDecompileAllFunctions: decompiles every function
// and writes a FUNCTIONS.txt that uncc can read ("@function <hex addr>" + C code).
// Also writes <output>.errors.tsv listing functions that failed or timed out.
// Usage (headless): -postScript CCCDecompileAllParallel.java /path/FUNCTIONS.txt [timeoutSecs]
//@category CCC

import java.io.FileWriter;
import java.util.*;

import ghidra.app.decompiler.*;
import ghidra.app.decompiler.parallel.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.util.task.TaskMonitor;

public class CCCDecompileAllParallel extends GhidraScript {

	@Override
	public void run() throws Exception {
		String[] args = getScriptArgs();
		String outputPath = args.length > 0 ? args[0] : askString("Output file", "");
		int timeout = args.length > 1 ? Integer.parseInt(args[1]) : 120;

		List<Function> functions = new ArrayList<>();
		for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
			if (!f.isThunk() && !f.isExternal()) {
				functions.add(f);
			}
		}
		println("Decompiling " + functions.size() + " functions");

		DecompileConfigurer configurer = ifc -> {
			DecompileOptions opts = new DecompileOptions();
			opts.grabFromProgram(currentProgram);
			ifc.setOptions(opts);
			ifc.toggleCCode(true);
			ifc.toggleSyntaxTree(true);
			ifc.setSimplificationStyle("decompile");
		};

		DecompilerCallback<String[]> callback =
			new DecompilerCallback<>(currentProgram, configurer) {
				@Override
				public String[] process(DecompileResults results, TaskMonitor m) {
					Function f = results.getFunction();
					String addr = Long.toHexString(f.getEntryPoint().getOffset());
					DecompiledFunction df = results.getDecompiledFunction();
					if (df == null || df.getC() == null || df.getC().isBlank()) {
						String err = results.getErrorMessage();
						return new String[] { addr, null, f.getName(true),
							err == null ? "no output" : err.replace('\n', ' ').trim() };
					}
					return new String[] { addr, df.getC(), f.getName(true), null };
				}
			};
		callback.setTimeout(timeout);

		List<String[]> out;
		try {
			out = ParallelDecompiler.decompileFunctions(callback, functions, monitor);
		}
		finally {
			callback.dispose();
		}

		out = new ArrayList<>(out);
		out.removeIf(Objects::isNull);
		out.sort(Comparator.comparingLong(r -> Long.parseUnsignedLong(r[0], 16)));
		int ok = 0, bad = 0;
		try (FileWriter w = new FileWriter(outputPath);
				FileWriter e = new FileWriter(outputPath + ".errors.tsv")) {
			e.write("address\tfunction\terror\n");
			for (String[] r : out) {
				if (r[1] != null) {
					w.write("@function " + r[0] + "\n" + r[1] + "\n");
					ok++;
				}
				else {
					e.write(r[0] + "\t" + r[2] + "\t" + r[3] + "\n");
					bad++;
				}
			}
		}
		println("Decompiled OK: " + ok + ", failed: " + bad + " -> " + outputPath);
	}
}
