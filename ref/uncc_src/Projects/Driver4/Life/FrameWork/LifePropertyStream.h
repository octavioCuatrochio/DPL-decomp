// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_LIFEPROPERTYSTREAM_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_LIFEPROPERTYSTREAM_H

struct CAutoPtr<CActorSets,int> {
	CActorSets *m_pPointer;
	
	CAutoPtr<CActorSets,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CActorSets,int>& operator=();
	CActorSets* operator->();
	CActorSets* operator CActorSets *();
	bool operator<();
};

struct CLifePropertyStream {
private:
	int m_nObjects;
	int m_iCurrent;
	PropertyListHeader *m_pCurrent;
	size_t m_DataLength;
	void *m_pData;
	int m_eventID;
	CStringCollection *m_pStringCollection;
	CWireCollectionManager *m_pWireManager;
	CScriptCounterCollection *m_pScriptCounters;
	CLifeActorFactory *m_pActorFactory;
	CAutoPtr<CActorSets,int> m_pActorSets;
	
public:
	CLifePropertyStream& operator=();
	CLifePropertyStream();
	CLifePropertyStream();
	CLifePropertyStream(CLifePropertyStream*, int, void);
	void Reset();
	bool NextObject();
	void Initialise(int eventID, CStringCollection *pStringCollection, CWireCollectionManager *pWireManager, CScriptCounterCollection *pScriptCounters, CLifeActorFactory *pActors, CAutoPtr<CActorSets,int> pActorSets);
	void Initialise();
	void Initialise();
	bool GetEnum(char *pszName, int &property);
	bool GetFlags(char *pszName, int &property);
	bool GetInteger(char *pszName, int &property);
	bool GetInteger64(char *pszName, uint64 &property);
	bool GetVector3(char *pszName, MAv4 &property);
	bool GetVector4(char *pszName, MAv4 &property);
	bool GetScalar(char *pszName, float &property);
	bool GetBoolean(char *pszName, bool &property);
	bool GetString(char *pszName, char *&property);
	bool GetTextFileItem(char *pszName, TextFileItem &property);
	bool GetUnicodeString(char *pszName, UTF16 *&property);
	bool GetActor(char *pszName, CAutoPtr<ILifeActor,int> &actor);
	bool GetWireCollection(char *pszName, WireCollection &property);
	bool GetScriptedCounter(char *pszName, ScriptedCounter &counter);
	bool GetLocalisedString(char *pszName, LocalisedString &property);
	bool GetOptionalActor(char *pszName, CAutoPtr<ILifeActor,int> &actor);
	bool GetAudioClip(char *pszName, SAudioClipProperty &property);
	bool GetMatrix(char *pszName, MAm4 &property);
	bool GetPrimitive(char *pszName, SPrimitiveData &property);
	bool GetAssetID(char *pszName, int &property);
	bool GetPath(char *pszName, SPathData &property);
	bool GetActorSet(char *pszName, CActorSetCollection &property);
	bool GetMD5Key(char *pszName, SMD5Key &property);
	bool GetAssetDensitys(char *pszName, SAssetDensity &property);
	CAutoPtr<CStringCollection,int> GetStringCollection();
private:
	PROPERTY* FindProperty(char *pszName);
	bool GetGenericProperty(char *pszName, unsigned int type, void *pTarget, size_t length);
	bool GetRawDataInternal(char *pszName, void **property);
};

struct fixed_vector<MAv4,32,ri::fuz_container_failure_policy> {
private:
	a16 m_array[32];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<MAv4,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	MAv4& at();
	MAv4& at();
	MAv4& operator[]();
	MAv4& operator[]();
	MAv4* begin();
	MAv4* begin();
	MAv4* end();
	MAv4* end();
	reverse_iterator<MAv4 *> rbegin();
	reverse_iterator<const MAv4 *> rbegin();
	reverse_iterator<MAv4 *> rend();
	reverse_iterator<const MAv4 *> rend();
	MAv4& front();
	MAv4& front();
	MAv4& back();
	MAv4& back();
	void push_back();
	void pop_back();
	fixed_vector<MAv4,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	MAv4* erase();
	MAv4* erase();
	void clear();
	MAv4* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	MAv4* typed_array();
	MAv4* typed_array();
	MAv4* indexed_pointer();
	MAv4* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct SAssetDensity {
	uint m_size;
	int m_assetIDs[20];
	float m_densities[20];
};

// warning: multiple differing types with the same name (enum constant not equal)
enum EType {
	Invalid = -1,
	Cylinder = 1,
	Box = 2,
	Sphere = 3,
	Plane = 4
};

struct SPrimitiveData {
	EType eType;
	union {
		float fWidth;
		float fRadius;
	};
	float fLength;
	float fHeight;
};

struct SPathData {
	uint32 size;
	fixed_vector<MAv4,32,ri::fuz_container_failure_policy> points;
};

struct SAudioClipProperty {
	int iBankID;
	int iSampleID;
};

extern CFactory<CLifePropertyStream,EFactoryType_LifePropertyStreamInit,ECageType_End> factory_propertyStreamInit;
extern CFactory<CLifePropertyStream,EFactoryType_LifeNodePropertyStream,ECageType_End> factory_lifeNodePropertyStream;
extern CFactory<CLifePropertyStream,EFactoryType_LifeActorPropertyStream,ECageType_End> factory_lifeNodeActorStream;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void CLifePropertyStream::~CLifePropertyStream(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CLifePropertyStream, CLifePropertyStream>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_LifePropertyStream.cppWOaaaa();

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_LIFEPROPERTYSTREAM_H
