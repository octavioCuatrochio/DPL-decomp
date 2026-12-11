// Jump tables Ghidra could not recover ("Could not recover jumptable ... Too many branches"): for each listed
// function, finds every 'jr $rX' (not $ra) fed by the GCC switch sequence
//     sltiu $t, $idx, N ; beqz $t, default ; lui $b, hi ; sll $o, $idx, 2 ; addiu $b, $b, lo ; addu ; lw $rX ; jr $rX
// reads the N table words at hi<<16 + lo (sign-extended lo) from program memory, checks every target lies in .text,
// and gives the decompiler the table (JumpTable.writeOverride). Then decompiles the function with the round-8
// options and writes it in FUNCTIONS.txt format. Run with -readOnly: the overrides are never saved to the project.
// Args: <address list> <output> [timeout]
//@category PS2
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.pcode.JumpTable;
import ghidra.program.model.scalar.Scalar;
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class RecoverJumpTables extends GhidraScript {
	static String reg(Instruction in, int op) {
		Object[] o = in.getOpObjects(op);
		return o.length > 0 ? o[0].toString() : "";
	}

	static long imm(Instruction in, int op) {
		for (Object o : in.getOpObjects(op))
			if (o instanceof Scalar) return ((Scalar) o).getSignedValue();
		return Long.MIN_VALUE;
	}

	@Override
	public void run() throws Exception {
		String[] a = getScriptArgs();
		int timeout = a.length > 2 ? Integer.parseInt(a[2]) : 120;
		MemoryBlock text = currentProgram.getMemory().getBlock(".text");
		DecompInterface ifc = new DecompInterface();
		DecompileOptions opts = new DecompileOptions();
		opts.grabFromProgram(currentProgram);
		ifc.setOptions(opts);
		ifc.toggleCCode(true);
		ifc.toggleSyntaxTree(true);
		ifc.setSimplificationStyle("decompile");
		ifc.openProgram(currentProgram);
		int ok = 0, tables = 0;
		try (Writer w = new BufferedWriter(new FileWriter(a[1]))) {
			for (String line : Files.readAllLines(Paths.get(a[0]))) {
				String s = line.trim().split("\\s+")[0];
				if (s.isEmpty()) continue;
				Function f = getFunctionAt(toAddr(Long.parseLong(s, 16)));
				if (f == null) continue;
				int found = 0;
				// the function's instructions, in address order
				List<Instruction> ins = new ArrayList<>();
				for (Instruction in : currentProgram.getListing().getInstructions(f.getBody(), true)) ins.add(in);
				for (int i = 0; i < ins.size(); i++) {
					Instruction jr = ins.get(i);
					if (!jr.getMnemonicString().equals("jr")) continue;
					String rx = reg(jr, 0);
					if (rx.equals("ra")) continue;
					// walk back over the dispatch sequence (at most 12 instructions)
					long n = -1, hi = Long.MIN_VALUE, lo = Long.MIN_VALUE;
					String base = null;
					for (int k = i - 1; k >= 0 && k >= i - 12; k--) {
						Instruction p = ins.get(k);
						String m = p.getMnemonicString();
						if (m.equals("addiu") && base == null && lo == Long.MIN_VALUE) {
							long v = imm(p, 2);
							if (v != Long.MIN_VALUE && reg(p, 0).equals(reg(p, 1))) { base = reg(p, 0); lo = v; }
						} else if (m.equals("lui") && base != null && reg(p, 0).equals(base) && hi == Long.MIN_VALUE) {
							hi = imm(p, 1);
						} else if (m.equals("sltiu") && n < 0) {
							n = imm(p, 2);
						}
					}
					if (n <= 0 || n > 512 || hi == Long.MIN_VALUE || lo == Long.MIN_VALUE) continue;
					Address tbl = toAddr(((hi & 0xffff) << 16) + lo);
					ArrayList<Address> dests = new ArrayList<>();
					boolean good = true;
					for (int k = 0; k < n; k++) {
						long t = getInt(tbl.add(4L * k)) & 0xffffffffL;
						Address d = toAddr(t);
						if (text == null || !text.contains(d) || (t & 3) != 0) { good = false; break; }
						dests.add(d);
					}
					if (!good) continue;
					new JumpTable(jr.getAddress(), dests, true, 0).writeOverride(f);
					found++;
				}
				if (found == 0) continue;
				tables += found;
				CreateFunctionCmd.fixupFunctionBody(currentProgram, f, monitor);
				DecompileResults r = ifc.decompileFunction(f, timeout, monitor);
				DecompiledFunction df = r.getDecompiledFunction();
				if (df == null || df.getC() == null || df.getC().isBlank()) continue;
				w.write("@function " + Long.toHexString(f.getEntryPoint().getOffset()) + "\n" + df.getC() + "\n");
				ok++;
			}
		}
		ifc.dispose();
		println("RecoverJumpTables: " + tables + " tables, " + ok + " functions decompiled");
	}
}
