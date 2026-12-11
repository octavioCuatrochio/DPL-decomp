// Re-applies embedded struct fields that the STABS importer could not place
// ("Not enough undefined bytes to fit X in structure Y"): the outer struct was
// still a placeholder at that moment. Run after the STABS import, when all
// types exist with their final sizes.
// Input TSV (header line): outer  offset(dec)  inner  field  size
// Usage (headless): -postScript RepairStabsStructs.java /path/struct_repairs.tsv
//@category PS2

import java.nio.file.*;
import java.util.List;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;

public class RepairStabsStructs extends GhidraScript {

	@Override
	public void run() throws Exception {
		String path = getScriptArgs().length > 0 ? getScriptArgs()[0] : askString("TSV", "");
		List<String> lines = Files.readAllLines(Paths.get(path));
		DataTypeManager dtm = currentProgram.getDataTypeManager();
		int fixed = 0, skipped = 0;
		for (String line : lines.subList(1, lines.size())) {
			String[] c = line.split("\t");
			if (c.length < 5) {
				continue;
			}
			DataType outerDt = dtm.getDataType("/" + c[0]);
			DataType inner = dtm.getDataType("/" + c[2]);
			int offset = Integer.parseInt(c[1]);
			if (!(outerDt instanceof Structure outer) || inner == null) {
				println("SKIP (type not found): " + line);
				skipped++;
				continue;
			}
			int len = inner.getLength();
			int want = Integer.parseInt(c[4]);
			if (want > 0 && len != want) {
				println("SKIP (size " + len + " != " + want + "): " + line);
				skipped++;
				continue;
			}
			if (offset + len > outer.getLength()) {
				println("SKIP (outer too small: " + outer.getLength() + "): " + line);
				skipped++;
				continue;
			}
			try {
				outer.replaceAtOffset(offset, inner, len, c[3], "repaired from STABS");
				fixed++;
			}
			catch (Exception e) {
				println("FAIL " + e.getMessage() + ": " + line);
				skipped++;
			}
		}
		println("RepairStabsStructs: fixed " + fixed + ", skipped " + skipped);
	}
}
