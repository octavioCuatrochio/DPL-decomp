// STATUS: NOT STARTED

#include "LifeActorIterator.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void LifeActorIterator::DeleteActor() {
	SHamsterDelete d;
}

LifeActorIterator* LifeActorIterator::LifeActorIterator() {}

LifeActorIterator* LifeActorIterator::LifeActorIterator(LifeActorIterator &other) {}

LifeActorIterator* LifeActorIterator::LifeActorIterator(CAutoPtr<ILifeActorCollection,int> collection) {}

void LifeActorIterator::~LifeActorIterator(int __in_chrg) {}

void LifeActorIterator::Next() {}

void LifeActorIterator::Reset() {}

void LifeActorIterator::Remove() {}

bool LifeActorIterator::IsDone() {}

ILifeActor* LifeActorIterator::GetActor() {}

ILifeActor* LifeActorIterator::GetActor() {}

LifeActorIterator& LifeActorIterator::operator=(LifeActorIterator &other) {
	LifeActorIterator *this;
}

LifeActorIterator& LifeActorIterator::operator++() {}

LifeActorIterator LifeActorIterator::operator++() {
	LifeActorIterator old;
	LifeActorIterator &other;
	LifeActorIterator *this;
}

ILifeActor* LifeActorIterator::operator->() {}

ILifeActor* LifeActorIterator::operator->() {}

void void hamster::SHamsterDelete::operator()<ILifeActor>(ILifeActor *pPointer) {
	ECageType eCage;
	ILifeActor *ptr;
	ECageType eCage;
}
