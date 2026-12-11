// Replaces the root-level types named bool, int, long, longlong, short, wchar_t
// (created by the STABS import) with Ghidra's built-in types, inside a proper
// transaction.
//
// Why: when a program is opened in UPGRADE mode (always, in headless -process),
// Ghidra 12.2 does this same replacement in ProgramDataTypeManager.programReady
// -> doSourceArchiveUpdates WITHOUT holding the write lock, and the open fails:
// "Attempted to modify sorted datatypes without write lock".
// Doing it once at import time leaves nothing to replace on reopen.
//@category PS2

import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;

public class FixLegacyTypedefs extends GhidraScript {
	private static final String[] NAMES = { "bool", "int", "long", "longlong", "short", "wchar_t" };

	@Override
	public void run() throws Exception {
		DataTypeManager dtm = currentProgram.getDataTypeManager();
		BuiltInDataTypeManager builtins = BuiltInDataTypeManager.getDataTypeManager();
		for (String name : NAMES) {
			DataType existing = dtm.getDataType(CategoryPath.ROOT, name);
			DataType builtin = builtins.getDataType(CategoryPath.ROOT, name);
			if (existing == null || builtin == null || existing instanceof BuiltInDataType) {
				println("FixLegacyTypedefs: " + name + " ok (" +
					(existing == null ? "absent" : existing.getClass().getSimpleName()) + ")");
				continue;
			}
			DataType resolved = dtm.resolve(builtin, DataTypeConflictHandler.REPLACE_HANDLER);
			if (resolved != existing) {
				dtm.replaceDataType(existing, resolved, true);
			}
			println("FixLegacyTypedefs: replaced /" + name + " (" +
				existing.getClass().getSimpleName() + ") with built-in");
		}
	}
}
