// STATUS: NOT STARTED

#include "TextFileItem.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

TextFileItem* TextFileItem::TextFileItem() {}

TextFileItem* TextFileItem::TextFileItem(TextFileItem &other) {}

TextFileItem* TextFileItem::TextFileItem(uint16 stringID, uint16 itemIndex, CStringCollection *pStringCollection) {}

void TextFileItem::~TextFileItem(int __in_chrg) {}

bool TextFileItem::IsValid() {}

int TextFileItem::GetIndex() {}

TextFileItem& TextFileItem::operator=(TextFileItem &other) {}
