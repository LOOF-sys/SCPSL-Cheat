#pragma once

enum EffectClassification_ {
	EffectClassification_Negative = 0,
	EffectClassification_Mixed,
	EffectClassification_Positive
};

class StatusEffectBase : public NetworkBehaviour {
public:
	static Il2CppWrapClass* GetClass();

	EffectClassification_ GetClassification();
};