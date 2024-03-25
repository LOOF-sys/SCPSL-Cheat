#pragma once

namespace FeatureView {
	extern bool Visible;

	extern bool ShowAudio;

	bool FVInit();
	void InitResources(CustomRenderTarget* rt);

	void Render(CustomRenderTarget* rt, UINT w, UINT h);

	void DestroyResources();
	void FVDestroy();
}