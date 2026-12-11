// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Fundamental/algorithm/crc.hpp
// Bodies: python3 -I tools/agent.py body Projects/Fundamental/algorithm/crc.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b0478 unsigned int ri_detail::crc2<void>
unsigned int unsigned_int_ri_detail__crc2_void_(void *data, unsigned int data_size, unsigned int initial_value) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int *table_end;
	// unsigned int *table;
	// unsigned int i;
	// unsigned int value;
	// int j;
	if (_Q29ri_detail33crc2__H1Zv_9ri_detailPCvUiUi_Ui_0_s_table__guard == 0) {
		unsigned int *table = _Q29ri_detail33crc2__H1Zv_9ri_detailPCvUiUi_Ui_0_s_table.m_table;
		for (unsigned int i = 0; i != 256; i++) {
			unsigned int value = i ^ 0xff;
			int j = 8;
			do {
				unsigned int shifted = value >> 1;
				j--;
				value = (value & 1) ? (shifted ^ 0xedb88320u) : shifted;
			} while (0 < j);
			table[i] = value ^ 0xff000000u;
		}
		_Q29ri_detail33crc2__H1Zv_9ri_detailPCvUiUi_Ui_0_s_table__guard = 1;
	}
	const unsigned char *p = (const unsigned char *)data;
	while (data_size != 0) {
		data_size--;
		initial_value = (initial_value >> 8) ^ _Q29ri_detail33crc2__H1Zv_9ri_detailPCvUiUi_Ui_0_s_table.m_table[(*p++ ^ initial_value) & 0xff];
	}
	return initial_value;
}

