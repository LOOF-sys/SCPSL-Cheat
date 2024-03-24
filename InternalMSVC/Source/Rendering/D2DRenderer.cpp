#include "../Source.hpp"

#pragma region Variables

static ID2D1Factory* m_d2dFactory = nullptr;
static IDXGISurface* m_d2dSurface = nullptr;
static ID2D1RenderTarget* m_d2dRenderTarget = nullptr;

#pragma endregion

static bool D2DRenderer::InitD2D() {
	HRESULT hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, &m_d2dFactory);
	if (FAILED(hr) || !m_d2dFactory) {
#if !PRODUCTION
		logger->Error("Failed tor create d2d factory");
#else
		logger->Error("[0x3_1]: 0x1");
#endif
		return;
	}
}
static void D2DRenderer::DestroyD2D() {

}

static void D2DRenderer::CreateD3DResources(HWND hwnd, ID3D11Device* device, ID3D11DeviceContext* ctx) {
	
}
static void D2DRenderer::CreateSwapResources(IDXGISwapChain* swap, ID3D11RenderTargetView* rt, UINT w, UINT h) {
	if (!m_d2dFactory)
		return;
	
	if (!m_d2dSurface) {
		HRESULT hr = swap->GetBuffer(0, IID_PPV_ARGS(&m_d2dSurface));
		if (FAILED(hr) || !m_d2dSurface) {
#if !PRODUCTION
			logger->Error("Failed to get surface");
#else
			loger->Error("[0x3_4] 0x1");
#endif
			return;
		}
	}

	if (!m_d2dRenderTarget) {
		float dpi = GetDpiForWindow(_g->GetWindow());
		D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
			D2D1_RENDER_TARGET_TYPE_DEFAULT,
			D2D1::PixelFormat(DXGI_FORMAT_UNKNOWN, D2D1_ALPHA_MODE_PREMULTIPLIED),
			dpi,
			dpi
		);

		HRESULT hr = m_d2dFactory->CreateDxgiSurfaceRenderTarget(
			m_d2dSurface,
			&props,
			(ID2D1RenderTarget**)&m_d2dRenderTarget
		);

		if (FAILED(hr) || !m_d2dRenderTarget) {
#if !PRODUCTION
			logger->Error("Failed to create rendertarget");
#else
			logger->Error("[0x3_2]: 0x2");
#endif 
			return;
		}
	}
}

static bool D2DRenderer::Present(IDXGISwapChain* swap, UINT sync, UINT flags) {
	return false;
}
/*static bool D2DRenderer::WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
	return false;
}*/

static void D2DRenderer::DestroyD3DResources() {

}
static void D2DRenderer::DestroySwapResources() {
	if (m_d2dRenderTarget) {
		m_d2dRenderTarget->Release();
		m_d2dRenderTarget = nullptr;
	}

	if (m_d2dSurface) {
		m_d2dSurface->Release();
		m_d2dSurface = nullptr;
	}
}