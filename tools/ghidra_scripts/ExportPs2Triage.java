// Exports per-function facts used to triage files for a PC port:
//   <out>.funcs.tsv : address, name, n_instructions, n_vu0, n_mmi, n_hwref, n_scratchpad
//   <out>.calls.tsv : caller_address, callee_address, callee_name
// VU0  = COP2 / VU0 macro-mode instructions (v*, qmfc2, qmtc2, lqc2, sqc2, cfc2, ctc2, vcallms*)
// MMI  = R5900 128-bit multimedia / pipeline-1 instructions (p*, lq, sq, mult1, mfhi1, ...)
// hwref = references to EE/GS/IOP hardware registers (0x10000000-0x1000ffff, 0x12000000-0x1200ffff)
// scratchpad = references to 0x70000000-0x70003fff
// Usage (headless): -postScript ExportPs2Triage.java /path/prefix
//@category PS2

import java.io.FileWriter;
import java.util.*;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.scalar.Scalar;
import ghidra.program.model.symbol.*;

public class ExportPs2Triage extends GhidraScript {

	private static final Set<String> MMI_EXTRA = new HashSet<>(Arrays.asList(
		"lq", "sq", "mult1", "multu1", "div1", "divu1", "madd1", "maddu1", "mfhi1", "mflo1",
		"mthi1", "mtlo1", "madd", "maddu", "mtsab", "mtsah", "qfsrv", "plzcw"));

	private static boolean isVu0(String m) {
		return m.startsWith("v") || m.equals("qmfc2") || m.equals("qmtc2") || m.equals("lqc2") ||
			m.equals("sqc2") || m.equals("cfc2") || m.equals("ctc2") || m.startsWith("bc2");
	}

	private static boolean isMmi(String m) {
		return (m.startsWith("p") && !m.equals("pref")) || MMI_EXTRA.contains(m);
	}

	private static int classify(long v) {
		if ((v >= 0x10000000L && v <= 0x1000ffffL) || (v >= 0x12000000L && v <= 0x1200ffffL)) {
			return 1;
		}
		if (v >= 0x70000000L && v <= 0x70003fffL) {
			return 2;
		}
		return 0;
	}

	@Override
	public void run() throws Exception {
		String prefix = getScriptArgs().length > 0 ? getScriptArgs()[0] : askString("Prefix", "");
		Listing listing = currentProgram.getListing();
		ReferenceManager refs = currentProgram.getReferenceManager();
		int count = 0;
		try (FileWriter fw = new FileWriter(prefix + ".funcs.tsv");
				FileWriter cw = new FileWriter(prefix + ".calls.tsv")) {
			fw.write("address\tname\tn_insn\tn_vu0\tn_mmi\tn_hwref\tn_scratchpad\n");
			cw.write("caller\tcallee\tcallee_name\n");
			for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
				monitor.checkCancelled();
				int insn = 0, vu0 = 0, mmi = 0, hw = 0, spr = 0;
				for (Instruction ins : listing.getInstructions(f.getBody(), true)) {
					insn++;
					String m = ins.getMnemonicString().toLowerCase();
					if (m.startsWith("_")) {
						m = m.substring(1);
					}
					if (isVu0(m)) {
						vu0++;
					}
					else if (isMmi(m)) {
						mmi++;
					}
					for (Reference r : refs.getReferencesFrom(ins.getAddress())) {
						int c = classify(r.getToAddress().getOffset());
						if (c == 1) hw++;
						else if (c == 2) spr++;
					}
					for (int i = 0; i < ins.getNumOperands(); i++) {
						Scalar s = ins.getScalar(i);
						if (s != null && m.equals("lui")) {
							int c = classify(s.getUnsignedValue() << 16);
							if (c == 1) hw++;
							else if (c == 2) spr++;
						}
					}
				}
				String addr = Long.toHexString(f.getEntryPoint().getOffset());
				fw.write(addr + "\t" + f.getName(true) + "\t" + insn + "\t" + vu0 + "\t" + mmi +
					"\t" + hw + "\t" + spr + "\n");
				for (Function callee : f.getCalledFunctions(monitor)) {
					cw.write(addr + "\t" + Long.toHexString(callee.getEntryPoint().getOffset()) +
						"\t" + callee.getName(true) + "\n");
				}
				count++;
			}
		}
		println("Exported triage facts for " + count + " functions -> " + prefix + ".*.tsv");
	}
}
