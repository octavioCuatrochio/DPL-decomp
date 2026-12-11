// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_AIPEDESTRIAN_AMBIENTCHARACTERSOUNDPOSITIONWRAPPER_H
#define PROJECTS_DRIVER4_AI_AIPEDESTRIAN_AMBIENTCHARACTERSOUNDPOSITIONWRAPPER_H

struct CAmbientCharacterSoundPositionWrapper : IMovingObject {
private:
	HamsterRandomClass &m_randomNumberGenerator;
	MAreal m_rRandom1;
	MAreal m_rRandom2;
	ECharacterType m_eCharacterType;
	uint m_iCategory;
	MAv4 m_mPosition;
	MAreal m_rExclusionZone;
	
public:
	CAmbientCharacterSoundPositionWrapper& operator=();
	CAmbientCharacterSoundPositionWrapper(HamsterRandomClass &randomNumberGenerator);
	CAmbientCharacterSoundPositionWrapper();
	/* vtable[1] */ virtual CAmbientCharacterSoundPositionWrapper(CAmbientCharacterSoundPositionWrapper*, int, void);
	/* vtable[3] */ virtual MAv4 GetPosition();
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[11] */ virtual float movingObjectWidth();
	/* vtable[12] */ virtual float movingObjectLength();
	/* vtable[13] */ virtual float movingObjectHeight();
	/* vtable[4] */ virtual MAm4 GetMatrix();
	void Randomize();
	void PlaySound();
private:
	void _SetRandomPosition();
	void _SetRandomType();
	void _SetRandomCategory();
};

extern __vtbl_ptr_type CAmbientCharacterSoundPositionWrapper virtual table[15];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CAmbientCharacterSoundPositionWrapper::~CAmbientCharacterSoundPositionWrapper(int __in_chrg);

#endif // PROJECTS_DRIVER4_AI_AIPEDESTRIAN_AMBIENTCHARACTERSOUNDPOSITIONWRAPPER_H
