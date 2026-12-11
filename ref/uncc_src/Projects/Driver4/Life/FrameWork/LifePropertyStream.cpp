// STATUS: NOT STARTED

#include "LifePropertyStream.h"

struct SPropertyTableHeader {
	int count;
};

struct TEXTFILEITEM {
	uint16 stringID;
	uint16 itemIndex;
};

struct DATABLOCK {
	uint16 size;
	uint16 alignment;
	
	DATABLOCK& operator=();
	DATABLOCK();
	DATABLOCK();
	void* GetRawData();
	bool IsAligned();
	void Align();
	void* GetAlignedData();
};

struct SHamsterObject_OnHeap<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifePropertyStreamInit,CLifePropertyStream> {
	SHamsterObject_OnHeap<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifePropertyStreamInit,CLifePropertyStream>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifePropertyStreamInit,CLifePropertyStream>,hamster::SHamsterObject_InCage<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifePropertyStreamInit,CLifePropertyStream,ECageType_End> > : SHamsterObject_OnHeap<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifePropertyStreamInit,CLifePropertyStream> {
};

struct CHamsterObject<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifePropertyStreamInit,CLifePropertyStream,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifePropertyStreamInit,CLifePropertyStream>,hamster::SHamsterObject_InCage<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifePropertyStreamInit,CLifePropertyStream,ECageType_End> > {
};

struct CFactory<CLifePropertyStream,EFactoryType_LifePropertyStreamInit,ECageType_End> : CHamsterObject<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifePropertyStreamInit,CLifePropertyStream,ECageType_End> {
};

struct SHamsterObject_OnHeap<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeNodePropertyStream,CLifePropertyStream> {
	SHamsterObject_OnHeap<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeNodePropertyStream,CLifePropertyStream>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeNodePropertyStream,CLifePropertyStream>,hamster::SHamsterObject_InCage<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeNodePropertyStream,CLifePropertyStream,ECageType_End> > : SHamsterObject_OnHeap<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeNodePropertyStream,CLifePropertyStream> {
};

struct CHamsterObject<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeNodePropertyStream,CLifePropertyStream,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeNodePropertyStream,CLifePropertyStream>,hamster::SHamsterObject_InCage<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeNodePropertyStream,CLifePropertyStream,ECageType_End> > {
};

struct CFactory<CLifePropertyStream,EFactoryType_LifeNodePropertyStream,ECageType_End> : CHamsterObject<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeNodePropertyStream,CLifePropertyStream,ECageType_End> {
};

struct SHamsterObject_OnHeap<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeActorPropertyStream,CLifePropertyStream> {
	SHamsterObject_OnHeap<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeActorPropertyStream,CLifePropertyStream>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeActorPropertyStream,CLifePropertyStream>,hamster::SHamsterObject_InCage<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeActorPropertyStream,CLifePropertyStream,ECageType_End> > : SHamsterObject_OnHeap<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeActorPropertyStream,CLifePropertyStream> {
};

struct CHamsterObject<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeActorPropertyStream,CLifePropertyStream,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeActorPropertyStream,CLifePropertyStream>,hamster::SHamsterObject_InCage<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeActorPropertyStream,CLifePropertyStream,ECageType_End> > {
};

struct CFactory<CLifePropertyStream,EFactoryType_LifeActorPropertyStream,ECageType_End> : CHamsterObject<CLifePropertyStream,hamster::EFactoryType,EFactoryType_LifeActorPropertyStream,CLifePropertyStream,ECageType_End> {
};

CFactory<CLifePropertyStream,EFactoryType_LifePropertyStreamInit,ECageType_End> factory_propertyStreamInit;
CFactory<CLifePropertyStream,EFactoryType_LifeNodePropertyStream,ECageType_End> factory_lifeNodePropertyStream;
CFactory<CLifePropertyStream,EFactoryType_LifeActorPropertyStream,ECageType_End> factory_lifeNodeActorStream;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

bool CLifePropertyStream::GetGenericProperty(char *pszName, unsigned int type, void *pTarget, size_t length) {
	PROPERTY *pProperty;
	CLifePropertyStream *this;
	char *pszName;
	CPropertyList list;
	uint32 index;
	char *pszCurrent;
	PROPERTY &current;
	PROPERTY *this;
	size_t &__a;
	size_t &__b;
	unsigned char boolean;
	PROPERTY *this;
	size_t &__a;
	size_t &__b;
}

bool CLifePropertyStream::GetActor(char *pszName, CAutoPtr<ILifeActor,int> &actor) {
	PROPERTY *pProperty;
	bool found;
	CLifePropertyStream *this;
	char *pszName;
	CPropertyList list;
	uint32 index;
	char *pszCurrent;
	PROPERTY &current;
	int index;
	PROPERTY *this;
	CAutoPtr<ILifeActor,int> *this;
	CAutoPtr<ILifeActor,int> *this;
}

bool CLifePropertyStream::GetOptionalActor(char *pszName, CAutoPtr<ILifeActor,int> &actor) {
	PROPERTY *pProperty;
	CLifePropertyStream *this;
	char *pszName;
	CPropertyList list;
	uint32 index;
	char *pszCurrent;
	PROPERTY &current;
	int index;
	PROPERTY *this;
	CAutoPtr<ILifeActor,int> *this;
}

bool CLifePropertyStream::GetPath(char *pszName, SPathData &property) {
	PROPERTY *pProperty;
	char *data;
	CLifePropertyStream *this;
	char *pszName;
	CPropertyList list;
	uint32 index;
	char *pszCurrent;
	PROPERTY &current;
	PROPERTY *this;
	uint32 i;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
}

bool CLifePropertyStream::GetAssetDensitys(char *pszName, SAssetDensity &property) {
	PROPERTY *pProperty;
	CLifePropertyStream *this;
	char *pszName;
	CPropertyList list;
	uint32 index;
	char *pszCurrent;
	PROPERTY &current;
	char *data;
	PROPERTY *this;
	uint i;
	uint i;
}

bool CLifePropertyStream::GetRawDataInternal(char *pszName, void **property) {
	PROPERTY *pProperty;
	CLifePropertyStream *this;
	char *pszName;
	CPropertyList list;
	uint32 index;
	char *pszCurrent;
	PROPERTY &current;
	DATABLOCK *pDataBlock;
	PROPERTY *this;
	DATABLOCK *this;
	DATABLOCK *this;
	DATABLOCK *this;
	uint8 *pSource;
	uint8 *pTarget;
	DATABLOCK *this;
	DATABLOCK *this;
	uint16 loop;
	DATABLOCK *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CLifePropertyStream* CLifePropertyStream::CLifePropertyStream() {}

void CLifePropertyStream::~CLifePropertyStream(int __in_chrg) {}

void CLifePropertyStream::Initialise(void *pData, size_t length, CStringCollection *pStringCollection) {}

void CLifePropertyStream::Initialise() {}

void CLifePropertyStream::Reset() {
	SPropertyTableHeader *pHeader;
}

bool CLifePropertyStream::NextObject() {}

PROPERTY* CLifePropertyStream::FindProperty(char *pszName) {
	CPropertyList list;
	uint32 index;
	PROPERTY &current;
	char *pszCurrent;
}

bool CLifePropertyStream::GetVector3(char *pszName, MAv4 &property) {}

bool CLifePropertyStream::GetVector4(char *pszName, MAv4 &property) {}

bool CLifePropertyStream::GetInteger(char *pszName, int &property) {}

bool CLifePropertyStream::GetInteger64(char *pszName, uint64 &property) {}

bool CLifePropertyStream::GetEnum(char *pszName, int &property) {}

bool CLifePropertyStream::GetLocalisedString(char *pszName, LocalisedString &property) {
	int index;
}

bool CLifePropertyStream::GetFlags(char *pszName, int &property) {}

bool CLifePropertyStream::GetScalar(char *pszName, float &property) {}

bool CLifePropertyStream::GetBoolean(char *pszName, bool &property) {}

bool CLifePropertyStream::GetString(char *pszName, char *&property) {
	uint16 nStringId;
	bool bSuccess;
}

bool CLifePropertyStream::GetTextFileItem(char *pszName, TextFileItem &property) {
	TEXTFILEITEM item;
}

bool CLifePropertyStream::GetUnicodeString(char *pszName, UTF16 *&property) {
	PROPERTY *pProperty;
	CLifePropertyStream *this;
	char *pszName;
	CPropertyList list;
	uint32 index;
	char *pszCurrent;
	PROPERTY &current;
	PROPERTY *this;
}

bool CLifePropertyStream::GetWireCollection(char *pszName, WireCollection &property) {
	PROPERTY *pProperty;
	CLifePropertyStream *this;
	char *pszName;
	CPropertyList list;
	uint32 index;
	char *pszCurrent;
	PROPERTY &current;
	int ident;
	PROPERTY *this;
}

bool CLifePropertyStream::GetScriptedCounter(char *pszName, ScriptedCounter &counter) {
	PROPERTY *pProperty;
	CLifePropertyStream *this;
	char *pszName;
	CPropertyList list;
	uint32 index;
	char *pszCurrent;
	PROPERTY &current;
	int index;
	PROPERTY *this;
}

bool CLifePropertyStream::GetAudioClip(char *pszName, SAudioClipProperty &property) {}

bool CLifePropertyStream::GetMatrix(char *pszName, MAm4 &property) {}

bool CLifePropertyStream::GetPrimitive(char *pszName, SPrimitiveData &property) {}

bool CLifePropertyStream::GetAssetID(char *pszName, int &property) {}

bool CLifePropertyStream::GetActorSet(char *pszName, CActorSetCollection &property) {
	PROPERTY *pProperty;
	CLifePropertyStream *this;
	char *pszName;
	CPropertyList list;
	uint32 index;
	char *pszCurrent;
	PROPERTY &current;
	int ident;
	PROPERTY *this;
}

bool CLifePropertyStream::GetMD5Key(char *pszName, SMD5Key &property) {
	PROPERTY *pProperty;
	CLifePropertyStream *this;
	char *pszName;
	CPropertyList list;
	uint32 index;
	char *pszCurrent;
	PROPERTY &current;
	PROPERTY *this;
}

void CLifePropertyStream::Initialise(int eventID, CStringCollection *pStringCollection, CWireCollectionManager *pWireManager, CScriptCounterCollection *pScriptCounters, CLifeActorFactory *pActors, CAutoPtr<CActorSets,int> pActorSets) {}

creator_function_return_type hamster::CHamsterObjectCreator<CLifePropertyStream, CLifePropertyStream>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_LifePropertyStream.cppWOaaaa() {}
