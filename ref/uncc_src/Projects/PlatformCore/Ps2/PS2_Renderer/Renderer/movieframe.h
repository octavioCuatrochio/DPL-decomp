// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MOVIEFRAME_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MOVIEFRAME_H

struct MovieFrame {
private:
	void *frameData_m;
	unsigned int frameDataSize_m;
	unsigned int width_m;
	unsigned int height_m;
	unsigned int currentSet_m;
	unsigned int numSetsSent_m;
	
public:
	MovieFrame& operator=();
	MovieFrame();
	MovieFrame();
	void init(void *frameData, unsigned int frameDataSize, unsigned int width, unsigned int height);
	DmaEntry* addFrame(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddr);
	void startFrameDma();
	void startNextBlockDma();
	unsigned int getWidth();
	unsigned int getHeight();
	unsigned int getNumSets();
private:
	void startDmaFromIPU(unsigned int whichSet);
};

extern uint32 movieFailQWC;
extern uint32 ipuflags;
extern uint64 ipucmd;
extern uint64 iputop;
extern uint32 ipuctrl;
extern uint32 ipubp;
extern uint32 ipu_bp_g;
extern uint32 ipu_ctrl_g;
extern uint32 ipu_ctrl2_g;
extern long long unsigned int movieDrainBuffer[16];


#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MOVIEFRAME_H
