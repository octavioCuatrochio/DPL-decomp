// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_GAME_AIGAME_H
#define PROJECTS_DRIVER4_AI_GAME_AIGAME_H

struct IFontManager : IInterface {
	IFontManager& operator=();
	IFontManager();
	IFontManager();
	/* vtable[1] */ virtual IFontManager(IFontManager*, int, void);
	/* vtable[2] */ virtual bool Initialise();
	/* vtable[3] */ virtual bool Release();
	/* vtable[4] */ virtual void ChangeLanguage();
	/* vtable[5] */ virtual RI_HFONT LoadFont();
	/* vtable[6] */ virtual void UnloadFont(IFontManager*, int, void);
	/* vtable[7] */ virtual bool AreYouDoneYet();
	/* vtable[8] */ virtual char* GetFontFileName();
	/* vtable[9] */ virtual MAv2 Print();
	/* vtable[10] */ virtual MAv2 Print();
	/* vtable[11] */ virtual MAv2 Print();
	/* vtable[12] */ virtual MAv2 GetDimensions();
	/* vtable[13] */ virtual MAv2 GetDimensions();
	/* vtable[14] */ virtual MAv2 GetDimensions();
	/* vtable[15] */ virtual uint32 GetFontWidth();
	/* vtable[16] */ virtual uint32 GetFontHeight();
};

struct IDebugFontManager : IFontManager {
	IDebugFontManager& operator=();
	IDebugFontManager();
	IDebugFontManager();
	/* vtable[1] */ virtual IDebugFontManager(IDebugFontManager*, int, void);
	/* vtable[17] */ virtual MAv2 DebugPrint();
	/* vtable[18] */ virtual MAv2 DebugPrint();
	/* vtable[19] */ virtual void DebugPrint3D();
	/* vtable[20] */ virtual void DebugPrint3D();
};

extern Class *AI::Game::Driver4Ptr;
extern bool AI::Game::Driver4Ptr_HackAllocation;
extern bool AI::Game::GP::initialised;
extern unsigned int AI::Game::GP::NewJersey::positionArraySize;
extern unsigned int AI::Game::GP::Manhattan::positionArraySize;
extern unsigned int AI::Game::GP::Brooklyn::positionArraySize;
extern Class AI::Game::trainCivilianJourneyArray[2];
extern MAv4 AI::Game::GP::NewJersey::positionArray[36];
extern MAv4 AI::Game::GP::Manhattan::positionArray[45];
extern MAv4 AI::Game::GP::Brooklyn::positionArray[40];
extern Class *AI::Game::GP::Brooklyn::roadPtrArray[40];
extern Class *AI::Game::GP::Manhattan::roadPtrArray[45];
extern Class *AI::Game::GP::NewJersey::roadPtrArray[36];
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void AI::Game::debugAtlas(Class &atlas);
void AI::Game::GP::initialise(Class &atlas);
void AI::Game::importDriver4();
void AI::Game::setTrainCivilianJourneyArray(Class &trainAtlas);
void AI::Civilian::Journey::Class::~Class(int __in_chrg);
float SCREEN_X_COORD(float x);
float SCREEN_Y_COORD(float y);
void AI::Game::debugDriver4();
void AI::Game::GP::setRoadPtrArray(MAv4 *positionArray, unsigned int positionArraySize, Class &atlas, Class **roadPtrArray);
Class* AI::Game::driver4Ptr();
void AI::Game::importDriver4(void *bufferPtr);
void AI::Game::initialise();
void AI::Game::step();
void AI::Game::DrawPavementExitJunctions();
void AI::Game::DrawTrafficLights();
void AI::Game::draw(CAutoPtr<IViewport_Draw,int> viewport_DrawPtr, IDebugFontManager &debugFontManager);
void AI::Game::release();
Class& AI::Game::trainCivilianJourney(unsigned int index);
bool AI::Game::roadPavementLanePtrIsValid(Class *roadPavementLanePtr);
void _GLOBAL_$I$z__Projects_Driver4_Ai_Game_AIGame.cppTCaaaa();

#endif // PROJECTS_DRIVER4_AI_GAME_AIGAME_H
