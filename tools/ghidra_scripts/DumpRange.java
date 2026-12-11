// Prints instructions (with p-code) in [start, end). Args: start end
//@category PS2
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.pcode.PcodeOp;
public class DumpRange extends GhidraScript {
	@Override
	public void run() throws Exception {
		Instruction i = getInstructionAt(toAddr(getScriptArgs()[0]));
		long end = Long.parseLong(getScriptArgs()[1], 16);
		while (i != null && i.getAddress().getOffset() < end) {
			StringBuilder sb = new StringBuilder(i.getAddress() + "  " + i);
			if (getScriptArgs().length > 2) {
				for (PcodeOp op : i.getPcode()) sb.append("\n        ").append(op);
			}
			println(sb.toString());
			i = i.getNext();
		}
	}
}
