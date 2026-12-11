// STATUS: NOT STARTED

#include "HornInput.h"

bool horn_input::g_enabled;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void horn_input::Enable(bool enable) {}

bool horn_input::IsEnabled() {}
