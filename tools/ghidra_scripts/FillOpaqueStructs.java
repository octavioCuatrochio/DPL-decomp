// Some libraries (the Physics middleware: OBobject, DYdynamics, PHbaseObj...)
// only have forward declarations in STABS ("struct OBobject;"), so every access
// decompiles as *(float *)(param_1 + 0x34). This script infers their fields from
// how the code uses them: for every function with a parameter OR local variable
// that points to such a struct, it runs Ghidra's FillOutStructureHelper on that
// variable and merges the fields it finds (offset + size + type) into the shared
// struct. Only primitive and pointer fields are taken, and a field is only placed
// into bytes that are still undefined, so nothing already known is overwritten.
// Fields are named field_0xNN (no names exist anywhere for them).
// Run after auto-analysis (post-script), before exporting.
//@category PS2

import java.util.*;

import ghidra.app.decompiler.*;
import ghidra.app.decompiler.util.FillOutStructureHelper;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.pcode.*;

public class FillOpaqueStructs extends GhidraScript {

	private static final String MARK = "inferred (FillOpaqueStructs)";

	private static DataType strip(DataType dt) {
		while (dt instanceof TypeDef td) {
			dt = td.getBaseDataType();
		}
		return dt;
	}

	/** Struct with no known layout: empty, or only fields this script inferred. */
	private static boolean isTarget(DataType dt) {
		if (!(dt instanceof Structure s)) {
			return false;
		}
		if (s.isNotYetDefined() || s.getNumDefinedComponents() == 0) {
			return true;
		}
		for (DataTypeComponent c : s.getDefinedComponents()) {
			if (!MARK.equals(c.getComment())) {
				return false;
			}
		}
		return true;
	}

	private static Structure targetOf(DataType dt) {
		dt = strip(dt);
		if (dt instanceof Pointer p) {
			DataType t = strip(p.getDataType());
			if (isTarget(t)) {
				return (Structure) t;
			}
		}
		return null;
	}

	@Override
	public void run() throws Exception {
		// Functions with any parameter/stored local pointing to a target struct.
		List<Function> funcs = new ArrayList<>();
		Set<Structure> targets = new HashSet<>();
		for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
			boolean use = false;
			for (Variable v : f.getAllVariables()) {
				Structure s = targetOf(v.getDataType());
				if (s != null) {
					targets.add(s);
					use = true;
				}
			}
			if (use) {
				funcs.add(f);
			}
		}
		println("FillOpaqueStructs: " + targets.size() + " structs without layout, used in " +
			funcs.size() + " functions");

		FillOutStructureHelper helper = new FillOutStructureHelper(currentProgram, monitor);
		DecompileOptions opts = new DecompileOptions();
		opts.grabFromProgram(currentProgram);
		DecompInterface decomp = helper.setUpDecompiler(opts);

		// struct -> offset -> type (first non-undefined type wins)
		Map<Structure, TreeMap<Integer, DataType>> found = new LinkedHashMap<>();
		Map<Structure, Integer> uses = new HashMap<>();
		try {
			for (Function f : funcs) {
				monitor.checkCancelled();
				DecompileResults res = decomp.decompileFunction(f, 60, monitor);
				HighFunction hf = res.getHighFunction();
				if (hf == null) {
					continue;
				}
				Iterator<HighSymbol> it = hf.getLocalSymbolMap().getSymbols();
				while (it.hasNext()) {
					HighSymbol sym = it.next();
					Structure target = targetOf(sym.getDataType());
					HighVariable hv = sym.getHighVariable();
					if (target == null || hv == null) {
						continue;
					}
					Structure got;
					try {
						got = helper.processStructure(hv, f, true, false, decomp);
					}
					catch (Exception ex) {
						continue;
					}
					if (got == null) {
						continue;
					}
					uses.merge(target, 1, Integer::sum);
					TreeMap<Integer, DataType> m = found.computeIfAbsent(target, k -> new TreeMap<>());
					for (DataTypeComponent c : got.getDefinedComponents()) {
						DataType t = c.getDataType();
						if (t instanceof Composite || t instanceof Array) {
							continue; // composites may still be growing
						}
						DataType prev = m.get(c.getOffset());
						if (prev == null || (Undefined.isUndefined(prev) && !Undefined.isUndefined(t))) {
							m.put(c.getOffset(), t);
						}
					}
				}
			}
		}
		finally {
			decomp.dispose();
		}

		int filled = 0, fields = 0;
		for (Map.Entry<Structure, TreeMap<Integer, DataType>> e : found.entrySet()) {
			Structure target = e.getKey();
			TreeMap<Integer, DataType> m = e.getValue();
			if (m.isEmpty()) {
				continue;
			}
			Map.Entry<Integer, DataType> last = m.lastEntry();
			int size = last.getKey() + last.getValue().getLength();
			int cur = target.isNotYetDefined() ? 0 : target.getLength();
			if (cur < size) {
				target.growStructure(size - cur);
			}
			int end = 0, n = 0;
			for (Map.Entry<Integer, DataType> fe : m.entrySet()) {
				int off = fe.getKey();
				DataType t = fe.getValue();
				if (off < end || !bytesUndefined(target, off, t.getLength())) {
					continue;
				}
				try {
					target.replaceAtOffset(off, t, t.getLength(), String.format("field_0x%x", off), MARK);
				}
				catch (IllegalArgumentException ex) {
					continue;
				}
				end = off + t.getLength();
				n++;
			}
			if (n > 0) {
				filled++;
				fields += n;
				println(String.format("FillOpaqueStructs: %-32s +%3d fields, 0x%x bytes, %d variables",
					target.getName(), n, target.getLength(), uses.getOrDefault(target, 0)));
			}
		}
		println("FillOpaqueStructs: filled " + filled + " structs, " + fields + " fields");
	}

	/** True if [off, off+len) holds no defined component yet. */
	private static boolean bytesUndefined(Structure s, int off, int len) {
		for (int o = off; o < off + len && o < s.getLength(); o++) {
			DataTypeComponent c = s.getComponentContaining(o);
			if (c != null && c.getDataType() != DataType.DEFAULT && !Undefined.isUndefined(c.getDataType())) {
				return false;
			}
		}
		return true;
	}
}
