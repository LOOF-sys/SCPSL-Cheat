#pragma once

typedef char* (__cdecl* fGetEnv)(const char*);
typedef wchar_t* (__cdecl* fWGetEnv)(const wchar_t*);

namespace Spoofer {
	extern fGetEnv oGetEnv;
	extern fWGetEnv oWGetEnv;

	void Test();
}