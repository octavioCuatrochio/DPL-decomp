// STATUS: NOT STARTED

#include "Rocket.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9582;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

bool fragment::Rocket::Create(SCreateRocket &create_parameters) {
	MAm4 m4Transform;
	DynamicLightSettings light_settings;
	uint128_t t1;
	uint128_t t2;
	unsigned int nContainerID;
	unsigned int nId;
	unsigned int nContainerID;
	unsigned int nId;
	unsigned int nContainerID;
	unsigned int nId;
	unsigned int nContainerID;
	unsigned int nId;
	MAreal result;
	MAm4 *this;
	MAreal dummy;
	uint128_t t2;
	uint128_t t1;
}

StepResult fragment::Rocket::Step() {
	float step_s;
	float distance_this_step;
	PHobject *phIgnore;
	PHLineCollisionParameters in;
	PHLineCollisionResult out;
	MAm4 *this;
	float nearest_intercept;
	float fDistance;
	MAm4 *this;
	MAreal s;
	MAreal dummy;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAm4 *this;
	MAreal dummy;
	Handle handle;
	MAm4 m4Transform;
	MAm4 *this;
	MAreal dummy;
}

void fragment::Rocket::Draw(SDrawHelper &draw_helper, float step_fraction) {
	SStaticInstance instance;
	float seconds;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void fragment::Rocket::Delete() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Fragments_Types_Rocket.cppcyaaaa() {}
