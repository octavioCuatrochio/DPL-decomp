// Decompiles the functions listed in a file (one hex address per line) with the round-8 options
// (CCCDecompileAllParallel) and writes them in FUNCTIONS.txt format. Args: <address list> <output> [timeout]
//@category PS2
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import java.io.*;
import java.nio.file.*;

public class DecompileList extends GhidraScript {
	@Override
	public void run() throws Exception {
		String[] a = getScriptArgs();
		int timeout = a.length > 2 ? Integer.parseInt(a[2]) : 120;
		DecompInterface ifc = new DecompInterface();
		DecompileOptions opts = new DecompileOptions();
		opts.grabFromProgram(currentProgram);
		ifc.setOptions(opts);
		ifc.toggleCCode(true);
		ifc.toggleSyntaxTree(true);
		ifc.setSimplificationStyle("decompile");
		ifc.openProgram(currentProgram);
		int ok = 0, bad = 0;
		try (Writer w = new BufferedWriter(new FileWriter(a[1]))) {
			for (String line : Files.readAllLines(Paths.get(a[0]))) {
				String s = line.trim().split("\\s+")[0];
				if (s.isEmpty()) continue;
				Function f = getFunctionAt(toAddr(Long.parseLong(s, 16)));
				if (f == null) { bad++; continue; }
				DecompileResults r = ifc.decompileFunction(f, timeout, monitor);
				DecompiledFunction df = r.getDecompiledFunction();
				if (df == null || df.getC() == null || df.getC().isBlank()) { bad++; continue; }
				w.write("@function " + Long.toHexString(f.getEntryPoint().getOffset()) + "\n" + df.getC() + "\n");
				ok++;
			}
		}
		ifc.dispose();
		println("DecompileList OK: " + ok + ", failed: " + bad);
	}
}
