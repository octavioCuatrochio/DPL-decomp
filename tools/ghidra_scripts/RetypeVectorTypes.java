// The engine's math types keep 4 floats in a 128-bit integer (PS2 idiom):
//   struct MAv4 { long128 m_Vector; }  (also MAv3, MAq.m_Quaternion)
//   struct _m_Matrix { long long col[4]; }   (long long is 16 bytes here)
// With real VU0 lane semantics the decompiler reads 4-byte lanes; typed as an
// integer they print as m_Vector._4_4_. Retype them as floats (same size and
// offsets): m_Vector -> float[4], col -> float[N][4].
//@category PS2

import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;

public class RetypeVectorTypes extends GhidraScript {

	private int changed;

	private void retype(Composite c, DataTypeComponent comp, DataType newType) {
		int ord = comp.getOrdinal();
		String name = comp.getFieldName();
		if (c instanceof Structure s) {
			s.replace(ord, newType, newType.getLength(), name, comp.getComment());
		}
		else if (c instanceof Union u) {
			u.delete(ord);
			u.insert(ord, newType, newType.getLength(), name, comp.getComment());
		}
		changed++;
		println("RetypeVectorTypes: " + c.getName() + "." + name + " -> " + newType.getName());
	}

	@Override
	public void run() throws Exception {
		DataTypeManager dtm = currentProgram.getDataTypeManager();
		DataType f32 = dtm.resolve(FloatDataType.dataType, null);
		DataType vec4 = new ArrayDataType(f32, 4, 4, dtm);
		java.util.Iterator<Composite> it = dtm.getAllComposites();
		while (it.hasNext()) {
			Composite c = it.next();
			String n = c.getName();
			boolean vector = n.equals("MAv4") || n.equals("MAv3") || n.equals("MAq");
			boolean matrix = n.startsWith("_m_Matrix");
			if (!vector && !matrix) {
				continue;
			}
			for (DataTypeComponent comp : c.getDefinedComponents()) {
				DataType t = comp.getDataType();
				String fn = comp.getFieldName();
				if (vector && comp.getLength() == 16 && !(t instanceof Array) &&
					("m_Vector".equals(fn) || "m_Quaternion".equals(fn))) {
					retype(c, comp, vec4);
				}
				else if (matrix && "col".equals(fn) && t instanceof Array a &&
					a.getElementLength() == 16) {
					retype(c, comp, new ArrayDataType(vec4, a.getNumElements(), 16, dtm));
				}
			}
		}
		println("RetypeVectorTypes: " + changed + " fields retyped");
	}
}
