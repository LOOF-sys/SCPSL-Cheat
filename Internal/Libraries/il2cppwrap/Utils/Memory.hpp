#pragma once

namespace Memory {
	// Used for a single match
	uint64_t ScanForPattern(HMODULE mdl, const char* pattern);

	// Used for multiple matches
	uint64_t* ScanForPattern(HMODULE mdl, const char* pattern, size_t* size);
}