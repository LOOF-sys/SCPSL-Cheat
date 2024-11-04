/*#include <Windows.h>
#include <dwmapi.h>
#include <map>
#include <iostream>

#include "DXManager.hpp"*/

#include "../Source.hpp"
#include <dwmapi.h>

// Needed due to DwmExtendFrameIntoClientArea
#pragma comment(lib, "dwmapi.lib")

#pragma region Types & Definitions

typedef HRESULT(WINAPI* fPresent)(IDXGISwapChain*, UINT, UINT);
typedef HRESULT(WINAPI* fResizeBuffers)(IDXGISwapChain*, UINT, UINT, UINT, DXGI_FORMAT, UINT);
typedef LRESULT(WINAPI* fWndProc)(HWND, UINT, WPARAM, LPARAM);

#define cprop(type, ns, name, target) type ns##Get##name() { return target; } void ns##Set##name(type v)
//#define GetCallback(name, type) static CallbacksHolder* name = nullptr; if (!name) name = callbacks[type]
#define GetCallback(name, type) static CallbacksHolder* name##_ptr = nullptr; if (!name##_ptr) name##_ptr = callbacks[type];
//#define ExecCallbacks(name, ftype, args) if (name) for (int i = 0; i < name->count; i++) { Callback cb = name->callbacks[i]; cb.GetAs<ftype>()args; } 
#define ExecCallbacks(name, ftype, args) if (name##_ptr && name##_ptr->callbacks) { CallbacksHolder name##_s = *name##_ptr; for (int i = 0; i < name##_s.count; i++) { Callback cb = name##_s.callbacks[i]; cb.GetAs<ftype>()args; } }

#define OVERLAY_TITLE L"Render Test"
#define OVERLAY_CLASS L"DXM_PICO"
#define OVERLAY_HINSTANCE _g->myModule // Replace this to 0 if you want

struct Callback {
	void* func;
	int id;

	template<typename T>
	T GetAs() {
		return (T)func;
	}
};
struct CallbacksHolder {
	Callback* callbacks;
	int count;
	int id_cntr;
};

#pragma endregion
#pragma region MinHook

#ifndef MH_ALL_HOOKS
#define MH_ALL_HOOKS NULL

// MinHook Error Codes.
typedef enum MH_STATUS
{
	// Unknown error. Should not be returned.
	MH_UNKNOWN = -1,

	// Successful.
	MH_OK = 0,

	// MinHook is already initialized.
	MH_ERROR_ALREADY_INITIALIZED,

	// MinHook is not initialized yet, or already uninitialized.
	MH_ERROR_NOT_INITIALIZED,

	// The hook for the specified target function is already created.
	MH_ERROR_ALREADY_CREATED,

	// The hook for the specified target function is not created yet.
	MH_ERROR_NOT_CREATED,

	// The hook for the specified target function is already enabled.
	MH_ERROR_ENABLED,

	// The hook for the specified target function is not enabled yet, or already
	// disabled.
	MH_ERROR_DISABLED,

	// The specified pointer is invalid. It points the address of non-allocated
	// and/or non-executable region.
	MH_ERROR_NOT_EXECUTABLE,

	// The specified target function cannot be hooked.
	MH_ERROR_UNSUPPORTED_FUNCTION,

	// Failed to allocate memory.
	MH_ERROR_MEMORY_ALLOC,

	// Failed to change the memory protection.
	MH_ERROR_MEMORY_PROTECT,

	// The specified module is not loaded.
	MH_ERROR_MODULE_NOT_FOUND,

	// The specified function is not found.
	MH_ERROR_FUNCTION_NOT_FOUND
} MH_STATUS;

#ifdef __cplusplus
extern "C" {
#endif

	// Creates a hook for the specified target function, in disabled state.
	// Parameters:
	//   pTarget     [in]  A pointer to the target function, which will be
	//                     overridden by the detour function.
	//   pDetour     [in]  A pointer to the detour function, which will override
	//                     the target function.
	//   ppOriginal  [out] A pointer to the trampoline function, which will be
	//                     used to call the original target function.
	//                     This parameter can be NULL.
	MH_STATUS WINAPI MH_CreateHook(LPVOID pTarget, LPVOID pDetour, LPVOID* ppOriginal);

	// Removes an already created hook.
	// Parameters:
	//   pTarget [in] A pointer to the target function.
	MH_STATUS WINAPI MH_RemoveHook(LPVOID pTarget);

	// Enables an already created hook.
	// Parameters:
	//   pTarget [in] A pointer to the target function.
	//                If this parameter is MH_ALL_HOOKS, all created hooks are
	//                enabled in one go.
	MH_STATUS WINAPI MH_EnableHook(LPVOID pTarget);

	// Disables an already created hook.
	// Parameters:
	//   pTarget [in] A pointer to the target function.
	//                If this parameter is MH_ALL_HOOKS, all created hooks are
	//                disabled in one go.
	MH_STATUS WINAPI MH_DisableHook(LPVOID pTarget);

	// Queues to enable an already created hook.
	// Parameters:
	//   pTarget [in] A pointer to the target function.
	//                If this parameter is MH_ALL_HOOKS, all created hooks are
	//                queued to be enabled.
	MH_STATUS WINAPI MH_QueueEnableHook(LPVOID pTarget);

	// Queues to disable an already created hook.
	// Parameters:
	//   pTarget [in] A pointer to the target function.
	//                If this parameter is MH_ALL_HOOKS, all created hooks are
	//                queued to be disabled.
	MH_STATUS WINAPI MH_QueueDisableHook(LPVOID pTarget);

	// Applies all queued changes in one go.
	MH_STATUS WINAPI MH_ApplyQueued(VOID);

	// Translates the MH_STATUS to its name as a string.
	const char* WINAPI MH_StatusToString(MH_STATUS status);

#ifdef __cplusplus
}
#endif
#endif

#pragma endregion

#pragma region Variables

// D3D resouces that the overlay owns
static ID3D11Device* m_OverlayDevice = nullptr;
static ID3D11DeviceContext* m_OverlayContext = nullptr;
static IDXGISwapChain* m_OverlaySwap = nullptr;
static ID3D11RenderTargetView* m_OverlayRenderTarget = nullptr;

// D3D resources that the hook uses
static ID3D11Device* m_HookDevice = nullptr;
static ID3D11DeviceContext* m_HookContext = nullptr;
static IDXGISwapChain* m_HookSwap = nullptr;
static ID3D11RenderTargetView* m_HookRenderTarget = nullptr; // This is the only resource that the hook owns from D3D

// The swap chain vtable
static uintptr_t* m_arrVTable = nullptr;

// Callbacks
static std::map<DXManager::CALLBACK_TYPE, CallbacksHolder*> callbacks;

// Threads
static HANDLE m_OverlayMsgThread = 0;

// Windows
static HWND m_TargetWindow = 0;
static HWND m_OverlayWindow = 0;

// Properties
static bool m_bUseHook = true;
static bool m_bUseOverlay = false;
static bool m_bHideOverlay = false;
static bool m_bIsExternal = false;

// Misc vars
static bool m_bOverlayFinished = true;
static bool m_bCloseOverlay = false;
static bool m_bOverlayClickable = false;
static int m_iHookError = 0;
static int m_iOverlayError = 0;

// Original functions
static fPresent oPresent;
static fResizeBuffers oResize;
static fWndProc oWndProc;

#pragma endregion
#pragma region Functions

static LRESULT WINAPI OverlayProcessMessage(HWND, UINT, WPARAM, LPARAM);

static WNDCLASSEX OvCreateWndClass() {
	WNDCLASSEX wc = { 0 };
	wc.cbSize = sizeof(WNDCLASSEX);
	wc.style = 0;
	wc.lpfnWndProc = OverlayProcessMessage;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = OVERLAY_HINSTANCE;
	wc.hIcon = 0;
	wc.hCursor = 0;
	wc.hbrBackground = 0;
	wc.lpszMenuName = 0;
	wc.lpszClassName = OVERLAY_CLASS;
	wc.hIconSm = LoadIcon(0, IDI_APPLICATION);

	return wc;
}
static HWND OvCreateWindow(HWND target) {
	POINT Pos{ 0 };
	RECT WndRect{ 0 };
	if (target) {
		if (!GetClientRect(target, &WndRect)) {
			//*code = 1;
			return 0;
		}

		if (!ClientToScreen(target, &Pos)) {
			//*code = 2;
			return 0;
		}
	}
	else {
		WndRect.right = 100;
		WndRect.bottom = 100;
	}

	WndRect.left = Pos.x;
	WndRect.top = Pos.y;

	MARGINS m{ 0 };
	m.cxLeftWidth = WndRect.left - 3.f;
	m.cyTopHeight = WndRect.top - 3.f;
	m.cxRightWidth = WndRect.right + 3.f;
	m.cyBottomHeight = WndRect.bottom + 3.f;

	HWND wnd = CreateWindowEx(
		0,
		OVERLAY_CLASS,
		OVERLAY_TITLE,
		WS_POPUP | WS_VISIBLE,
		m.cxLeftWidth,
		m.cyTopHeight,
		m.cxRightWidth,
		m.cyBottomHeight,
		0, 0, OVERLAY_HINSTANCE, 0
	);
	if (!wnd) {
		//*code = 3;
		return 0;
	}

	if (FAILED(DwmExtendFrameIntoClientArea(wnd, &m))) {
		//*code = 4;
		return 0;
	}

	if (m_bHideOverlay) {
		// Sets the overlay to be excluded from recorders and other stuff like screenshots
		SetWindowDisplayAffinity(m_OverlayWindow, WDA_EXCLUDEFROMCAPTURE);
	}

	long style = WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW;
	if (m_bOverlayClickable)
		style |= WS_EX_LAYERED;

	SetWindowLong(wnd, GWL_EXSTYLE, style);

	return wnd;
}
static bool OvCreateD3D(ID3D11Device** device, ID3D11DeviceContext** ctx, IDXGISwapChain** swap) {
	DXGI_SWAP_CHAIN_DESC scd{ 0 };
	scd.BufferCount = 2;
	scd.BufferDesc.Width = 0;
	scd.BufferDesc.Height = 0;
	scd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	scd.BufferDesc.RefreshRate.Numerator = 60;
	scd.BufferDesc.RefreshRate.Denominator = 1;
	scd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
	scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	scd.OutputWindow = m_OverlayWindow;
	scd.SampleDesc.Count = 1;
	scd.SampleDesc.Quality = 0;
	scd.Windowed = TRUE;
	scd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

	UINT flags = 0;
	flags |= D3D11_CREATE_DEVICE_BGRA_SUPPORT;

	const D3D_FEATURE_LEVEL levels[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };
	HRESULT res = D3D11CreateDeviceAndSwapChain(
		0,
		D3D_DRIVER_TYPE_HARDWARE,
		0,
		flags,
		levels,
		2,
		D3D11_SDK_VERSION,
		&scd,
		swap,
		device,
		nullptr,
		ctx
	);
	if (res == DXGI_ERROR_UNSUPPORTED)
		res = D3D11CreateDeviceAndSwapChain(
			0,
			D3D_DRIVER_TYPE_WARP,
			0,
			flags,
			levels,
			2,
			D3D11_SDK_VERSION,
			&scd,
			swap,
			device,
			nullptr,
			ctx
		);

	return res == S_OK;
}

#pragma endregion

#pragma region Hooks

static LRESULT WINAPI hkWndProc(HWND, UINT, WPARAM, LPARAM);

static bool skippedFirstFrame = false;
static bool d3dInited = false;
static bool m_bFinishedRendering = true;
static HRESULT WINAPI hkPresent(IDXGISwapChain* swap, UINT sync, UINT flags) {
	if (swap == m_OverlaySwap || !m_bUseHook)
		return oPresent(swap, sync, flags);

	// Skip the first frame as it can cause issues
	if (!skippedFirstFrame) {
		skippedFirstFrame = true;
		return oPresent(swap, sync, flags);
	}

	if (!d3dInited) {
		if (!m_HookSwap)
			m_HookSwap = swap;
		if (!m_HookDevice) {
			if (FAILED(swap->GetDevice(IID_PPV_ARGS(&m_HookDevice)))) {
				return oPresent(swap, sync, flags);
			}

			m_HookDevice->GetImmediateContext(&m_HookContext);
		}
		if (!m_TargetWindow) {
			DXGI_SWAP_CHAIN_DESC sd;
			swap->GetDesc(&sd);
			m_TargetWindow = sd.OutputWindow;
		}
		if (!m_HookRenderTarget) {
			ID3D11Texture2D* buff;
			swap->GetBuffer(0, IID_PPV_ARGS(&buff));
			m_HookDevice->CreateRenderTargetView(buff, 0, &m_HookRenderTarget);
			buff->Release();

			// This should be called every time we switch from overlay to hook
			// cause render target won't be initialized during overlay being active
			GetCallback(cbCreate, DXManager::CREATE_SWAP_RESOURCES);
			ExecCallbacks(cbCreate, fCreateSwapResources, (swap, m_HookRenderTarget, 0, 0));
		}

		if (!oWndProc)
			oWndProc = (WNDPROC)SetWindowLongPtr(m_TargetWindow, GWLP_WNDPROC, (LONG_PTR)hkWndProc);

		GetCallback(cbCreate2, DXManager::CREATE_D3D_RESOURCES);
		ExecCallbacks(cbCreate2, fCreateD3DResources, (m_TargetWindow, m_HookDevice, m_HookContext));

		d3dInited = true;
	}

	m_bFinishedRendering = false;

	GetCallback(cbPresent, DXManager::PRESENT);
	
	m_HookContext->OMSetRenderTargets(1, &m_HookRenderTarget, 0);

	if (cbPresent_ptr && cbPresent_ptr->callbacks) {
		CallbacksHolder cbPresent_s = *cbPresent_ptr;
		for (int i = 0; i < cbPresent_s.count; i++) {
			Callback cb = cbPresent_s.callbacks[i];
			if (cb.GetAs<fOnPresent>()(swap, sync, flags))
				return oPresent(swap, sync, flags);
		}
	}
	
	m_bFinishedRendering = true;
	return oPresent(swap, sync, flags);
}
static HRESULT WINAPI hkResizeBuffers(IDXGISwapChain* swap, UINT count, UINT w, UINT h, DXGI_FORMAT fmt, UINT flags) {
	fmt = DXGI_FORMAT_R8G8B8A8_UNORM;
	
	if (!m_HookSwap)
		return oResize(swap, count, w, h, fmt, flags);
	
	if (swap == m_OverlaySwap || !m_bUseHook)
		return oResize(swap, count, w, h, fmt, flags);
	
	// Get the callbacks
	GetCallback(cbCreate, DXManager::CREATE_SWAP_RESOURCES);
	GetCallback(cbDestroy, DXManager::DESTROY_SWAP_RESOURCES);

	// Clear swap resources
	ExecCallbacks(cbDestroy, fDestroySwapRersources, ());

	// Clear our swap resources
	if (m_HookRenderTarget) {
		m_HookContext->OMSetRenderTargets(0, 0, 0);
		m_HookRenderTarget->Release();
	}

	// Call the original function
	HRESULT hr = oResize(swap, count, w, h, fmt, flags);

	// Create our resources
	ID3D11Texture2D* buff;
	swap->GetBuffer(0, IID_PPV_ARGS(&buff));
	m_HookDevice->CreateRenderTargetView(buff, 0, &m_HookRenderTarget);
	buff->Release();

	// Create resources
	ExecCallbacks(cbCreate, fCreateSwapResources, (swap, m_HookRenderTarget, w, h));

	// Set new viewport
	D3D11_VIEWPORT vp;
	vp.Width = w;
	vp.Height = h;
	vp.MinDepth = 0;
	vp.MaxDepth = 1;
	vp.TopLeftX = 0;
	vp.TopLeftY = 0;

	m_HookContext->RSSetViewports(1, &vp);

	return hr;
}

static LRESULT WINAPI hkWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
	// This should prob not happen ever but just incase
	if (hwnd == m_OverlayWindow)
		return OverlayProcessMessage(hwnd, msg, wp, lp);

	GetCallback(cbWndProc, DXManager::WNDPROC);

	if (cbWndProc_ptr && cbWndProc_ptr->callbacks) {
		CallbacksHolder cbWndProc_s = *cbWndProc_ptr;
		for (int i = 0; i < cbWndProc_s.count; i++) {
			Callback cb = cbWndProc_s.callbacks[i];
			if (cb.GetAs<fOnWndProc>()(hwnd, msg, wp, lp))
				return TRUE;
		}
	}

	return CallWindowProc(oWndProc, hwnd, msg, wp, lp);
}

#pragma endregion
#pragma region Overlay Functions

static void OverlayResize(UINT w, UINT h) {
	if (!m_OverlaySwap)
		return;

	// Get the callbacks
	GetCallback(cbCreate, DXManager::CREATE_SWAP_RESOURCES);
	GetCallback(cbDestroy, DXManager::DESTROY_SWAP_RESOURCES);

	// Clear swap resources
	ExecCallbacks(cbDestroy, fDestroySwapRersources, ());

	if (m_OverlayRenderTarget) {
		m_OverlayContext->OMSetRenderTargets(0, 0, 0);
		m_OverlayRenderTarget->Release();
		m_OverlayRenderTarget = nullptr;
	}

	m_OverlaySwap->ResizeBuffers(0, w, h, DXGI_FORMAT_UNKNOWN, 0);

	// Create our render target
	ID3D11Texture2D* buff;
	m_OverlaySwap->GetBuffer(0, IID_PPV_ARGS(&buff));
	m_OverlayDevice->CreateRenderTargetView(buff, 0, &m_OverlayRenderTarget);
	buff->Release();

	// Create resources
	ExecCallbacks(cbCreate, fCreateSwapResources, (m_OverlaySwap, m_OverlayRenderTarget, w, h));
}
static LRESULT WINAPI OverlayProcessMessage(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
	GetCallback(cbWndProc, DXManager::WNDPROC);

	if (cbWndProc_ptr && cbWndProc_ptr->callbacks) {
		CallbacksHolder cbWndProc_s = *cbWndProc_ptr;
		for (int i = 0; i < cbWndProc_s.count; i++) {
			Callback cb = cbWndProc_s.callbacks[i];
			if (cb.GetAs<fOnWndProc>()(hwnd, msg, wp, lp))
				return FALSE;
		}
	}

	switch (msg) {
		case WM_DESTROY:
			PostQuitMessage(0);
			break;

		case WM_SIZE: {
			OverlayResize(LOWORD(lp), HIWORD(lp));

			break;
		}

		case WM_SYSCOMMAND:
			if ((wp & 0xfff0) == SC_KEYMENU)
				return FALSE;

			break;
	}

	return DefWindowProc(hwnd, msg, wp, lp);
}

static bool m_bOverlayRunning = false;
static void OverlayThread(bool createWnd) {
	if (m_bOverlayRunning)
		return;

	m_bOverlayRunning = true;
	m_iOverlayError = 0;

	WNDCLASSEX wc{ 0 };

	if (createWnd) {
		wc = OvCreateWndClass();
		if (!RegisterClassEx(&wc)) {
			m_iOverlayError = 1;

			DXManager::SetUseHook(true);
			goto EXIT_THREAD;
		}

		m_OverlayWindow = OvCreateWindow(m_TargetWindow);
		if (!m_OverlayWindow) {
			m_iOverlayError = 2;

			DXManager::SetUseHook(true);
			goto EXIT_THREAD;
		}
		
		// Create the D3D device, context and swap chain
		if (!OvCreateD3D(&m_OverlayDevice, &m_OverlayContext, &m_OverlaySwap)) {
			m_iOverlayError = 3;

			DXManager::SetUseHook(true);
			goto EXIT_THREAD;
		}
	}

	while (!m_bCloseOverlay) {
		if (m_bUseOverlay) {
			m_bOverlayFinished = false;

			// Show the window
			ShowWindow(m_OverlayWindow, SW_SHOW);
			if (!UpdateWindow(m_OverlayWindow)) {
				m_iOverlayError = 4;
				break;
			}

			DXManager::MakeOverlayClickable(m_bOverlayClickable);

			// Get the callbacks
			GetCallback(cbD3DCreate, DXManager::CREATE_D3D_RESOURCES);
			GetCallback(cbSwapCreate, DXManager::CREATE_SWAP_RESOURCES);

			GetCallback(cbPresent, DXManager::PRESENT);

			GetCallback(cbD3DDestroy, DXManager::DESTROY_D3D_RESOURCES);
			GetCallback(cbSwapDestroy, DXManager::DESTROY_SWAP_RESOURCES);

			// Initialize our D3D resources
			ID3D11Texture2D* buff;
			m_OverlaySwap->GetBuffer(0, IID_PPV_ARGS(&buff));
			m_OverlayDevice->CreateRenderTargetView(buff, 0, &m_OverlayRenderTarget);
			buff->Release();

			// Create resources
			ExecCallbacks(cbD3DCreate, fCreateD3DResources, (m_OverlayWindow, m_OverlayDevice, m_OverlayContext));
			ExecCallbacks(cbSwapCreate, fCreateSwapResources, (m_OverlaySwap, m_OverlayRenderTarget, 0, 0));

			MSG msg{ 0 };
			RECT oldr{ 0 };
			static const float clear[4] = { 0, 0, 0, 0 };
			while (msg.message != WM_QUIT) {
				if (!m_bUseOverlay || m_bCloseOverlay)
					break;

				if (PeekMessage(&msg, m_OverlayWindow, 0, 0, PM_REMOVE)) {
					TranslateMessage(&msg);
					DispatchMessageW(&msg);
				}

				HWND foreWnd = GetForegroundWindow();
				if (m_TargetWindow == foreWnd) {
					HWND wnd = GetWindow(foreWnd, GW_HWNDPREV);
					SetWindowPos(m_OverlayWindow, wnd, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
				}

				RECT r{ 0 };
				POINT p{ 0 };
				GetClientRect(m_TargetWindow, &r);
				ClientToScreen(m_TargetWindow, &p);
				r.left = p.x;
				r.top = p.y;

				if (r.left != oldr.left || r.right != oldr.right || r.top != oldr.top || r.bottom != oldr.bottom) {
					oldr = r;
					SetWindowPos(m_OverlayWindow, 0, p.x, p.y, r.right + 2, r.bottom + 2, SWP_NOREDRAW);
					OverlayResize(r.right, r.bottom);
				}

				m_OverlayContext->OMSetRenderTargets(1, &m_OverlayRenderTarget, 0);
				m_OverlayContext->ClearRenderTargetView(m_OverlayRenderTarget, clear);

#define PRESENT_SYNC 1
#define PRESENT_FLAGS 0

				if (cbPresent_ptr && cbPresent_ptr->callbacks) {
					CallbacksHolder cbPresent_s = *cbPresent_ptr;
					for (int i = 0; i < cbPresent_s.count; i++) {
						Callback cb = cbPresent_s.callbacks[i];
						if (cb.GetAs<fOnPresent>()(m_OverlaySwap, PRESENT_SYNC, PRESENT_FLAGS))
							goto PRESENT;
					}
				}

			PRESENT:
				m_OverlaySwap->Present(PRESENT_SYNC, PRESENT_FLAGS);
			}

			// Clear the window
			m_OverlayContext->OMSetRenderTargets(1, &m_OverlayRenderTarget, 0);
			m_OverlayContext->ClearRenderTargetView(m_OverlayRenderTarget, clear);
			m_OverlaySwap->Present(PRESENT_SYNC, PRESENT_FLAGS);

			// Hide the window
			ShowWindow(m_OverlayWindow, SW_HIDE);

			// Clear resources
			ExecCallbacks(cbSwapDestroy, fDestroySwapRersources, ());
			ExecCallbacks(cbD3DDestroy, fDestroyD3DResources, ());

			// Clear our D3D resources (renderTarget) except our swap, device and devicectx
			if (m_OverlayRenderTarget) {
				m_OverlayContext->OMSetRenderTargets(0, 0, 0);
				m_OverlayRenderTarget->Release();
				m_OverlayRenderTarget = nullptr;
			}

			m_bOverlayFinished = true;
		}
	}

EXIT_THREAD:
	if (createWnd) {
		UnregisterClass(wc.lpszClassName, wc.hInstance);
		DestroyWindow(m_OverlayWindow);

		if (m_OverlaySwap) {
			m_OverlaySwap->Release();
			m_OverlaySwap = nullptr;
		}
		if (m_OverlayDevice) {
			m_OverlayDevice->Release();
			m_OverlayDevice = nullptr;
		}
		if (m_OverlayContext) {
			m_OverlayContext->Release();
			m_OverlayContext = nullptr;
		}
	}

	m_bOverlayFinished = true;
	m_OverlayMsgThread = 0;
	m_bOverlayRunning = false;
}

#pragma endregion
#pragma region Properties

cprop(bool, DXManager::, UseHook, m_bUseHook) {
	if (m_bIsExternal || !m_arrVTable)
		return;

	m_bUseHook = v;

	if (v) {
		if (m_bUseOverlay) {
			m_bUseOverlay = false;
			while (!m_bOverlayFinished)
				Sleep(1);
		}

		void* present = (void*)m_arrVTable[8];
		void* resize = (void*)m_arrVTable[13];
		if (MH_EnableHook(present) != MH_OK) {
			m_iHookError = 1;
			return;
		}

		if (MH_EnableHook(resize) != MH_OK) {
			m_iHookError = 2;
			return;
		}
	}
}
cprop(bool, DXManager::, UseOverlay, m_bUseOverlay) {
	// Can't use overlay if we dont have any window set
	if (!m_TargetWindow)
		return;

	if (v) {
		m_bUseHook = false;

		if (d3dInited) {
			d3dInited = false;

			GetCallback(cbD3DDestroy, DXManager::DESTROY_D3D_RESOURCES);
			GetCallback(cbSwapDestroy, DXManager::DESTROY_SWAP_RESOURCES);

			//SetWindowLongPtr(m_TargetWindow, GWLP_WNDPROC, (LONG_PTR)oWndProc);
			//oWndProc = nullptr;

			if (!m_bIsExternal && m_arrVTable) {
				void* present = (void*)m_arrVTable[8];
				void* resize = (void*)m_arrVTable[13];

				MH_DisableHook(present);
				MH_DisableHook(resize);
			}

			while (!m_bFinishedRendering)
				Sleep(1);

			ExecCallbacks(cbSwapDestroy, fDestroySwapRersources, ());

			if (m_HookRenderTarget) {
				m_HookRenderTarget->Release();
				m_HookRenderTarget = nullptr;
			}

			ExecCallbacks(cbD3DDestroy, fDestroyD3DResources, ());
		}

		m_bUseOverlay = true;

		if (!m_OverlayMsgThread)
			m_OverlayMsgThread = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)OverlayThread, (void*)true, 0, 0);
	}
	else {
		m_bUseOverlay = v;
	}
}
cprop(bool, DXManager::, HideOverlay, m_bHideOverlay) {
	m_bHideOverlay = v;

	if (v) {
		// Sets the overlay to be excluded from recorders and other stuff like screenshots
		SetWindowDisplayAffinity(m_OverlayWindow, WDA_EXCLUDEFROMCAPTURE);
	}
	else {
		// Sets the overlay visibility to normal
		SetWindowDisplayAffinity(m_OverlayWindow, WDA_NONE);
	}
}

cprop(bool, DXManager::, IsExternal, m_bIsExternal) {
	m_bIsExternal = v;
}

#pragma endregion


bool DXManager::InitDX(HWND target, int* code, bool vtableFaultAsFailure, bool runOnNewThread) {
	if (!code)
		return false;

	if (!target)
		if (m_bIsExternal)
			return false;
		else *code = -1; // Indicates that target window is missing
	else m_TargetWindow = target;

	WNDCLASSEX wc = OvCreateWndClass();
	if (!RegisterClassEx(&wc)) {
		*code = 1;
		return false;
	}

	m_OverlayWindow = OvCreateWindow(m_TargetWindow);
	if (!m_OverlayWindow) {
		*code = 2;
		return false;
	}

	// Create the D3D device, context and swap chain
	if (!OvCreateD3D(&m_OverlayDevice, &m_OverlayContext, &m_OverlaySwap)) {
		*code = 3;
		return false;
	}

	// Check if we are running in an external env
	if (!m_bIsExternal) {

		// Sets up the SwapChain VTable
		m_arrVTable = (uintptr_t*)calloc(18, sizeof(uintptr_t));
		if (!m_arrVTable) {
			*code = 4;
			return !vtableFaultAsFailure;
		}

		memcpy(m_arrVTable, *(uintptr_t**)m_OverlaySwap, 18 * sizeof(uintptr_t));
	}
	
	if (m_OverlaySwap) {
		m_OverlaySwap->Release();
		m_OverlaySwap = nullptr;
	}
	if (m_OverlayDevice) {
		m_OverlayDevice->Release();
		m_OverlayDevice = nullptr;
	}
	if (m_OverlayContext) {
		m_OverlayContext->Release();
		m_OverlayContext = nullptr;
	}

	DestroyWindow(m_OverlayWindow);
	m_OverlayWindow = 0;
	UnregisterClass(wc.lpszClassName, wc.hInstance);

	if (m_bIsExternal || m_bUseOverlay) {
		m_bUseOverlay = true;
		m_bUseHook = false;
		
		if (m_bIsExternal && !runOnNewThread)
			OverlayThread(true);
		else {
			m_OverlayMsgThread = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)OverlayThread, (void*)true, 0, 0);
		}
	}

	return true;
}
bool DXManager::HookDX(int* code) {
#define SetStatus(c) if (code) *code = c
#define SetStatus2(idx, c) if (code) *code = ((idx) << 4) | ((int)c + 1) 

	if (m_bIsExternal) {
		SetStatus(-1);
		return false;
	}

	if (!m_arrVTable) {
		// Either InitDX was not called or VTable copy failed
		SetStatus(1); 
		return false;
	}

	bool enableHooks = !m_bUseOverlay;

	// Hook Swap->Present(...)
	void* present = (void*)m_arrVTable[8];
	MH_STATUS presentStatus = MH_OK;
	if ((presentStatus = MH_CreateHook(present, hkPresent, (void**)&oPresent)) == MH_OK && enableHooks)
		if ((presentStatus = MH_EnableHook(present)) != MH_OK) {
		PRESENT_FAILED:
			SetStatus2(8, presentStatus);
			return false;
		}
		
	if (presentStatus != MH_OK)
		goto PRESENT_FAILED;

	// Hook Swap->ResizeBuffers(...)
	void* resize = (void*)m_arrVTable[13];
	MH_STATUS resizeStatus = MH_OK;
	if ((resizeStatus = MH_CreateHook(resize, hkResizeBuffers, (void**)&oResize)) == MH_OK && enableHooks)
		if ((resizeStatus = MH_EnableHook(resize)) != MH_OK) {
		RESIZE_FAILED:
			SetStatus2(13, resizeStatus);
			return false;
		}

	if (resizeStatus != MH_OK)
		goto RESIZE_FAILED;

	return true;
}

void DXManager::MakeOverlayClickable(bool v) {
	m_bOverlayClickable = v;

	if (!m_OverlayWindow || !m_bUseOverlay)
		return;

	long style = GetWindowLong(m_OverlayWindow, GWL_EXSTYLE);

	if (v) {
		style &= ~WS_EX_LAYERED;
		SetWindowLong(m_OverlayWindow, GWL_EXSTYLE, style);
		SetFocus(m_OverlayWindow);
	}
	else {
		style |= WS_EX_LAYERED;
		SetWindowLong(m_OverlayWindow, GWL_EXSTYLE, style);
		SetFocus(m_OverlayWindow);
	}
}

HWND DXManager::GetTargetWindow() {
	return m_TargetWindow;
}
HWND DXManager::GetOverlayWindow() {
	return m_OverlayWindow;
}

int DXManager::AddCallback(CALLBACK_TYPE type, void* func) {
	CallbacksHolder* holder = callbacks[type];
	if (!holder) {
		holder = new CallbacksHolder();
		memset(holder, 0, sizeof(CallbacksHolder));

		callbacks[type] = holder;
	}

	Callback* cbs = (Callback*)calloc(holder->count + 1, sizeof(Callback));
	if (holder->count != 0) {
		// Copy the old callbacks over to new buffer
		memcpy(cbs, holder->callbacks, sizeof(Callback) * holder->count);
	}
	
	Callback* ncb = &cbs[holder->count]; // The new callback
	// Set the callback info
	ncb->func = func;
	ncb->id = holder->id_cntr++;

	// Update the holder
	Callback* oldBuffer = holder->callbacks; // Safer to first set new data then clear old

	holder->callbacks = cbs;
	holder->count++;
	free(oldBuffer);

	return ncb->id;
}
bool DXManager::RemoveCallback(CALLBACK_TYPE type, int id, void* func) {
	CallbacksHolder* holder = callbacks[type];
	if (!holder)
		return false;

	if (holder->count <= 0) {
		if (holder->callbacks) {
			free(holder->callbacks);
			holder->callbacks = nullptr;
			holder->count = 0;
		}

		return false;
	}
	if (holder->count == 1) {
		Callback cb = holder->callbacks[0];
		if (cb.func != func || cb.id != id)
			return false;

		Callback* oldBuffer = holder->callbacks;
		holder->callbacks = nullptr;
		holder->count = 0;
		free(oldBuffer);

		return true;
	}

	Callback* cbs = (Callback*)calloc(holder->count - 1, sizeof(Callback));
	
	int offset = 0;
	bool found = false;
	for (int i = 0; i < holder->count; i++) {
		Callback* cb = &holder->callbacks[i];
		if (cb->func == func && cb->id == id) {
			found = true;
			continue;
		}

		memcpy(cbs + offset, cb, sizeof(Callback));
		offset++;
	}

	if (!found) {
		free(cbs);

		return false;
	}

	Callback* oldBuffer = holder->callbacks;
	holder->callbacks = cbs;
	holder->count--;
	free(oldBuffer);

	return true;
	
}