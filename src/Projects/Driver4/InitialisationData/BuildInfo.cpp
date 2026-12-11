// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/InitialisationData/BuildInfo.cpp
#include "dpl.h"
#include <string.h>
#include <vector>

// 0x17f0b8 CBuildInfo::CheckForBuildInfoChunk
bool CBuildInfo::CheckForBuildInfoChunk(char *filename, struct CFileChunker &fileChunk) {
	SBuildInfo info;
	bool foundChunk = false;
	if (GetBuildInfo(filename) != (char *)0)
		return foundChunk;
	size_t nNumChunks = fileChunk.GetChunkCount();
	if (nNumChunks != 0) {
		size_t i = 0;
		do {
			uint32 ctx = fileChunk.GetChunkContext(i);
			size_t next = i + 1;
			if (ctx == 0x464e4942) {
				uint32 realChunkSize = fileChunk.GetSectorChunkSize(i, 0);
				uint32 chunkSize = fileChunk.GetChunkSize(i);
				// PS2 reserves ((realChunkSize + 15) / 16) * 16 bytes on the stack
				size_t reserve = (size_t)((realChunkSize + 0xf) >> 4) * 16;
				std::vector<char> buf((reserve > (size_t)chunkSize + 1 ? reserve : (size_t)chunkSize + 1));
				fileChunk.GetChunkData(i, buf.data(), CCT_COPY);
				while (fileChunk.IsBusy()) {
				}
				buf[chunkSize] = 0;
				foundChunk = true;
				strncpy(info.m_filename, filename, 0x800);
				strncpy(info.m_buildInfo, buf.data(), 0x800);
				info.m_filename[0x7ff] = '\0';
				info.m_buildInfo[0x7ff] = '\0';
				if (chunkSize < 0x800) info.m_buildInfo[chunkSize] = '\0';
				fixed_list_node_pointers *node = m_buildInfo.m_allocator.allocate(info);
				node->next = &m_buildInfo.m_end;
				node->prev = m_buildInfo.m_end.prev;
				m_buildInfo.m_end.prev->next = node;
				m_buildInfo.m_end.prev = node;
			}
			i = next;
		} while (i < nNumChunks);
	}
	return foundChunk;
}

// 0x17f260 CBuildInfo::ClearBuildInfoData
void CBuildInfo::ClearBuildInfoData() {
	int n = (int)m_buildInfo.m_allocator.m_size - 1;
	if (n != -1) {
		do {
			fixed_list_node_pointers *last = m_buildInfo.m_end.prev;
			n = n - 1;
			fixed_list_node_pointers *prev2 = last->prev;
			last->prev = m_buildInfo.m_allocator.m_next_free;
			m_buildInfo.m_allocator.m_next_free = last;
			size_t sz = m_buildInfo.m_allocator.m_size;
			m_buildInfo.m_allocator.m_num_freed = m_buildInfo.m_allocator.m_num_freed + 1;
			m_buildInfo.m_allocator.m_size = sz - 1;
			prev2->next = &m_buildInfo.m_end;
			m_buildInfo.m_end.prev = prev2;
		} while (n != -1);
	}
}

// 0x17f2d8 CBuildInfo::DumpBuildInfo
void CBuildInfo::DumpBuildInfo() {
	fixed_list_node_pointers *p = m_buildInfo.m_end.next;
	fixed_list_node_pointers *end = &m_buildInfo.m_end;
	if (p != end) {
		for (p = p->next; p != end; p = p->next) {
		}
	}
}

// 0x17f360 CBuildInfo::GetBuildInfo
char *CBuildInfo::GetBuildInfo(char *filename) {
	fixed_list_node_pointers *p = m_buildInfo.m_end.next;
	char *result = (char *)0;
	while (p != &m_buildInfo.m_end) {
		fixed_list_node_SBuildInfo_ *node = (fixed_list_node_SBuildInfo_ *)p;
		int cmp = strcmp(node->value.m_filename, filename);
		char *info = node->value.m_buildInfo;
		p = p->next;
		if (cmp == 0) result = info;
	}
	return result;
}
