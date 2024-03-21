#include "../Source.hpp"

#ifdef _UNICODE
#define $(txt) L##txt
#else
#define $(txt) txt
#endif

#define ARRAY_SIZE(arr) ((size_t)(sizeof(arr)/sizeof(arr[0])))

bool inited = false;
uintptr_t* g_methodsTable = nullptr;
std::vector<uint16_t> enabledHooks;

typedef long(WINAPI* fCreateDevice)(IDXGIAdapter*, D3D_DRIVER_TYPE, HMODULE, UINT, const D3D_FEATURE_LEVEL*, UINT, UINT, const DXGI_SWAP_CHAIN_DESC*, IDXGISwapChain**, ID3D11Device**, D3D_FEATURE_LEVEL*, ID3D11DeviceContext**);

D3DUtils::Status D3DUtils::Init() {
	if (inited)
		return AlreadyInitializedError;

	WNDCLASSEX wc;
	wc.cbSize = sizeof(WNDCLASSEX);
	wc.style = CS_HREDRAW | CS_VREDRAW;
	wc.lpfnWndProc = DefWindowProc;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = GetModuleHandleA(0);
	wc.hIcon = 0;
	wc.hCursor = 0;
	wc.hbrBackground = 0;
	wc.lpszMenuName = 0;
	wc.lpszClassName = $("FarmarKarel");
	wc.hIconSm = 0;

	RegisterClassEx(&wc);
	HWND Window = CreateWindowEx(NULL, wc.lpszClassName, $("Valve1"), WS_OVERLAPPEDWINDOW, 0, 0, 100, 100, 0, 0, wc.hInstance, 0);

	bool turnedBackTime = false;
	TURN_BACK_TIME_TO_THE_GOOD_OLD_DAYS:
	HMODULE D3DModule = Functions::GetModuleHandleW(L"d3d11.dll");
	if (!D3DModule)
	{
		if (!turnedBackTime) {
			while (!Functions::GetModuleHandleW(L"d3d11.dll"))
				Sleep(1);

			turnedBackTime = true;
			goto TURN_BACK_TIME_TO_THE_GOOD_OLD_DAYS;
		}

		MessageBoxA(GetConsoleWindow(), "Please set render API to DirectX 11", "ZaJedna", MB_OK | MB_ICONERROR);

		DestroyWindow(Window);
		UnregisterClass(wc.lpszClassName, wc.hInstance);
		return UnknownError;
	}

	auto D3D11CreateDeviceSwap = (fCreateDevice)GetProcAddress(D3DModule, "D3D11CreateDeviceAndSwapChain");
	if (!D3D11CreateDeviceSwap)
	{
		DestroyWindow(Window);
		UnregisterClass(wc.lpszClassName, wc.hInstance);
		return UnknownError;
	}

	D3D_FEATURE_LEVEL featureLevel;
	const D3D_FEATURE_LEVEL levels[] = { D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_11_0 };

	DXGI_RATIONAL refreshRate;
	refreshRate.Numerator = 60;
	refreshRate.Denominator = 1;

	DXGI_MODE_DESC buffer;
	buffer.Width = 100;
	buffer.Height = 100;
	buffer.RefreshRate = refreshRate;
	buffer.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	buffer.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
	buffer.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;

	DXGI_SAMPLE_DESC sample;
	sample.Count = 1;
	sample.Quality = 0;

	DXGI_SWAP_CHAIN_DESC swapChain;
	swapChain.BufferDesc = buffer;
	swapChain.SampleDesc = sample;
	swapChain.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapChain.BufferCount = 1;
	swapChain.OutputWindow = Window;
	swapChain.Windowed = 1;
	swapChain.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
	swapChain.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

	IDXGISwapChain* rswapChain;
	ID3D11Device* device;
	ID3D11DeviceContext* context;

	if (D3D11CreateDeviceSwap(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, 0, levels, 1, D3D11_SDK_VERSION, &swapChain, &rswapChain, &device, &featureLevel, &context) < 0) {

		DestroyWindow(Window);
		UnregisterClass(wc.lpszClassName, wc.hInstance);
		return UnknownError;
	}

	g_methodsTable = (uintptr_t*)calloc(18 /*205*/, sizeof(uintptr_t));
	memcpy(g_methodsTable, *(uintptr_t**)rswapChain, 18 * sizeof(uintptr_t));
	//memcpy(g_methodsTable + 18, *(uintptr_t**)device, 43 * sizeof(uintptr_t));
	//memcpy(g_methodsTable + 18 + 43, *(uintptr_t**)context, 144 * sizeof(uintptr_t));

	MH_Initialize();

	rswapChain->Release();
	rswapChain = 0;

	device->Release();
	device = 0;

	context->Release();
	context = 0;

	DestroyWindow(Window);
	UnregisterClass(wc.lpszClassName, wc.hInstance);

	inited = true;

	return Success;
}
void D3DUtils::Shutdown() {
	if (inited) {
		for (uint16_t id : enabledHooks)
			MH_QueueDisableHook((void*)g_methodsTable[id]);

		enabledHooks.clear();

		MH_ApplyQueued();

		free(g_methodsTable);
		g_methodsTable = 0;
		inited = false;
	}
}

// lol nice kiero copy
D3DUtils::Status D3DUtils::Bind(uint16_t idx, void* func, void** orig) {
	assert(idx >= 0 && orig != 0 && func != 0);

	if (inited) {
		void* target = (void*)g_methodsTable[idx];
		if (MH_CreateHook(target, func, orig) != MH_OK || MH_EnableHook(target) != MH_OK)
			return UnknownError;

		enabledHooks.push_back(idx);

		return Success;
	}

	return NotInitializedError;
}

void D3DUtils::Unbind(uint16_t idx) {
	assert(idx >= 0);

	if (inited) {
		std::vector<uint16_t> nids;

		for (uint16_t id : enabledHooks) {
			if (id == idx) {
				MH_QueueDisableHook((void*)g_methodsTable[id]);
				continue;
			}

			nids.push_back(id);
		}

		MH_ApplyQueued();

		enabledHooks.clear();
		enabledHooks.swap(nids);
	}
}

uint64_t* D3DUtils::GetMethodsTable() {
	return g_methodsTable;
}