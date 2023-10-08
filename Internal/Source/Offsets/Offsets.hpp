#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <thread>

namespace Offsets
{
	/* GameAssembly.dll + Offset */
	uint64_t GetWalkSpeedOffset();
	uint64_t GetSetMouseLockOffset();
	uint64_t GetSetPositionOffset();
	uint64_t GetFPCConstructorOffset();
	uint64_t GetGetPositionOffset();
}