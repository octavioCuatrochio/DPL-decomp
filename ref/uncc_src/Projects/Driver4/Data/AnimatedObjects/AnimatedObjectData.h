// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_ANIMATEDOBJECTS_ANIMATEDOBJECTDATA_H
#define PROJECTS_DRIVER4_DATA_ANIMATEDOBJECTS_ANIMATEDOBJECTDATA_H

// warning: multiple differing types with the same name (enum constant not equal)
enum EType {
	EType_Triggered = 0,
	EType_PingPongContinuous = 1,
	EType_Continuous = 2,
	EType_NumberOf = 3
};

enum EMotion {
	EMotion_Linear = 1,
	EMotion_Smooth = 2,
	EMotion_NumberOf = 3
};

struct AnimData {
	float m_translation[3];
	float m_rotation[3];
	int16_t m_translation_time;
	int16_t m_rotation_time;
	PI_HANDLE m_model_handle;
	uint8_t m_type;
	uint8_t m_motion;
	
	AnimData& operator=();
	AnimData();
	AnimData();
	bool HasTranslation();
	bool HasRotation();
	MAv3 GetTranslation();
	EType GetTranslationType();
	EMotion GetTranslationMotionType();
	MAv3 GetRotation();
	EType GetRotationType();
	EMotion GetRotationMotionType();
	void SetAnimationType();
	void SetMotion();
};

// warning: multiple differing types with the same name (size not equal)
struct Header {
	uint32_t m_container_id;
	uint32_t m_num_anim_data;
	AnimData *m_anim_data;
	
	Header& operator=();
	Header();
	Header();
	void Resolve();
	uint32_t GetContainerId();
};

struct AnimatedObjectDataModule : IChunkDataModule {
private:
	Header *m_header;
	
public:
	AnimatedObjectDataModule& operator=();
	AnimatedObjectDataModule();
	/* vtable[6] */ virtual AnimatedObjectDataModule(AnimatedObjectDataModule*, int, void);
	AnimatedObjectDataModule();
private:
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32_t GetChunkID();
public:
	bool HasData();
	uint32_t GetContainerId();
	AnimData* GetAnimatedObjectData(PI_MODEL_HANDLE model_handle);
};

struct CAutoPtr<AnimatedObjectDataModule,int> {
	AnimatedObjectDataModule *m_pPointer;
	
	CAutoPtr<AnimatedObjectDataModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<AnimatedObjectDataModule,int>& operator=();
	AnimatedObjectDataModule* operator->();
	AnimatedObjectDataModule* operator AnimatedObjectDataModule *();
	bool operator<();
};

extern __vtbl_ptr_type AnimatedObjectDataModule virtual table[8];
extern CFactory<AnimatedObjectDataModule,EFactoryType_AnimatedObjectDataModule,ECageType_End> factory_AnimatedObjectDataModule;
extern CSingleton<AnimatedObjectDataManager,ESingletonType_AnimatedObjectDataManager,ECageType_End> singleton_AnimatedObjectDataManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type AnimatedObjectDataManager virtual table[7];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];

AnimData* anim_obj::AnimData * __lower_bound<anim_obj::AnimData *, PI_MATERIAL_HANDLE, int>(AnimData *__first, AnimData *__last, PI_MATERIAL_HANDLE &__val);
void AnimatedObjectDataModule::~AnimatedObjectDataModule(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<AnimatedObjectDataModule, AnimatedObjectDataModule>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<AnimatedObjectDataManager, AnimatedObjectDataManager>::Create();
CAutoPtr<IChunkDataModule,int> DataManagerBase<AnimatedObjectDataModule, 5, 50>::CreateModule();
CAutoPtr<AnimatedObjectDataModule,int>* hamster::CAutoPtr<AnimatedObjectDataModule, int> * find<hamster::CAutoPtr<AnimatedObjectDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<AnimatedObjectDataModule,int> *__first, CAutoPtr<AnimatedObjectDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val);
void DataManagerBase<AnimatedObjectDataModule, 5, 50>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void AnimatedObjectDataManager::~AnimatedObjectDataManager(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Data_AnimatedObjects_AnimatedObjectData.cpprEaaaa();

#endif // PROJECTS_DRIVER4_DATA_ANIMATEDOBJECTS_ANIMATEDOBJECTDATA_H
