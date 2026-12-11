// Rebuilds parameter storage for every function using this compiler's real ABI,
// and fills in parameters STABS doesn't record (unnamed in the source).
//
// Why: the r5900 cspec limits every GPR argument to 8 bytes, but this compiler
// passes 9..16-byte values (MAv4 vectors etc.) in ONE 128-bit GPR, so Ghidra
// shifted every later parameter by one register. And ~850 functions have
// unnamed parameters STABS never emitted (e.g. GetBulletSampleData(EWeapons, int)
// had only `surface`, in the wrong register).
//
// ABI implemented (EE EABI as used by this build):
//   this                    -> a0
//   float (4 bytes)         -> f12..f19, then GPR/stack
//   size <= 8               -> next of a0..a3, t0..t3 (one slot)
//   9..16 bytes by value    -> next GPR as the full 128-bit register (one slot)
//   > 16 bytes by value     -> pointer in the next GPR (by reference)
//   out of registers        -> stack, 8-byte slots from offset 0 (16-byte aligned for 16)
//   return float -> f0, size <= 8 -> v0, 9..16 -> v0 as 128-bit
//
// Input TSV: address(hex) <TAB> mangled name   (from symbols/symtab_funcs.txt)
// Usage (headless): -postScript FixSignatures.java /path/mangled.tsv
//@category PS2

import java.nio.file.*;
import java.util.*;

import ghidra.app.script.GhidraScript;
import ghidra.app.util.demangler.*;
import ghidra.app.util.demangler.gnu.*;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.*;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.*;
import ghidra.program.model.listing.Function.FunctionUpdateType;
import ghidra.program.model.symbol.SourceType;

public class FixSignatures extends GhidraScript {

	private static final String[] GPRS = { "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3" };
	private static final String[] FPRS = { "f12", "f13", "f14", "f15", "f16", "f17", "f18", "f19" };

	private int gpr, fpr, stack;
	private DemanglerOptions applyOpts;
	private final Map<String, Integer> stats = new TreeMap<>();

	private void count(String k) {
		stats.merge(k, 1, Integer::sum);
	}

	private static DataType base(DataType dt) {
		while (dt instanceof TypeDef td) {
			dt = td.getBaseDataType();
		}
		return dt;
	}

	private static boolean isFloat(DataType dt) {
		DataType b = base(dt);
		return b instanceof FloatDataType || (b instanceof AbstractFloatDataType && b.getLength() == 4);
	}

	private Register reg(String name) {
		return currentProgram.getRegister(name);
	}

	private VariableStorage stackSlot(int size) throws Exception {
		int align = size > 8 ? 16 : 8;
		stack = (stack + align - 1) / align * align;
		VariableStorage s = new VariableStorage(currentProgram, stack, size);
		stack += Math.max(8, (size + 7) / 8 * 8);
		return s;
	}

	private VariableStorage gprSlot(int size) throws Exception {
		if (gpr >= GPRS.length) {
			return stackSlot(size);
		}
		Register r = reg(GPRS[gpr++]);
		return new VariableStorage(currentProgram, r.getAddress(), size);
	}

	/** Storage for one parameter; may change dt to a pointer (by reference). */
	private VariableStorage assign(DataType[] dt) throws Exception {
		int size = dt[0].getLength();
		if (isFloat(dt[0]) && fpr < FPRS.length) {
			return new VariableStorage(currentProgram, reg(FPRS[fpr++]).getAddress(), 4);
		}
		if (size > 16) {
			dt[0] = new PointerDataType(dt[0], currentProgram.getDataTypeManager());
			count("by-reference (>16 bytes)");
			return gprSlot(4);
		}
		if (size <= 0) {
			size = 4;
		}
		if (size > 8) {
			count("128-bit register params");
		}
		return gprSlot(size);
	}

	private VariableStorage returnStorage(DataType rt) throws Exception {
		int size = rt.getLength();
		if (rt instanceof VoidDataType || size <= 0) {
			return VariableStorage.VOID_STORAGE;
		}
		if (isFloat(rt)) {
			return new VariableStorage(currentProgram, reg("f0").getAddress(), 4);
		}
		if (size <= 16) {
			if (size > 8) {
				count("128-bit returns");
			}
			return new VariableStorage(currentProgram, reg("v0").getAddress(), size);
		}
		return null; // larger: leave as is (hidden return pointer)
	}

	@Override
	public void run() throws Exception {
		String tsv = getScriptArgs().length > 0 ? getScriptArgs()[0] : askString("mangled TSV", "");
		Map<Long, String> mangled = new HashMap<>();
		for (String line : Files.readAllLines(Paths.get(tsv))) {
			String[] c = line.split("\t");
			if (c.length >= 2) {
				mangled.put(Long.parseLong(c[0], 16), c[1]);
			}
		}

		GnuDemangler demangler = new GnuDemangler();
		GnuDemanglerOptions dopts = new GnuDemanglerOptions(GnuDemanglerFormat.GNU, true);
		applyOpts = new GnuDemanglerOptions(GnuDemanglerFormat.GNU, true);
		applyOpts.setApplySignature(false);
		// GCC 2.x names don't match the "known mangled pattern" check; without
		// this the demangler silently returns null.
		dopts.setDemangleOnlyKnownPatterns(false);
		applyOpts.setDemangleOnlyKnownPatterns(false);
		applyOpts.setApplyCallingConvention(false);
		DataTypeManager dtm = currentProgram.getDataTypeManager();

		for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
			monitor.checkCancelled();
			try {
				fix(f, mangled.get(f.getEntryPoint().getOffset()), demangler, dopts, dtm);
			}
			catch (Exception e) {
				count("error");
				if (stats.get("error") <= 20) {
					println("FixSignatures error at " + f.getEntryPoint() + " " + f.getName() + ": " + e);
				}
			}
		}
		println("FixSignatures: " + stats);
	}

	private void fix(Function f, String mangledName, GnuDemangler demangler,
			GnuDemanglerOptions dopts, DataTypeManager dtm) throws Exception {
		Parameter[] cur = f.getParameters();
		DataType rt = f.getReturnType();

		// A 9..16-byte struct (MAv4, MAv3, MAq...) is returned BY VALUE in the
		// 128-bit v0, not through a hidden pointer. The STABS import used the
		// generic hidden-pointer form, which shifts every argument by one
		// register. Larger structs (MAm4) really use the pointer (a0, this in a1).
		int first = 0;
		if (cur.length > 0 && "__return_storage_ptr__".equals(cur[0].getName()) &&
			cur[0].getDataType() instanceof Pointer ptr && ptr.getDataType() != null &&
			ptr.getDataType().getLength() > 8 && ptr.getDataType().getLength() <= 16 &&
			!returnsInMemory(ptr.getDataType())) {
			rt = ptr.getDataType();
			first = 1;
			count("16-byte return moved to v0");
		}
		boolean hasThis = cur.length > first && "this".equals(cur[first].getName());
		Parameter thisParam = hasThis ? cur[first] : null;

		// GCC returns an aggregate in a register only if it has a machine mode:
		// size 1/2/4/8/16 and alignment >= size. Others (e.g. MAv2 = two floats,
		// 8 bytes, 4-aligned) are BLKmode and returned in memory: caller passes
		// the address in a0 (before `this`), callee returns it in v0.
		DataType retPtrType = null;
		if (first == 0 && returnsInMemory(rt)) {
			retPtrType = dtm.getPointer(rt);
			rt = retPtrType;
			count("small struct returned in memory");
		}

		// Parameter list after `this`: STABS (names + exact types) ...
		List<String> names = new ArrayList<>();
		List<DataType> types = new ArrayList<>();
		for (int i = first + (hasThis ? 1 : 0); i < cur.length; i++) {
			names.add(cur[i].getName());
			types.add(cur[i].getDataType());
		}

		// ... completed from the demangled signature when STABS is missing some.
		List<DemangledParameter> dparams = null;
		DemangledObject demangled = null;
		if (mangledName != null) {
			try {
				demangled = demangler.demangle(
					new MangledContext(currentProgram, dopts, mangledName, f.getEntryPoint()));
				if (demangled instanceof DemangledFunction df) {
					dparams = df.getParameters();
				}
				else {
					count("demangle: not a function (" +
						(demangled == null ? "null" : demangled.getClass().getSimpleName()) + ")");
				}
			}
			catch (DemangledException e) {
				count("demangle: exception");
				if (stats.get("demangle: exception") <= 5) {
					println("demangle failed for " + mangledName + ": " + e.getMessage());
				}
			}
		}
		else {
			count("no mangled name");
		}
		if (dparams != null && dparams.size() == 1 &&
			"void".equals(dparams.get(0).getType().getName()) &&
			!dparams.get(0).getType().isPointer()) {
			dparams = List.of();
		}
		if (dparams != null && dparams.size() > types.size()) {
			List<DataType> dtypes = new ArrayList<>();
			for (DemangledParameter p : dparams) {
				DataType t = p.getType().getDataType(dtm);
				dtypes.add(t == null ? Undefined4DataType.dataType : t);
			}
			// Keep STABS name/type where it lines up (same type name, in order).
			List<String> newNames = new ArrayList<>();
			List<DataType> newTypes = new ArrayList<>();
			int s = 0;
			for (int i = 0; i < dtypes.size(); i++) {
				DataType dt = dtypes.get(i);
				boolean stabsLeft = s < types.size();
				boolean mustUseStabs = stabsLeft && (dtypes.size() - i) <= (types.size() - s);
				if (stabsLeft && (mustUseStabs || sameType(types.get(s), dt))) {
					newNames.add(names.get(s));
					newTypes.add(types.get(s));
					s++;
				}
				else {
					newNames.add("param_" + (i + 1));
					newTypes.add(dt);
				}
			}
			if (s == types.size()) {
				names = newNames;
				types = newTypes;
				count("params filled in");
			}
			else {
				count("params NOT filled (no alignment)");
			}
		}

		boolean filled = names.size() != cur.length - first - (hasThis ? 1 : 0);

		// Custom storage only where the cspec cannot describe the ABI: values of
		// 9..16 bytes travel in ONE 128-bit GPR, >16 bytes by reference. Everywhere
		// else keep cspec (dynamic) storage: it knows ints are sign-extended to
		// 64 bits, which custom storage loses (that produced in_a0/in_a1 noise).
		boolean needsCustom = rt.getLength() > 8 && rt.getLength() <= 16 && !isFloat(rt);
		for (DataType t : types) {
			needsCustom |= t.getLength() > 8 && !isFloat(t);
		}

		boolean haveVec128 = currentProgram.getCompilerSpec().getCallingConvention("__vec128") != null;
		if (needsCustom && haveVec128) {
			// Preferred: the language's __vec128 convention (one 128-bit GPR per
			// 9..16-byte value, return in v0_qw) with normal dynamic storage.
			// Values over 16 bytes are passed by reference: declare them as pointers.
			List<Variable> params = new ArrayList<>();
			if (retPtrType != null) {
				params.add(new ParameterImpl("__return_storage_ptr__", retPtrType, currentProgram,
					SourceType.IMPORTED));
			}
			if (hasThis) {
				params.add(new ParameterImpl("this", thisParam.getDataType(), currentProgram,
					SourceType.IMPORTED));
			}
			for (int i = 0; i < types.size(); i++) {
				DataType t = types.get(i);
				if (t.getLength() > 16 && !isFloat(t)) {
					t = dtm.getPointer(t);
				}
				params.add(new ParameterImpl(names.get(i), t, currentProgram, SourceType.IMPORTED));
			}
			f.setCustomVariableStorage(false);
			f.updateFunction("__vec128", new ReturnParameterImpl(rt, currentProgram), params,
				FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.IMPORTED);
			count("__vec128 convention");
		}
		else if (needsCustom) {
			gpr = 0;
			fpr = 0;
			stack = 0;
			List<Variable> params = new ArrayList<>();
			if (hasThis) {
				params.add(new ParameterImpl("this", thisParam.getDataType(),
					new VariableStorage(currentProgram, reg(GPRS[gpr++]).getAddress(), 4),
					currentProgram, SourceType.IMPORTED));
			}
			for (int i = 0; i < types.size(); i++) {
				DataType[] dt = { types.get(i) };
				VariableStorage st = assign(dt);
				params.add(new ParameterImpl(names.get(i), dt[0], st, currentProgram,
					SourceType.IMPORTED));
			}
			VariableStorage rs = returnStorage(rt);
			ReturnParameterImpl ret = rs == null
					? new ReturnParameterImpl(f.getReturn(), currentProgram)
					: new ReturnParameterImpl(rt, rs, currentProgram);
			f.updateFunction(f.getCallingConventionName(), ret, params,
				FunctionUpdateType.CUSTOM_STORAGE, true, SourceType.IMPORTED);
			count("custom storage (128-bit ABI)");
		}
		else if (filled || retPtrType != null) {
			List<Variable> params = new ArrayList<>();
			if (retPtrType != null) {
				params.add(new ParameterImpl("__return_storage_ptr__", retPtrType, currentProgram,
					SourceType.IMPORTED));
			}
			if (hasThis) {
				params.add(new ParameterImpl("this", thisParam.getDataType(), currentProgram,
					SourceType.IMPORTED));
			}
			for (int i = 0; i < types.size(); i++) {
				params.add(new ParameterImpl(names.get(i), types.get(i), currentProgram,
					SourceType.IMPORTED));
			}
			f.setCustomVariableStorage(false);
			f.updateFunction(f.getCallingConventionName(),
				new ReturnParameterImpl(rt, currentProgram), params,
				FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.IMPORTED);
			count("dynamic storage, params filled");
		}

		// Name + namespace from the demangled symbol (the demangler analyzer skips
		// functions whose signature source is IMPORTED). Signature stays ours.
		if (demangled != null) {
			demangled.applyTo(currentProgram, f.getEntryPoint(), applyOpts, monitor);
			count("renamed (demangled)");
		}
	}

	private static boolean returnsInMemory(DataType rt) {
		DataType t = rt;
		while (t instanceof TypeDef td) {
			t = td.getBaseDataType();
		}
		if (!(t instanceof Composite c) || t.getLength() <= 0 || t.getLength() > 16) {
			return false; // scalars in registers; >16 bytes already use a hidden pointer
		}
		int len = t.getLength();
		boolean pow2 = len == 1 || len == 2 || len == 4 || len == 8 || len == 16;
		if (!pow2) {
			return true;
		}
		// MAv4/MAv3/MAq hold a 16-byte-aligned long128 (retyped to float[4] later
		// in Ghidra, which lowers the computed alignment): register return.
		if (c.getNumDefinedComponents() == 1 && c.getDefinedComponents()[0].getLength() == 16) {
			return false;
		}
		return t.getAlignment() < len;
	}

	private static boolean sameType(DataType a, DataType b) {
		if (a == null || b == null) {
			return false;
		}
		String x = base(a).getName().replace(" ", "");
		String y = base(b).getName().replace(" ", "");
		return x.equals(y) || a.getLength() == b.getLength() && x.endsWith(y) || y.endsWith(x);
	}
}
