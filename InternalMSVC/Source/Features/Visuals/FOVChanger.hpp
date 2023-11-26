#pragma once

class __declspec(uuid("a4604408-1e67-4a25-b628-8f860983985c")) FOVChanger : public Feature {
public:
	void Start() override;
	void Update() override;

	float targetFOV = 70.f;
};