#pragma once

typedef bool(__fastcall* fGetKeyX)(uint32_t, void*);

namespace Hooks {
	extern fGetKeyX oGetKey;
	extern fGetKeyX oGetKeyDown;
	extern fGetKeyX oGetKeyUp;

	bool __fastcall hkGetKeyDown(uint32_t key, void* method);
	bool __fastcall hkGetKey(uint32_t key, void* method);
	bool __fastcall hkGetKeyUp(uint32_t key, void* method);

	bool InitUnity();
	bool HookUnity();
}