// STATUS: NOT STARTED

#include "ScriptedCounter.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

ScriptedCounter* ScriptedCounter::ScriptedCounter() {}

ScriptedCounter* ScriptedCounter::ScriptedCounter(ScriptedCounter &other) {}

void ScriptedCounter::~ScriptedCounter(int __in_chrg) {}

ScriptedCounter* ScriptedCounter::ScriptedCounter(InternalScriptCounter *pCounter) {}

ScriptedCounter& ScriptedCounter::operator=(ScriptedCounter &other) {}

void ScriptedCounter::Increment() {}

void ScriptedCounter::Decrement() {}

void ScriptedCounter::Add(int value) {}

void ScriptedCounter::SetValue(int value) {}

int ScriptedCounter::GetValue() {}

int ScriptedCounter::GetNameIndex() {}
