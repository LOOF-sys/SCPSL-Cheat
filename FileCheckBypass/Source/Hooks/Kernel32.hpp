#pragma once

typedef BOOL(WINAPI* fReadFile)(HANDLE, void*, DWORD, DWORD*, LPOVERLAPPED);

namespace Hooks {
	extern fReadFile oReadFile;

	BOOL hkReadFile(HANDLE, void*, DWORD, DWORD*, LPOVERLAPPED);
}