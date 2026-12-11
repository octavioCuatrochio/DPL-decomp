// Debug: demangle a few names with the GNU v2 demangler inside Ghidra and
// print the parsed parameters, plus the function's current signature.
//@category PS2

import ghidra.app.script.GhidraScript;
import ghidra.app.util.demangler.*;
import ghidra.app.util.demangler.gnu.*;
import ghidra.program.model.listing.Function;

public class TestDemangle extends GhidraScript {
	@Override
	public void run() throws Exception {
		String[][] tests = {
			{ "21f9d0", "GetBulletSampleData__16CGunSoundManager8EWeaponsi" },
			{ "188ef0", "RequestLifeEvent__16life_progressionG4MAv4Usb" },
		};
		GnuDemangler d = new GnuDemangler();
		for (boolean deprecated : new boolean[] { true, false }) {
			GnuDemanglerOptions o = new GnuDemanglerOptions(GnuDemanglerFormat.GNU, deprecated);
			o.setDemangleOnlyKnownPatterns(false);
			for (String[] t : tests) {
				Function f = getFunctionAt(toAddr(Long.parseLong(t[0], 16)));
				try {
					DemangledObject obj = d.demangle(new MangledContext(currentProgram, o, t[1], toAddr(t[0])));
					println("deprecated=" + deprecated + " " + t[1] + " -> " +
						(obj == null ? "null" : obj.getClass().getSimpleName() + " " + obj.getSignature()));
					if (obj instanceof DemangledFunction df) {
						println("   params: " + df.getParameters());
					}
				}
				catch (Exception e) {
					println("deprecated=" + deprecated + " " + t[1] + " -> EXCEPTION " + e);
				}
				if (f != null) {
					println("   current: " + f.getSignature().getPrototypeString());
				}
			}
		}
	}
}
