// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/InitialisationData/vvarslist.cpp
#include "dpl.h"
#include <strings.h>
#include <string.h>

// 0x270b38 MatchKitPartPhysicsEffectName
eKitPartPhysicsEffect MatchKitPartPhysicsEffectName(char *Token) {
	if (strcasecmp(Token, "fthrust") == 0) return eFThrust;
	if (strcasecmp(Token, "RThrust") == 0) return eRThrust;
	if (strcasecmp(Token, "CoGh") == 0) return eCoGh;
	if (strcasecmp(Token, "TopSpeed") == 0) return eTopSpeed;
	if (strcasecmp(Token, "FTraction") == 0) return eFTraction;
	if (strcasecmp(Token, "RTraction") == 0) return eRTraction;
	if (strcasecmp(Token, "Softness") == 0) return eSoftness;
	return eNumKitPartPhysicsEffects;
}

// 0x270c20 ReadVVars
void ReadVVars() {
	CTextFileParser fileParser;
	char *buffer;
	char Token[32];
	float fval;
	buffer = fileParser.OpenFile((char *)"Vehicles\\vvars.txt");
	while (!fileParser.AreYouDoneYet()) {
	}
	if (buffer == nullptr) {
		return;
	}
	int KP = 6;
	fileParser.SkipWhiteSpace(buffer);
	while (fileParser.GetCharCode(buffer) != CC_EOF) {
		fileParser.ScanWord(Token, buffer, 0x20);
		Token[0x1f] = '\0';
		int newKP;
		if (strcasecmp(Token, "Skirts") == 0) newKP = 0;
		else if (strcasecmp(Token, "Engine_stage_1") == 0) newKP = 1;
		else if (strcasecmp(Token, "Engine_stage_2") == 0) newKP = 2;
		else if (strcasecmp(Token, "Engine_stage_3") == 0) newKP = 3;
		else if (strcasecmp(Token, "Bull_bar") == 0) newKP = 4;
		else newKP = 6;
		if (newKP == 6) {
			eKitPartPhysicsEffect newKPPE = MatchKitPartPhysicsEffectName(Token);
			if (newKPPE != eNumKitPartPhysicsEffects) {
				fileParser.SkipWhiteSpace(buffer);
				char *temp = buffer;
				if (KP != 6) {
					if (fileParser.ScanFloat(&fval, buffer)) {
						KPPEcoefficients[KP][newKPPE] = fval + 1.0f;
					} else if (temp < buffer) {
						strncpy(Token, temp, (size_t)(buffer - temp));
						Token[buffer - temp] = '\0';
					}
				}
			}
		} else {
			KP = newKP;
		}
		fileParser.SkipWhiteSpace(buffer);
	}
}
