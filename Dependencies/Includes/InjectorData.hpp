#pragma once
#include <cstdint>

#define INJECTOR_VERSION 1

struct InjectorData {
	uint16_t DataSize;
	uint32_t InjectorVersion;
};