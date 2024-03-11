#pragma once

class StandardVoiceModule : public Il2CppWrapObject {
public:
	static Il2CppWrapClass* GetClass();

	static Il2CppWrapMethod* GetProcessKeyMethod();
	bool ProcessKey(uint32_t k, bool* prev, Il2CppObject* watch);
};