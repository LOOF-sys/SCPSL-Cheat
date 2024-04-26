#pragma once

class CrosshairBase {
public:
	CrosshairManager* manager = nullptr;

	virtual const char* Name() = 0;

	virtual void OnRender(CustomRenderTarget* rt, float cx, float cy) {}
	virtual void OnReset() {}
};