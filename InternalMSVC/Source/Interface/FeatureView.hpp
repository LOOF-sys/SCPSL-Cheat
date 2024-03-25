#pragma once

namespace FeatureView {
	extern bool Visible;

	extern bool ShowAudio;

	void Init();
	void InitResources(CustomRenderTarget* rt);

	void Render(CustomRenderTarget* rt, UINT w, UINT h);

	void DestroyResources();
	void Destroy();
}