#pragma once

typedef BOOL(WINAPI* fCryptAcquireContextA)(HCRYPTPROV*, LPCSTR, LPCSTR, DWORD, DWORD);
typedef BOOL(WINAPI* fCryptAcquireContextW)(HCRYPTPROV*, LPCWSTR, LPCWSTR, DWORD, DWORD);

typedef BOOL(WINAPI* fCryptCreateHash)(HCRYPTPROV, ALG_ID, HCRYPTKEY, DWORD, HCRYPTHASH*);
typedef BOOL(WINAPI* fCryptHashData)(HCRYPTHASH, const BYTE*, DWORD, DWORD);

namespace Hooks {
	extern fCryptAcquireContextA oCryptAcquireCtxA;
	extern fCryptAcquireContextW oCryptAcquireCtxW;
	extern fCryptCreateHash oCryptCreateHash;
	extern fCryptHashData oCryptHashData;

	BOOL hkCryptAcquireContextA(HCRYPTPROV*, LPCSTR, LPCSTR, DWORD, DWORD);
	BOOL hkCryptAcquireContextW(HCRYPTPROV*, LPCWSTR, LPCWSTR, DWORD, DWORD);

	BOOL hkCryptCreateHash(HCRYPTPROV, ALG_ID, HCRYPTKEY, DWORD, HCRYPTHASH*);
	BOOL hkCryptHashData(HCRYPTHASH, const BYTE*, DWORD, DWORD);
}