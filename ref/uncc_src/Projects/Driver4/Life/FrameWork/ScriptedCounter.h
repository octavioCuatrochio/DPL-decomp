// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_SCRIPTEDCOUNTER_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_SCRIPTEDCOUNTER_H

struct InternalScriptCounter {
	short int nameIndex;
	short int value;
};

struct ScriptedCounter {
private:
	InternalScriptCounter *m_pCounter;
	
protected:
	ScriptedCounter(InternalScriptCounter *pCounter);
public:
	ScriptedCounter();
	ScriptedCounter();
	ScriptedCounter(ScriptedCounter*, int, void);
	ScriptedCounter& operator=(ScriptedCounter &other);
	void Increment();
	void Decrement();
	void Add(int value);
	void SetValue(int value);
	int GetValue();
	int GetNameIndex();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void ScriptedCounter::~ScriptedCounter(int __in_chrg);

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_SCRIPTEDCOUNTER_H
