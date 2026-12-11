// Tells the decompiler about registers that are constant in hardware:
//   zero_qw = 0               full 128-bit $zero (only the low 64 bits were known,
//                             MMI 128-bit ops showed up as "in_zero")
//   vf0     = (0, 0, 0, 1.0)  VU0 vf0 is hardwired: x=y=z=0.0, w=1.0
//                             (VU0 macro-mode code showed up as "in_vf0")
//   gp      = _gp             optional, as SetGpRegister
// Values are set over all executable memory, so they hold at every function entry.
// Usage (headless): -preScript/-postScript SetConstantRegisters.java [gpHex]
//@category PS2

import java.math.BigInteger;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.ProgramContext;
import ghidra.program.model.mem.MemoryBlock;

public class SetConstantRegisters extends GhidraScript {

	private void set(ProgramContext ctx, String name, long value) throws Exception {
		Register reg = ctx.getRegister(name);
		if (reg == null) {
			printerr("register not found: " + name);
			return;
		}
		int n = 0;
		for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
			if (b.isExecute() && b.isInitialized()) {
				ctx.setValue(reg, b.getStart(), b.getEnd(), BigInteger.valueOf(value));
				n++;
			}
		}
		println(String.format("SetConstantRegisters: %s = 0x%x on %d blocks", name, value, n));
	}

	@Override
	public void run() throws Exception {
		ProgramContext ctx = currentProgram.getProgramContext();
		set(ctx, "zero_qw", 0);
		set(ctx, "vf0x", 0);
		set(ctx, "vf0y", 0);
		set(ctx, "vf0z", 0);
		set(ctx, "vf0w", Float.floatToIntBits(1.0f));
		if (getScriptArgs().length > 0) {
			set(ctx, "gp", Long.parseLong(getScriptArgs()[0].replace("0x", ""), 16));
		}
	}
}
