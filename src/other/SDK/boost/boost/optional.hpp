// STATUS: PORTED
// bucket: auto   PS2 file: other/SDK/boost/boost/optional.hpp
// Bodies: python3 -I tools/agent.py body other/SDK/boost/boost/optional.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3be750 boost::optional_detail::optional_base<file_chunker::CChunk>::is_initialized
bool boost__optional_detail__optional_base_file_chunker__CChunk_::is_initialized() {
  return this->m_initialized;
}

// 0x3c73f8 boost::optional_detail::optional_base<unsigned int>::is_initialized
bool boost__optional_detail__optional_base_unsigned_int_::is_initialized() {
  return this->m_initialized;
}

