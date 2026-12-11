// Prints the component layout of the named structures (offset, length, type, name).
// Usage (headless): -postScript DumpStructs.java Name1 Name2 ...
//@category PS2

import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;

public class DumpStructs extends GhidraScript {
	@Override
	public void run() throws Exception {
		DataTypeManager dtm = currentProgram.getDataTypeManager();
		println("data organization: long=" + dtm.getDataOrganization().getLongSize() +
			" longlong=" + dtm.getDataOrganization().getLongLongSize() +
			" pointer=" + dtm.getDataOrganization().getPointerSize());
		for (String name : getScriptArgs()) {
			DataType dt = dtm.getDataType("/" + name);
			if (!(dt instanceof Structure s)) {
				println("STRUCT " + name + ": not found");
				continue;
			}
			println("STRUCT " + name + " len=" + s.getLength() + " packed=" + s.isPackingEnabled());
			for (DataTypeComponent c : s.getDefinedComponents()) {
				println(String.format("  +0x%04x len=%-5d %-40s %s", c.getOffset(), c.getLength(),
					c.getDataType().getName(), c.getFieldName()));
			}
		}
	}
}
