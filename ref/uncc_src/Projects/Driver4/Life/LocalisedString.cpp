// STATUS: NOT STARTED

#include "LocalisedString.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

LocalisedString* LocalisedString::LocalisedString() {}

LocalisedString* LocalisedString::LocalisedString(int index) {}

LocalisedString* LocalisedString::LocalisedString(LocalisedString &other) {}

void LocalisedString::~LocalisedString(int __in_chrg) {}

LocalisedString* LocalisedString::LocalisedString(char *nonLocalisedString) {}

LocalisedString& LocalisedString::operator=(LocalisedString &other) {}

void LocalisedString::SetNonLocalisedString(char *nonLocalisedString) {}

void LocalisedString::SetUTFString(UTF16 *UTFString) {}

void LocalisedString::SetMissionID(int id) {}

int LocalisedString::GetMissionID() {}

uint32 LocalisedString::GetTextID() {}

bool LocalisedString::IsValid() {}

bool LocalisedString::operator==(LocalisedString &other) {}

bool LocalisedString::operator!=(LocalisedString &other) {}

bool LocalisedString::IsLocalised() {
	LocalisedString *this;
}

char* LocalisedString::GetNonLocalisedString() {}

UTF16* LocalisedString::GetUTFString() {}
