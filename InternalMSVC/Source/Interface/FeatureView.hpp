#pragma once

namespace FeatureView {
	extern bool Visible;

	extern bool ShowAudio;

	void Init(CustomRenderTarget* rt, UINT w, UINT h);
	void Render(CustomRenderTarget* rt, UINT w, UINT h);
}