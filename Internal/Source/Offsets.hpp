#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <thread>

namespace Offsets
{
	uint64_t BanFunction = 0; // ban function is virtualized
}