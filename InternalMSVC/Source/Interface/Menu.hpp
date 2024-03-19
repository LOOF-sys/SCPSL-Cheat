#pragma once

namespace MenuUI {
	extern bool Visible;
	extern bool turnOffIcons;
	extern ID3D11ShaderResourceView* spwico;

	void Init();
	void D3DInit(ID3D11Device* device, IDXGISwapChain* swap);
	void Render();

	void AddStreamProofWarn(const ImVec2 offset);
	__forceinline void AddStreamProofWarn() {
		AddStreamProofWarn(ImVec2(0, 2));
	}
}