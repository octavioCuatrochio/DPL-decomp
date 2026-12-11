// STATUS: NOT STARTED

#include "LifeNodeIterator.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void LifeNodeIterator::DeleteNode() {
	SHamsterDelete d;
}

LifeNodeIterator* LifeNodeIterator::LifeNodeIterator() {}

LifeNodeIterator* LifeNodeIterator::LifeNodeIterator(LifeNodeIterator &other) {}

LifeNodeIterator* LifeNodeIterator::LifeNodeIterator(CAutoPtr<ILifeNodeCollection,int> collection) {}

void LifeNodeIterator::~LifeNodeIterator(int __in_chrg) {}

void LifeNodeIterator::Next() {}

void LifeNodeIterator::Reset() {}

void LifeNodeIterator::Remove() {}

bool LifeNodeIterator::IsDone() {}

ILifeNode* LifeNodeIterator::GetNode() {}

ILifeNode* LifeNodeIterator::GetNode() {}

LifeNodeIterator& LifeNodeIterator::operator=(LifeNodeIterator &other) {
	LifeNodeIterator *this;
}

LifeNodeIterator& LifeNodeIterator::operator++() {}

LifeNodeIterator LifeNodeIterator::operator++() {
	LifeNodeIterator old;
	LifeNodeIterator &other;
	LifeNodeIterator *this;
}

ILifeNode* LifeNodeIterator::operator->() {}

ILifeNode* LifeNodeIterator::operator->() {}

void void hamster::SHamsterDelete::operator()<ILifeNode>(ILifeNode *pPointer) {
	ECageType eCage;
	ILifeNode *ptr;
	ECageType eCage;
}
