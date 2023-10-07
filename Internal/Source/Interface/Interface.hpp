#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <thread>
#include <d3d11.h>

namespace Interface
{
	void RenderInterface(IDXGISwapChain* This);
	void InitalizeInterface(HMODULE GameAssembly);
}