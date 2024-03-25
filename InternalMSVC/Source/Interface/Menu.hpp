#pragma once

namespace MenuUI {
	extern bool Visible;
	extern bool turnOffIcons;
	extern ID3D11ShaderResourceView* spwico;

	void Init();
	void D3DInit(HWND, ID3D11Device*, ID3D11DeviceContext*);
	void Render();

	void AddStreamProofWarn(const ImVec2 offset);
	__forceinline void AddStreamProofWarn() {
		AddStreamProofWarn(ImVec2(0, 2));
	}

	__forceinline void AddSubSpacing() {
		ImGui::Dummy(ImVec2(0, 4));
	}
	__forceinline void AddSpacing() {
		ImGui::Dummy(ImVec2(0, 8));
	}
}