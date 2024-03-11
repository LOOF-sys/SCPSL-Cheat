#pragma once

namespace UnityEngine {
	class Input {
	public:
		static Il2CppWrapClass* GetClass();

		static Il2CppWrapMethod* GetKeyIntMethod();
		static bool GetKeyInt(uint32_t k);

		static Il2CppWrapMethod* GetKeyDownIntMethod();
		static bool GetKeyDownInt(uint32_t k);

		static Il2CppWrapMethod* GetkeyUpIntMethod();
		static bool GetKeyUpInt(uint32_t k);
	};
}