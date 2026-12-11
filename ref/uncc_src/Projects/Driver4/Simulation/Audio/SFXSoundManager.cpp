// STATUS: NOT STARTED

#include "SFXSoundManager.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb12463;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void SFXSoundManager::Step(uint32 loadBalanceFrame) {
	TEffectInstanceChain &chain;
	const_iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> i;
	head<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *this;
	head<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *this;
	link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *elem;
	link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *elem;
	SParticleSound *pEffect;
	SChannel *pChannel;
	COneTimeSound *this;
	CAutoPtr<ISound3D,int> *this;
}

SChannel* SFXSoundManager::FindChannel(uint type, MAv4ref position) {
	SChannel *pFree;
	MAv4 pos;
	MAv4 *this;
	MAreal result;
}

SFXSoundManager* SFXSoundManager::SFXSoundManager() {}

void SFXSoundManager::~SFXSoundManager(int __in_chrg) {
	SChannel *this;
}

void SFXSoundManager::Initialise(SGameSoundHeader *pHeader) {}

void SFXSoundManager::Release() {}

void SFXSoundManager::Silence() {
	uint i;
}

SParticleSound* SFXSoundManager::FindEffect(uint type) {
	uint i;
}
