// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_TEXTFILEITEM_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_TEXTFILEITEM_H

struct TextFileItem {
private:
	uint16 m_StringID;
	uint16 m_ItemIndex;
	CStringCollection *m_pStringCollection;
	
public:
	TextFileItem(uint16 stringID, uint16 itemIndex, CStringCollection *pStringCollection);
	TextFileItem();
	TextFileItem();
	TextFileItem(TextFileItem*, int, void);
	int GetIndex();
	bool IsValid();
	TextFileItem& operator=(TextFileItem &other);
private:
	TextFileItem* operator&();
	TextFileItem* operator&();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void TextFileItem::~TextFileItem(int __in_chrg);

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_TEXTFILEITEM_H
