// STATUS: NOT STARTED

#include "CharacterSound.h"

struct CCharacterSound {
private:
	CAutoPtr<const IMovingObject,int> m_piObject;
	CSound3DWrapper m_cChannel;
	MAv4 m_position;
	MAv4 m_velocity;
	
public:
	CCharacterSound& operator=();
	CCharacterSound();
	CCharacterSound(CCharacterSound*, int, void);
	CCharacterSound();
	CAutoPtr<const IMovingObject,int> GetObject();
	void Release();
	void Step();
	void Commit();
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CCharacterSound::Step() {
	CAutoPtr<const IMovingObject,int> *this;
	CAutoPtr<const IMovingObject,int> *this;
	CAutoPtr<const IMovingObject,int> *this;
	CAutoPtr<const IMovingObject,int> *this;
}

void CCharacterSound::Commit() {
	CSound3DWrapper *this;
	CAutoPtr<ISound3D,int> *this;
	CAutoPtr<ISound3D,int> *this;
	CAutoPtr<ISound3D,int> *this;
	CAutoPtr<ISound3D,int> *this;
	CAutoPtr<ISound3D,int> *this;
	CAutoPtr<ISound3D,int> *this;
}

void CCharacterSound::Release() {
	CAutoPtr<const IMovingObject,int> *this;
}
