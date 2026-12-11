// For every function (or the addresses in a list file): decompile with the round-8 options and write, per local
// variable of the decompiled C, its storage and the pcs where its instances are defined and read.
// One line per (function, variable, storage):
//   addr \t c_sha1 \t name \t storage \t size \t pcs (comma-separated hex)
// storage: a register name, "stack:<offset>", or "other". c_sha1 is the SHA-1 of the decompiled C, so a consumer
// can check the variable names belong to the same text it translates.
// Args: <output> [address list file | -] [timeout]
//@category PS2
import ghidra.app.decompiler.*;
import ghidra.app.decompiler.parallel.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.Function;
import ghidra.program.model.pcode.*;
import ghidra.util.task.TaskMonitor;
import java.io.*;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.security.MessageDigest;
import java.util.*;

public class DumpVarStorage extends GhidraScript {
	@Override
	public void run() throws Exception {
		String[] a = getScriptArgs();
		String out = a[0];
		int timeout = a.length > 2 ? Integer.parseInt(a[2]) : 120;
		List<Function> functions = new ArrayList<>();
		if (a.length > 1 && !a[1].equals("-")) {
			for (String line : Files.readAllLines(Paths.get(a[1]))) {
				String s = line.trim().split("\\s+")[0];
				if (s.isEmpty()) continue;
				Function f = getFunctionAt(toAddr(Long.parseLong(s, 16)));
				if (f != null) functions.add(f);
			}
		} else {
			for (Function f : currentProgram.getFunctionManager().getFunctions(true))
				if (!f.isThunk() && !f.isExternal()) functions.add(f);
		}
		println("DumpVarStorage: " + functions.size() + " functions");
		DecompileConfigurer configurer = ifc -> {
			DecompileOptions opts = new DecompileOptions();
			opts.grabFromProgram(currentProgram);
			ifc.setOptions(opts);
			ifc.toggleCCode(true);
			ifc.toggleSyntaxTree(true);
			ifc.setSimplificationStyle("decompile");
		};
		DecompilerCallback<String> callback = new DecompilerCallback<>(currentProgram, configurer) {
			@Override
			public String process(DecompileResults r, TaskMonitor m) {
				try {
					return dump(r);
				} catch (Exception e) {
					return "";
				}
			}
		};
		callback.setTimeout(timeout);
		List<String> res = ParallelDecompiler.decompileFunctions(callback, functions, monitor);
		callback.dispose();
		try (Writer w = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(out), StandardCharsets.UTF_8))) {
			for (String s : res) if (s != null) w.write(s);
		}
		println("DumpVarStorage done -> " + out);
	}

	String dump(DecompileResults r) throws Exception {
		DecompiledFunction df = r.getDecompiledFunction();
		HighFunction hf = r.getHighFunction();
		if (df == null || df.getC() == null || hf == null) return "";
		Function f = r.getFunction();
		String addr = Long.toHexString(f.getEntryPoint().getOffset());
		MessageDigest md = MessageDigest.getInstance("SHA-1");
		StringBuilder hex = new StringBuilder();
		for (byte b : md.digest(df.getC().getBytes(StandardCharsets.UTF_8))) hex.append(String.format("%02x", b));
		StringBuilder sb = new StringBuilder();
		Iterator<HighSymbol> it = hf.getLocalSymbolMap().getSymbols();
		while (it.hasNext()) {
			HighSymbol sym = it.next();
			HighVariable hv = sym.getHighVariable();
			if (hv == null) continue;
			// storage -> (size, pcs)
			TreeMap<String, TreeSet<Long>> pcs = new TreeMap<>();
			TreeMap<String, Integer> sizes = new TreeMap<>();
			for (Varnode v : hv.getInstances()) {
				String st;
				if (v.isRegister()) {
					Register reg = currentProgram.getRegister(v.getAddress(), v.getSize());
					if (reg == null) reg = currentProgram.getRegister(v.getAddress());
					st = reg == null ? "other" : reg.getName();
				} else if (v.getAddress().isStackAddress()) {
					st = "stack:" + v.getAddress().getOffset();
				} else {
					st = "other";
				}
				TreeSet<Long> set = pcs.computeIfAbsent(st, k -> new TreeSet<>());
				sizes.put(st, Math.max(sizes.getOrDefault(st, 0), v.getSize()));
				PcodeOp def = v.getDef();
				if (def != null) set.add(def.getSeqnum().getTarget().getOffset());
				Iterator<PcodeOp> d = v.getDescendants();
				while (d.hasNext()) set.add(d.next().getSeqnum().getTarget().getOffset());
			}
			for (Map.Entry<String, TreeSet<Long>> e : pcs.entrySet()) {
				StringBuilder p = new StringBuilder();
				for (Long x : e.getValue()) {
					if (p.length() > 0) p.append(',');
					p.append(Long.toHexString(x));
				}
				sb.append(addr).append('\t').append(hex).append('\t').append(sym.getName()).append('\t')
					.append(e.getKey()).append('\t').append(sizes.get(e.getKey())).append('\t').append(p).append('\n');
			}
		}
		return sb.toString();
	}
}
