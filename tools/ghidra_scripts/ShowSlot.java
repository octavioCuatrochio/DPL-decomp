// Prints a vtable slot's function-pointer prototype. Args: Class slotName
//@category PS2
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
public class ShowSlot extends GhidraScript {
	@Override
	public void run() throws Exception {
		String cls = getScriptArgs()[0], slot = getScriptArgs()[1];
		java.util.Iterator<Structure> it = currentProgram.getDataTypeManager().getAllStructures();
		while (it.hasNext()) {
			Structure s = it.next();
			if (!s.getName().equals(cls + "__vtable")) continue;
			for (DataTypeComponent c : s.getDefinedComponents()) {
				if (!slot.equals(c.getFieldName())) continue;
				Structure e = (Structure) c.getDataType();
				DataType p = e.getComponentAt(4).getDataType();
				println(s.getPathName() + " +" + c.getOffset() + " " + e.getName() + " pfn=" + p.getName());
				if (p instanceof Pointer ptr && ptr.getDataType() instanceof FunctionDefinition fd) {
					println("  proto: " + fd.getPrototypeString() + "  cc=" + fd.getCallingConventionName());
				}
			}
		}
	}
}
