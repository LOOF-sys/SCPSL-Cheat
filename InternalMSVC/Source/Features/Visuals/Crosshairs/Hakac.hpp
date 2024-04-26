#pragma once

class CrosshairHakac : public CrosshairBase {
public:
	const char* Name() override {
		return "Hakovy kriz";
	}

	void OnRender(CustomRenderTarget* rt, float cx, float cy) override;
};