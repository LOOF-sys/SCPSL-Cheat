#pragma once
// This uses minhook
// Read HookDX for more info
// If you want to use the swap, device[ctx] you need to register a callback

#include <d3d11.h>
#include <dxgi.h>
#pragma comment(lib, "d3d11.lib")

// returning true will cause all of the following callbacks to be skipped
// and then return to orignal except for WndProc
typedef bool(__stdcall* fOnPresent)(IDXGISwapChain*, UINT sync, UINT flags);
typedef bool(__stdcall* fOnWndProc)(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);

// Libraries like ImGui should be initialized/destroyed here
// also should be used for images
typedef void(__stdcall* fCreateD3DResources)(HWND hwnd, ID3D11Device* device, ID3D11DeviceContext* ctx);
typedef void(__stdcall* fDestroyD3DResources)();

typedef void(__stdcall* fCreateSwapResources)(IDXGISwapChain* swap, ID3D11RenderTargetView* rt, UINT w, UINT h);
typedef void(__stdcall* fDestroySwapRersources)();

#define cprop(type, name) void Set##name(type v); \
						  type Get##name();

namespace DXManager {
	enum CALLBACK_TYPE {
		PRESENT,
		WNDPROC,

		CREATE_D3D_RESOURCES,
		DESTROY_D3D_RESOURCES,

		CREATE_SWAP_RESOURCES,
		DESTROY_SWAP_RESOURCES,
	};

	// If HookDX was not called UseOverlay will be the default setting
	cprop(bool, UseHook); // UseHook can't be used if set to external
	cprop(bool, UseOverlay); // UseOverlay will be the default for external
	cprop(bool, HideOverlay); // Hides the overlay from screen capture

	// If running in an external env this should be called
	// due to it having a potencial performance benefit
	cprop(bool, IsExternal); // Default is false


	/*****************************************************************************
	* InitDX
	*
	*  Initializes important stuff like the overlay and vtables for later use by the hook
	*
	* Inputs:
	*  [targetWindow OPTIONAL] The target window the overlay should copy (needs to be set only if UseOverlay is default)
	*  [vtableFaultAsFailure] If the vtable copy fails should it result in a failed initialization
	*  [createNewThread (ONLY APPLIES TO EXTERNAL)] Should the message pump run on a new thread
	*
	* Outputs:
	*  [scode] Status code
	*
	* Returns:
	*  Success
	******************************************************************************/
	bool InitDX(HWND targetWindow, int* scode, bool vtableFaultAsFailure = true, bool createNewThread = false);

	/*****************************************************************************
	* HookDX
	*
	*  Hooks the directx calls so we can render directly with the processes resources
	*  Note: You must initialize minhook your self
	* 
	* Inputs:
	*  None
	*
	* Outputs:
	*  [code] Status code (12bit 4-11: VT index, 0-3: mh_status + 1)
	*
	* Returns:
	*  Success
	******************************************************************************/
	bool HookDX(int* code);

	/*****************************************************************************
	* MakeOverlayClickable
	*
	*  Enables/Disables the ability to click the overlay
	*
	* Inputs:
	*  [clickable] Whether or not the overlay should be clickable
	*
	* Outputs:
	*  None
	*
	* Returns:
	*  None
	******************************************************************************/
	void MakeOverlayClickable(bool clickable);

	/*****************************************************************************
	* CloseOverlay
	*
	*  If running as external the thread will be terminated
	*  If running mixed the overlay window will be hidden
	*
	* Inputs:
	*  None
	*
	* Outputs:
	*  None
	*
	* Returns:
	*  None
	******************************************************************************/
	void CloseOverlay();

	/*****************************************************************************
	* GetTargetWindow
	*
	*  Gets the window the manager is currently attached to
	*
	* Inputs:
	*  None
	*
	* Outputs:
	*  None
	*
	* Returns:
	*  Target window
	******************************************************************************/
	HWND GetTargetWindow();

	/*****************************************************************************
	* GetOverlayWindow
	*
	*  Gets the overlay window
	*
	* Inputs:
	*  None
	*
	* Outputs:
	*  None
	*
	* Returns:
	*  Overlay window
	******************************************************************************/
	HWND GetOverlayWindow();

	// Callbacks should be called from a single thread as they are not thread safe
	/*****************************************************************************
	* AddCallback
	*
	*  Adds a callback to the specified type
	*
	* Inputs:
	*  [type] Type of your callback 
	*  [func] Your callback function
	*
	* Outputs:
	*  None
	*
	* Returns:
	*  Your callback id
	******************************************************************************/
	int AddCallback(CALLBACK_TYPE type, void* func);

	/*****************************************************************************
	* RemoveCallback
	*
	*  Removes a callback from the callbacks
	*
	* Inputs:
	*  [type] Type of your callback
	*  [id] Id of your added callback
	*  [func] Your callback function
	*
	* Outputs:
	*  None
	*
	* Returns:
	*  Success
	******************************************************************************/
	bool RemoveCallback(CALLBACK_TYPE type, int id, void* func);

	/*****************************************************************************
	* ClearCallbacks
	*
	*  Removes all callbacks
	*
	* Inputs:
	*  None
	*
	* Outputs:
	*  None
	*
	* Returns:
	*  None
	******************************************************************************/
	void ClearCallbacks();
}

#undef cprop