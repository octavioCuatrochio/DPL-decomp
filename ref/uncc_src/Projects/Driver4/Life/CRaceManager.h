// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_CRACEMANAGER_H
#define PROJECTS_DRIVER4_LIFE_CRACEMANAGER_H

struct SBasicRacer {
	CAutoPtr<ILifeActor,int> piActor;
	MAreal fRaceProgress;
	uint16_t uiCurrentRaceLap;
	uint16_t uiCurrentCheckpoint;
};

struct fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> {
private:
	a4 m_array[31];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<ILifeActor,int>& at();
	CAutoPtr<ILifeActor,int>& at();
	CAutoPtr<ILifeActor,int>& operator[]();
	CAutoPtr<ILifeActor,int>& operator[]();
	CAutoPtr<ILifeActor,int>* begin();
	CAutoPtr<ILifeActor,int>* begin();
	CAutoPtr<ILifeActor,int>* end();
	CAutoPtr<ILifeActor,int>* end();
	reverse_iterator<hamster::CAutoPtr<ILifeActor,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<ILifeActor,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<ILifeActor,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<ILifeActor,int> *> rend();
	CAutoPtr<ILifeActor,int>& front();
	CAutoPtr<ILifeActor,int>& front();
	CAutoPtr<ILifeActor,int>& back();
	CAutoPtr<ILifeActor,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<ILifeActor,int>* erase();
	CAutoPtr<ILifeActor,int>* erase();
	void clear();
	CAutoPtr<ILifeActor,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<ILifeActor,int>* typed_array();
	CAutoPtr<ILifeActor,int>* typed_array();
	CAutoPtr<ILifeActor,int>* indexed_pointer();
	CAutoPtr<ILifeActor,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_vector<hamster::CAutoPtr<ILifeActor,int>,5,ri::fuz_container_failure_policy> {
private:
	a4 m_array[5];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<ILifeActor,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<ILifeActor,int>& at();
	CAutoPtr<ILifeActor,int>& at();
	CAutoPtr<ILifeActor,int>& operator[]();
	CAutoPtr<ILifeActor,int>& operator[]();
	CAutoPtr<ILifeActor,int>* begin();
	CAutoPtr<ILifeActor,int>* begin();
	CAutoPtr<ILifeActor,int>* end();
	CAutoPtr<ILifeActor,int>* end();
	reverse_iterator<hamster::CAutoPtr<ILifeActor,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<ILifeActor,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<ILifeActor,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<ILifeActor,int> *> rend();
	CAutoPtr<ILifeActor,int>& front();
	CAutoPtr<ILifeActor,int>& front();
	CAutoPtr<ILifeActor,int>& back();
	CAutoPtr<ILifeActor,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,5,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<ILifeActor,int>* erase();
	CAutoPtr<ILifeActor,int>* erase();
	void clear();
	CAutoPtr<ILifeActor,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<ILifeActor,int>* typed_array();
	CAutoPtr<ILifeActor,int>* typed_array();
	CAutoPtr<ILifeActor,int>* indexed_pointer();
	CAutoPtr<ILifeActor,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CRaceManager::~CRaceManager(int __in_chrg);

#endif // PROJECTS_DRIVER4_LIFE_CRACEMANAGER_H
