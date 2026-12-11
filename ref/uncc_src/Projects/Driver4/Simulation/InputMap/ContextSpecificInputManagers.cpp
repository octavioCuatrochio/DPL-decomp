// STATUS: NOT STARTED

#include "ContextSpecificInputManagers.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CSIM_detail::impl::init(EActionMap type) {
	EInputAction start;
	DataUnion *data;
}
