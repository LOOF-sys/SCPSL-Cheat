#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <thread>

namespace Offsets
{
	/* GameAssembly.dll + Offset */
	uint64_t GetWalkSpeed = 0x4D9690; // float return value
}