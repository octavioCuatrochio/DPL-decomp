// Fixes the Class__vtable structs created by the STABS import.
//
// 1. Slot offsets. The importer lays out slots using a 24-byte
//    `__vtbl_ptr_type` (the variant from SDK/libstdc++ files 751..788, where
//    __delta/__index are 64-bit). Game code uses the 8-byte variant
//    {short __delta; short __index; void *__pfn}, so slot N really sits at 8*N,
//    not 24*N. With the wrong layout the decompiler names virtual calls after
//    the wrong method. Every slot is moved to (offset / 24) * 8.
// 2. Slot types. Each slot gets its own entry struct whose __pfn is a pointer
//    to the real function's signature, read from the class's
//    `Class_virtual_table` in the ELF, so virtual calls get correct parameter
//    and return types. Skipped when the target uses custom storage (a function
//    pointer type cannot express it) and for classes with more than one vtable
//    pointer (secondary vtables have other contents).
// Run as a pre-script after FixSignatures.
//@category PS2

import java.util.*;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Symbol;

public class FixVtables extends GhidraScript {

	private int typed, untyped, typedFromImpl;
	private final Map<String, Long> impls = new HashMap<>();
	private final Map<String, List<String>> bases = new HashMap<>();

	/** Class vtable data: demangled name, or the raw GCC 2 name _vt$<len><name>. */
	private Address findTable(String cls) {
		for (String n : new String[] { cls + "_virtual_table", "_vt$" + cls.length() + cls }) {
			List<Symbol> syms = getSymbols(n, null);
			if (syms.size() == 1) {
				return syms.get(0).getAddress();
			}
		}
		return null;
	}

	@Override
	public void run() throws Exception {
		// Optional arg: work/vtable_impls.tsv (tools/gen_vtable_impls.py).
		if (getScriptArgs().length > 0) {
			for (String line : java.nio.file.Files.readAllLines(java.nio.file.Path.of(getScriptArgs()[0]))) {
				String[] p = line.split("\t");
				if (p.length == 3) {
					impls.put(p[0] + "\t" + p[1], Long.parseLong(p[2], 16));
				}
			}
			println("FixVtables: " + impls.size() + " implementation entries loaded");
			java.nio.file.Path bp = java.nio.file.Path.of(getScriptArgs()[0].replaceAll("\\.tsv$", ".bases.tsv"));
			if (java.nio.file.Files.exists(bp)) {
				for (String line : java.nio.file.Files.readAllLines(bp)) {
					String[] p = line.split("\t");
					if (p.length == 3) {
						bases.computeIfAbsent(p[0] + "\t" + p[2], k -> new ArrayList<>()).add(p[1]);
					}
				}
			}
		}
		DataTypeManager dtm = currentProgram.getDataTypeManager();
		DataType i16 = dtm.resolve(ShortDataType.dataType, null);

		// Index class structs by name to count their vtable pointers.
		Map<String, Structure> classes = new HashMap<>();
		List<Structure> vtables = new ArrayList<>();
		Iterator<Structure> it = dtm.getAllStructures();
		while (it.hasNext()) {
			Structure s = it.next();
			if (s.getName().endsWith("__vtable")) {
				vtables.add(s);
			}
			else {
				classes.putIfAbsent(s.getName(), s);
			}
		}

		int moved = 0, structs = 0, multi = 0;
		typed = 0;
		untyped = 0;
		for (Structure vt : vtables) {
			String cls = vt.getName().substring(0, vt.getName().length() - "__vtable".length());
			List<DataTypeComponent> comps = new ArrayList<>(List.of(vt.getDefinedComponents()));
			if (comps.isEmpty()) {
				continue;
			}
			// Slots must be the 24-byte variant to need moving.
			boolean wide = comps.stream().allMatch(c -> c.getLength() == 24 && c.getOffset() % 24 == 0);
			if (!wide) {
				continue;
			}

			Structure owner = classes.get(cls);
			int vptrs = 0;
			if (owner != null) {
				for (DataTypeComponent c : owner.getDefinedComponents()) {
					if ("__vtable".equals(c.getFieldName())) {
						vptrs++;
					}
				}
			}
			boolean typeSlots = vptrs <= 1;
			if (!typeSlots) {
				multi++;
			}


			int maxEnd = 0;
			for (DataTypeComponent c : comps) {
				maxEnd = Math.max(maxEnd, c.getOffset() / 24 * 8 + 8);
			}
			vt.deleteAll();
			vt.growStructure(maxEnd);

			Set<String> usedNames = new HashSet<>();
			for (DataTypeComponent c : comps) {
				int slot = c.getOffset() / 24;
				int off = slot * 8;
				String name = c.getFieldName();
				if (!usedNames.add(name)) {
					name = name + "_" + slot; // overloads (e.g. two `position`)
				}

				DataType pfn = dtm.resolve(PointerDataType.dataType, null);

				StructureDataType entry = new StructureDataType(vt.getCategoryPath(),
					cls + "__slot" + slot, 0, dtm);
				entry.add(i16, 2, "__delta", null);
				entry.add(i16, 2, "__index", null);
				entry.add(pfn, 4, "__pfn", null);
				DataType e = dtm.resolve(entry, DataTypeConflictHandler.REPLACE_HANDLER);
				vt.replaceAtOffset(off, e, 8, name, c.getComment());
				moved++;
			}
			structs++;
		}
		// Secondary vtable pointers: in a class with several bases, the vptr at
		// offset o belongs to the base B at o and points to a vtable laid out like
		// B's. Type it as B__vtable * (the most derived such base: longest vtable).
		Map<String, Structure> vtByClass = new HashMap<>();
		for (Structure vt : vtables) {
			vtByClass.put(vt.getName().substring(0, vt.getName().length() - "__vtable".length()), vt);
		}
		int secondary = 0;
		for (Structure owner : classes.values()) {
			for (DataTypeComponent c : owner.getDefinedComponents()) {
				if (!"__vtable".equals(c.getFieldName()) || c.getOffset() == 0) {
					continue;
				}
				List<String> cands = bases.get(owner.getName() + "\t" + c.getOffset());
				if (cands == null) {
					continue;
				}
				Structure best = null;
				for (String b : cands) {
					Structure bvt = vtByClass.get(b);
					if (bvt != null && (best == null || bvt.getLength() > best.getLength())) {
						best = bvt;
					}
				}
				if (best != null) {
					owner.replaceAtOffset(c.getOffset(), dtm.getPointer(best), 4, "__vtable", c.getComment());
					secondary++;
				}
			}
		}
		println("FixVtables: " + secondary + " secondary vtable pointers retyped to their base's vtable");

		// Typing pass (works on already re-laid-out vtables too): give each slot's
		// __pfn the signature of the function stored in the class's vtable.
		for (Structure vt : vtables) {
			String cls = vt.getName().substring(0, vt.getName().length() - "__vtable".length());
			Structure owner = classes.get(cls);
			int vptrs = 0;
			if (owner != null) {
				for (DataTypeComponent c : owner.getDefinedComponents()) {
					if ("__vtable".equals(c.getFieldName())) {
						vptrs++;
					}
				}
			}
			if (vptrs > 1) {
				// still several pointers to this same vtable type: ambiguous
				int own = 0;
				for (DataTypeComponent c : owner.getDefinedComponents()) {
					if ("__vtable".equals(c.getFieldName()) && c.getDataType() instanceof Pointer p &&
						p.getDataType() == vt) {
						own++;
					}
				}
				if (own > 1) {
					continue;
				}
			}
			Address table = findTable(cls);
			for (DataTypeComponent c : vt.getDefinedComponents()) {
				if (!(c.getDataType() instanceof Structure entry) || entry.getLength() != 8 ||
					!entry.getName().startsWith(cls + "__slot")) {
					continue;
				}
				DataTypeComponent pc = entry.getComponentAt(4);
				if (pc == null || !(pc.getDataType() instanceof Pointer p) || p.getDataType() != null) {
					continue; // already typed
				}
				try {
					Function fn = null;
					boolean fromImpl = false;
					if (table != null) {
						int target = getInt(table.add(c.getOffset() + 4));
						fn = getFunctionAt(toAddr(target & 0xffffffffL));
						if (fn != null && fn.getName().contains("pure_virtual")) {
							fn = null; // abstract slot: use an implementation instead
						}
					}
					if (fn == null) {
						// No vtable data for this class (interfaces): use an
						// implementation found in a derived class's vtable.
						Long impl = impls.get(cls + "\t" + (c.getOffset() / 8));
						if (impl != null) {
							fn = getFunctionAt(toAddr(impl));
							fromImpl = true;
						}
					}
					// A slot whose function returns through the __vec128 convention stays untyped: typed, an indirect
					// call with a 16-byte return makes the decompiler loop (round 8's 11 timeouts, docs/09-status.md).
					if (fn == null || fn.hasCustomVariableStorage() || "__vec128".equals(fn.getCallingConventionName())) {
						untyped++;
						continue;
					}
					FunctionDefinitionDataType fd = new FunctionDefinitionDataType(fn, false);
					if (fromImpl) {
						ParameterDefinition[] args = fd.getArguments();
						if (args.length > 0 && "this".equals(args[0].getName()) && owner != null) {
							args[0] = new ParameterDefinitionImpl("this", dtm.getPointer(owner), null);
							fd.setArguments(args);
						}
						typedFromImpl++;
					}
					fd.setNameAndCategory(vt.getCategoryPath(), entry.getName() + "_fn");
					DataType ptr = dtm.getPointer(dtm.resolve(fd, DataTypeConflictHandler.REPLACE_HANDLER));
					entry.replaceAtOffset(4, ptr, 4, "__pfn", null);
					typed++;
				}
				catch (Exception e) {
					untyped++;
				}
			}
		}
		println("FixVtables: " + structs + " vtable structs re-laid out, " + moved + " slots; " +
			typed + " slots typed (" + typedFromImpl + " via a derived class's vtable), " + untyped +
			" left untyped; " +
			multi + " multi-vtable classes not typed");
	}
}
