#include "../Includes.hpp"
#include <vector>

#define INRANGE(x, a, b) (x >= a && x <= b)
#define getBits(x) (INRANGE((x & (~0x20)), 'A', 'F') ? ((x & (~0x20)) - 'A' + 0xA) : (INRANGE(x, '0', '9') ? x - '0' : 0))
#define getByte(x) (getBits(x[0]) << 4 | getBits(x[1]))

uint64_t Memory::ScanForPattern(HMODULE mdl, const char* pattern) {
	const char* pat = pattern;
	uint64_t first = 0;
	uint64_t rangeStart = (uint64_t)mdl;
	MODULEINFO modinfo;

	GetModuleInformation(GetCurrentProcess(), mdl, &modinfo, sizeof(MODULEINFO));
	uint64_t rangeEnd = rangeStart + modinfo.SizeOfImage;

	for (uint64_t cur = rangeStart; cur < rangeEnd; cur++) {
		if (!*pat) {
			return first;
		}

		if (*(PBYTE)pat == '\?' || *(BYTE*)cur == getByte(pat)) {
			if (!first)
				first = cur;

			if (!pat[2]) {
				return first;
			}

			if (*(PWORD)pat == '\?\?' || *(PBYTE)pat != '\?')
				pat += 3;
			else
				pat += 2;
		}
		else {
			pat = pattern;
			first = 0;
		}
	}

	return 0;
}
uint64_t* Memory::ScanForPattern(HMODULE mdl, const char* pattern, size_t* size) {
	std::vector<uint64_t> matched;

	MODULEINFO modinfo;
	GetModuleInformation(GetCurrentProcess(), mdl, &modinfo, sizeof(MODULEINFO));

	const char* pat = pattern;
	uint64_t first = 0;
	uint64_t rangeStart = (uint64_t)mdl;
	uint64_t rangeEnd = rangeStart + modinfo.SizeOfImage;

	for (uint64_t cur = rangeStart; cur < rangeEnd; cur++) {
		if (!*pat) {
			matched.push_back(first);

			first = 0;
			pat = pattern;
			continue;
		}

		if (*(BYTE*)pat == '\?' || *(BYTE*)cur == getByte(pat)) {
			if (!first)
				first = cur;

			if (!pat[2]) {
				matched.push_back(first);

				first = 0;
				pat = pattern;
				continue;
			}

			if (*(WORD*)pat == '\?\?' || *(BYTE*)pat != '\?')
				pat += 3;
			else pat += 2;
		}
		else {
			pat = pattern;
			first = 0;
		}
	}

	*size = matched.size(); // Set the size so the we know how many addrs we found
	uint64_t* result = new uint64_t[*size]; // Create a new array so we actually get the matched addresses

	// Assign values to the results
	for (size_t i = 0; i < *size; i++)
		result[i] = matched.at(i); // Gets the value at <i>

	return result;
}