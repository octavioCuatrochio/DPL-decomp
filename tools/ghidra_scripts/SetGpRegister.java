// Sets the MIPS gp register to the ELF's _gp symbol across all executable memory,
// so $gp-relative accesses to .sdata/.sbss resolve to named globals instead of
// "unaff_gp + offset" in the decompiler.
// Usage (headless): -preScript or -postScript SetGpRegister.java [hexValue]
//@category PS2

import java.math.BigInteger;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.ProgramContext;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.Symbol;

public class SetGpRegister extends GhidraScript {
	@Override
	public void run() throws Exception {
		long gp;
		if (getScriptArgs().length > 0) {
			gp = Long.parseLong(getScriptArgs()[0].replace("0x", ""), 16);
		}
		else {
			Symbol s = getSymbols("_gp", null).isEmpty() ? null : getSymbols("_gp", null).get(0);
			if (s == null) {
				printerr("_gp symbol not found; pass the value as an argument");
				return;
			}
			gp = s.getAddress().getOffset();
		}
		ProgramContext ctx = currentProgram.getProgramContext();
		Register reg = ctx.getRegister("gp");
		int blocks = 0;
		for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
			if (b.isExecute() && b.isInitialized()) {
				ctx.setValue(reg, b.getStart(), b.getEnd(), BigInteger.valueOf(gp));
				blocks++;
			}
		}
		println(String.format("SetGpRegister: gp = 0x%08x on %d executable blocks", gp, blocks));
	}
}
