// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_LIFESYSTEMCOMMENTLOG_H
#define PROJECTS_DRIVER4_LIFE_LIFESYSTEMCOMMENTLOG_H

struct MissionComment {
	int iPriority;
	float fTime;
	float fStartTime;
	LocalisedString localisedString;
	bool allowFade;
};

struct fixed_node<CLifeSystemCommentLog::MissionComment,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	MissionComment value;
};

struct fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[45];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static MissionComment& get_node_value(/* parameters unknown */);
	static MissionComment& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<CLifeSystemCommentLog::MissionComment,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<CLifeSystemCommentLog::MissionComment,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	MissionComment& front();
	MissionComment& front();
	MissionComment& back();
	MissionComment& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

struct CLifeSystemCommentLog : IDrawToViewport, IUserCommand {
private:
	float m_fTimer;
	fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy> m_MissionComments;
	
public:
	CLifeSystemCommentLog& operator=();
	CLifeSystemCommentLog();
	CLifeSystemCommentLog();
	/* vtable[1] */ virtual CLifeSystemCommentLog(CLifeSystemCommentLog*, int, void);
	void Initialise();
	void Step();
	void Enable(bool bEnable);
	void ClearMessages();
	void AddMissionComment(LocalisedString localisedString, float fTime, bool fadeOut);
	void RemoveMissionComment(LocalisedString localisedString);
	bool MessageDisplaying(LocalisedString localisedString);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport);
private:
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand);
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<CLifeSystemCommentLog::MissionComment,fuz::fixed_list_node_pointers> *data;
};

extern float DeadPlayerAlphaMod;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CLifeSystemCommentLog::IUserCommand virtual table[4];
extern __vtbl_ptr_type CLifeSystemCommentLog virtual table[4];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CLifeSystemCommentLog,ESingletonType_LifeCommentLog,ECageType_End> singleton_commentLog;
extern MAv4 missionText_colour;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void CLifeSystemCommentLog::~CLifeSystemCommentLog(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
fixed_list_node_pointers* fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(MissionComment &val);
creator_function_return_type hamster::CHamsterObjectCreator<CLifeSystemCommentLog, CLifeSystemCommentLog>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_LifeSystemCommentLog.cppuAaaaa();

#endif // PROJECTS_DRIVER4_LIFE_LIFESYSTEMCOMMENTLOG_H
