#pragma once

class __declspec(uuid("30a6315f-06ac-42f0-afea-86d043f0871b")) HitSound : public Feature {
public:
	const wchar_t* Name() override {
		return L"Hit Sound";
	}

	void Start() override;

	const char** GetSounds(int* numSounds);

	int CurrSoundIdx = 0;
};