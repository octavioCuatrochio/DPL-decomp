// Debug: find which round-8 type change makes AIHelicopterClass functions time out.
// Arg: A = untype secondary vtable pointers of AIHelicopterClass (back to own vtable),
//      B = untype all slot __pfn of AIHelicopterClass__vtable and its bases' vtables,
// then decompile the given addresses with a 30 s timeout.
//@category PS2
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;

public class TestHeliVariants extends GhidraScript {
	@Override
	public void run() throws Exception {
		String[] a = getScriptArgs();
		DataTypeManager dtm = currentProgram.getDataTypeManager();
		Structure heli = null, heliVt = null;
		java.util.Iterator<Structure> it = dtm.getAllStructures();
		while (it.hasNext()) {
			Structure s = it.next();
			if (s.getName().equals("AIHelicopterClass")) heli = s;
			if (s.getName().equals("AIHelicopterClass__vtable")) heliVt = s;
		}
		if (a[0].contains("A")) {
			for (DataTypeComponent c : heli.getDefinedComponents()) {
				if ("__vtable".equals(c.getFieldName()) && c.getOffset() > 0) {
					heli.replaceAtOffset(c.getOffset(), dtm.getPointer(heliVt), 4, "__vtable", null);
				}
			}
			println("variant A applied");
		}
		if (a[0].contains("B")) {
			int n = 0;
			for (DataTypeComponent c : heliVt.getDefinedComponents()) {
				if (c.getDataType() instanceof Structure e && e.getLength() == 8) {
					e.replaceAtOffset(4, dtm.getPointer(null), 4, "__pfn", null);
					n++;
				}
			}
			println("variant B applied to " + n + " slots");
		}
		DecompInterface d = new DecompInterface();
		d.openProgram(currentProgram);
		if (a[0].equals("V")) {
			int n = 0;
			for (DataTypeComponent c : heliVt.getDefinedComponents()) {
				if (!(c.getDataType() instanceof Structure e) || e.getLength() != 8) continue;
				if (e.getComponentAt(4).getDataType() instanceof Pointer p &&
					p.getDataType() instanceof FunctionDefinition fd) {
					ParameterDefinition[] args = java.util.Arrays.copyOf(fd.getArguments(),
						fd.getArguments().length, ParameterDefinition[].class);
					if (args.length > 0 && "this".equals(args[0].getName())) {
						args[0] = new ParameterDefinitionImpl("this", dtm.getPointer(DataType.VOID), null);
						fd.setArguments(args);
						n++;
					}
				}
			}
			println("variant V: this -> void * in " + n + " slots");
			for (int i = 1; i < a.length; i++) {
				long t0 = System.currentTimeMillis();
				DecompileResults r = d.decompileFunction(getFunctionAt(toAddr(a[i])), 30, monitor);
				println("V " + a[i] + ": " + (r.decompileCompleted() ? "OK" : r.getErrorMessage()) + " in " +
					(System.currentTimeMillis() - t0) + " ms");
				if (r.decompileCompleted() && i == 1) println(r.getDecompiledFunction().getC());
			}
			d.dispose();
			return;
		}
		if (a[0].equals("S")) {
			for (DataTypeComponent c : heliVt.getDefinedComponents()) {
				if (!(c.getDataType() instanceof Structure e) || e.getLength() != 8) continue;
				DataType orig = e.getComponentAt(4).getDataType();
				e.replaceAtOffset(4, dtm.getPointer(null), 4, "__pfn", null);
				DecompileResults r = d.decompileFunction(getFunctionAt(toAddr(a[1])), 20, monitor);
				println("untyped slot " + c.getFieldName() + " (" + orig.getName() + "): " +
					(r.decompileCompleted() ? "OK" : "timeout"));
				if (orig instanceof Pointer p && p.getDataType() instanceof FunctionDefinition fd) {
					println("    proto: " + fd.getPrototypeString() + " cc=" + fd.getCallingConventionName());
				}
				e.replaceAtOffset(4, orig, 4, "__pfn", null);
			}
			d.dispose();
			return;
		}
		for (int i = 1; i < a.length; i++) {
			long t0 = System.currentTimeMillis();
			DecompileResults r = d.decompileFunction(getFunctionAt(toAddr(a[i])), 30, monitor);
			println(a[0] + " " + a[i] + ": " + (r.decompileCompleted() ? "OK" : r.getErrorMessage()) +
				" in " + (System.currentTimeMillis() - t0) + " ms");
		}
		d.dispose();
	}
}
