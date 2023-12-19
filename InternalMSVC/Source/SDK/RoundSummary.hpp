#pragma once

class RoundSummary : public NetworkBehaviour {
public:
	static Il2CppWrapClass* GetClass();
	static RoundSummary* GetSingleton();

	bool IsRoundEnd() {
		return GetFieldValue<bool>(I2CHS("_roundEnded"));
	}
};