// Prints a histogram of the instruction mnemonics in the given functions.
//@category PS2
import java.util.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
public class DumpMnemonics extends GhidraScript {
	@Override
	public void run() throws Exception {
		for (String a : getScriptArgs()) {
			Function f = getFunctionAt(toAddr(a));
			TreeMap<String, Integer> h = new TreeMap<>();
			for (Instruction i : currentProgram.getListing().getInstructions(f.getBody(), true)) {
				h.merge(i.getMnemonicString(), 1, Integer::sum);
			}
			println(f.getName() + " " + f.getBody().getNumAddresses() + " bytes: " + h);
		}
	}
}
