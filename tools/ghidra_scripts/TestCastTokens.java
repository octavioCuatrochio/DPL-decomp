// Debug: print each cast in a function's C output with the p-code op behind
// it, to tell bit reinterpretation (CAST) from numeric conversion (INT2FLOAT...).
//@category PS2

import java.util.*;

import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.pcode.PcodeOp;

public class TestCastTokens extends GhidraScript {
	@Override
	public void run() throws Exception {
		DecompInterface d = new DecompInterface();
		d.openProgram(currentProgram);
		for (String a : getScriptArgs()) {
			Function f = getFunctionAt(toAddr(a));
			DecompileResults r = d.decompileFunction(f, 60, monitor);
			List<ClangNode> toks = new ArrayList<>();
			r.getCCodeMarkup().flatten(toks);
			for (int i = 0; i < toks.size(); i++) {
				ClangNode n = toks.get(i);
				if (n instanceof ClangToken ct && ct.toString().contains("float")) {
					StringBuilder sb = new StringBuilder();
					for (int k = Math.max(0, i - 2); k < Math.min(toks.size(), i + 12); k++) {
						ClangToken t = (ClangToken) toks.get(k);
						PcodeOp o = t.getPcodeOp();
						String extra = "";
						if (t instanceof ClangVariableToken vt && vt.getVarnode() != null) {
							StringBuilder ds = new StringBuilder();
							vt.getVarnode().getDescendants().forEachRemaining(x -> ds.append(x.getMnemonic()).append(","));
							PcodeOp def = vt.getVarnode().getDef();
							extra = " def=" + (def == null ? "-" : def.getMnemonic()) + " uses=" + ds;
						}
						if (t.toString().isEmpty()) {
							continue;
						}
						sb.append("[").append(t.getClass().getSimpleName().replace("Clang", "")).append(" '")
							.append(t).append("' ").append(o == null ? "-" : o.getMnemonic()).append(extra).append("] ");
					}
					println(sb.toString());
				}
				if (toks.get(i) instanceof ClangTypeToken tt && i > 0 &&
					toks.get(i - 1).toString().equals("(") && i + 1 < toks.size() &&
					toks.get(i + 1).toString().equals(")")) {
					ClangNode parent = tt.Parent();
					PcodeOp op = tt.getPcodeOp();
					PcodeOp pop = ((ClangToken) toks.get(i - 1)).getPcodeOp();
					println(f.getName() + ": (" + tt + ") tokenOp=" +
						(op == null ? "null" : op.getMnemonic()) + " parenOp=" +
						(pop == null ? "null" : pop.getMnemonic()) + " parent=" +
						parent.getClass().getSimpleName());
				}
			}
		}
		d.dispose();
	}
}
