#include "../Source.hpp"

#pragma region Connected functions

const char* GetDwProv(DWORD dw) {
	switch (dw)
	{
	case PROV_RSA_FULL:
		return "RSA FULL";
	case PROV_RSA_SIG:
		return "RSA SIG";
	case PROV_DSS:
		return "DSS";
	case PROV_FORTEZZA:
		return "FORTEZZA";
	case PROV_MS_EXCHANGE:
		return "MS EXCHANGE";
	case PROV_SSL:
		return "SSL";
	case PROV_RSA_SCHANNEL:
		return "RSA SCHANNEL";
	case PROV_DSS_DH:
		return "DSS DH";
	case PROV_EC_ECDSA_SIG:
		return "EC ECDSA SIG";
	case PROV_EC_ECNRA_SIG:
		return "EC ECNDRA SIG";
	case PROV_EC_ECDSA_FULL:
		return "EC ECDSA FULL";
	case PROV_EC_ECNRA_FULL:
		return "EC ECNRA FULL";
	case PROV_DH_SCHANNEL:
		return "DH SCHANNEL";
	case PROV_SPYRUS_LYNKS:
		return "SPYRUS LYNKS";
	case PROV_RNG:
		return "RNG";
	case PROV_INTEL_SEC:
		return "INTEL SEC";

#if (NTDDI_VERSION >= NTDDI_WINXP)
	case PROV_REPLACE_OWF:
		return "REPLACE OWF";
	case PROV_RSA_AES:
		return "RSA AES";
#endif // (NTDDI_VERSION >= NTDDI_WINXP)

	default:
		return "UNKNOWN";
	}
}
const char* GetAlgById(ALG_ID id) {
	switch (id)
	{
	case CALG_MD2:
		return "MD2";
	case CALG_MD4:
		return "MD4";
	case CALG_MD5:
		return "MD5";
	case CALG_SHA:
		return "SHA/SHA1";
	case CALG_MAC:
		return "MAC";
	case CALG_RSA_SIGN:
		return "RSA SIGN";
	case CALG_DSS_SIGN:
		return "DSS SIGN";

	case CALG_RSA_KEYX:
		return "RSA KEYX";
	case CALG_DES:
		return "DES";
	case CALG_3DES_112:
		return "3DES 112";
	case CALG_3DES:
		return "3DES";
	case CALG_DESX:
		return "DESX";
	case CALG_RC2:
		return "RC2";
	case CALG_RC4:
		return "RC4";
	case CALG_SEAL:
		return "SEAL";
	case CALG_DH_SF:
		return "DH SF";
	case CALG_DH_EPHEM:
		return "DH EPHEM";
	case CALG_AGREEDKEY_ANY:
		return "AGREEDKEY ANY";
	case CALG_KEA_KEYX:
		return "KEA KEYX";
	case CALG_HUGHES_MD5:
		return "HUGHES MD5";
	case CALG_SKIPJACK:
		return "SKIPJACK";
	case CALG_TEK:
		return "TEK";
	case CALG_CYLINK_MEK:
		return "CYLINK MEK";
	case CALG_SSL3_SHAMD5:
		return "SSL3 SHAMD5";
	case CALG_SSL3_MASTER:
		return "SSL3";
	case CALG_SCHANNEL_MASTER_HASH:
		return "SCHANNEL MASTER HASH";
	case CALG_SCHANNEL_MAC_KEY:
		return "SCHANNEL MAC KEY";
	case CALG_SCHANNEL_ENC_KEY:
		return "SCHANNEL ENC KEY";
	case CALG_PCT1_MASTER:
		return "PCT1 MASTER";
	case CALG_SSL2_MASTER:
		return "SSL2";
	case CALG_TLS1_MASTER:
		return "TLS1";
	case CALG_RC5:
		return "RC5";
	case CALG_HMAC:
		return "HMAC";
	case CALG_TLS1PRF:
		return "TLS1PRF";

#if (NTDDI_VERSION >= NTDDI_WINXP)
	case CALG_NO_SIGN:
		return "NO SIGN";
	case CALG_HASH_REPLACE_OWF:
		return "HASH REPLACE OWF";
	case CALG_AES_128:
		return "AES 128";
	case CALG_AES_192:
		return "AES 192";
	case CALG_AES_256:
		return "AES 256";
	case CALG_AES:
		return "AES";
#endif

#if (NTDDI_VERSION > NTDDI_WINXPSP2)
	case CALG_SHA_256:
		return "SHA256";
	case CALG_SHA_384:
		return "SHA384";
	case CALG_SHA_512:
		return "SHA512";
#endif // (NTDDI_VERSION > NTDDI_WINXPSP2)

#if (NTDDI_VERSION >= NTDDI_VISTA)
	case CALG_ECDH:
		return "ECDH";
	case CALG_ECDH_EPHEM:
		return "ECDH EPHEM";
	case CALG_ECMQV:
		return "ECMQV";
	case CALG_ECDSA:
		return "ECDSA";
	case CALG_NULLCIPHER:
		return "NULLCIPHER";
#endif // (NTDDI_VERSION >= NTDDI_VISTA)

#if (NTDDI_VERSION >= NTDDI_WIN10_RS1)
	case CALG_THIRDPARTY_KEY_EXCHANGE:
		return "THIRDPARTY KEY EXCHANGE";
	case CALG_THIRDPARTY_SIGNATURE:
		return "THIRDPARTY SIGNATURE";
	case CALG_THIRDPARTY_CIPHER:
		return "THIRDPARTY CIPHER";
	case CALG_THIRDPARTY_HASH:
		return "THIRDPARTY_HASH";
#endif // (NTDDI_VERSION >= NTDDI_WIN10_RS1)

	default:
		return "UNKNOWN";
	}
}

// Every function is called after its real function

void _CryptAcquireContext(BOOL result, HCRYPTPROV* prov, LPCWSTR cont, LPCWSTR szProv, DWORD dwProv, DWORD flags, bool isWide) {
	logger->Warn("Context entered");
	
	std::ostringstream ss;
	ss << "[CAC_" << (isWide ? "W" : "A") << "] Ret(" << (result == TRUE ? "True" : "False") << "): " << std::endl;
	ss << "\tDW_Prov: " << GetDwProv(dwProv) << std::endl;
	ss << "\tFlags: 0x" << std::hex << flags << std::endl;
	ss << "\tProv: 0x" << std::hex << (prov == nullptr ? 0 : *prov) << std::endl;

	logger->Log(ss.str().c_str());
}

__forceinline void _CryptCreateHash(BOOL result, HCRYPTPROV prov, ALG_ID alg, HCRYPTKEY key, DWORD flags, HCRYPTHASH* hash) {
	logger->Warn("CreateHash entered");

	std::ostringstream ss;
	ss << "[CCH] Ret(" << (result == TRUE ? "True" : "False") << "): " << std::endl;
	ss << "\tProv: 0x" << std::hex << (int)prov << std::endl;
	ss << "\tAlg: " << GetAlgById(alg) << std::endl;
	ss << "\tKey: 0x" << std::hex << key << std::endl;
	ss << "\tHash: 0x" << std::hex << *hash << std::endl;

	logger->Log(ss.str().c_str());
}
__forceinline void _CryptHashData(BOOL result, HCRYPTHASH hash, const BYTE* bytes, DWORD len, DWORD flags) {
	logger->Warn("HashData entered");
}

#pragma endregion

#pragma region Helper functions

wchar_t* NarrowToWide(char* chars) {
	size_t len = strlen(chars);
	wchar_t* result = new wchar_t[len];

	for (size_t i = 0; i < len; i++)
		result[i] = chars[i];

	return result;
}

#pragma endregion

fCryptAcquireContextA Hooks::oCryptAcquireCtxA = nullptr;
fCryptAcquireContextW Hooks::oCryptAcquireCtxW = nullptr;
fCryptCreateHash Hooks::oCryptCreateHash = nullptr;
fCryptHashData Hooks::oCryptHashData = nullptr;

BOOL Hooks::hkCryptAcquireContextA(HCRYPTPROV* prov, LPCSTR cont, LPCSTR szProv, DWORD dwProv, DWORD flags) {
	BOOL res = oCryptAcquireCtxA(prov, cont, szProv, dwProv, flags);
	_CryptAcquireContext(res, prov, nullptr, nullptr, dwProv, flags, false);

	return res;
}
BOOL Hooks::hkCryptAcquireContextW(HCRYPTPROV* prov, LPCWSTR cont, LPCWSTR szProv, DWORD dwProv, DWORD flags) {
	BOOL res = oCryptAcquireCtxW(prov, cont, szProv, dwProv, flags);
	_CryptAcquireContext(res, prov, cont, szProv, dwProv, flags, true);

	return res;
}

BOOL Hooks::hkCryptCreateHash(HCRYPTPROV prov, ALG_ID alg, HCRYPTKEY key, DWORD flags, HCRYPTHASH* hash) {
	BOOL res = oCryptCreateHash(prov, alg, key, flags, hash);
	_CryptCreateHash(res, prov, alg, key, flags, hash);

	return res;
}
BOOL Hooks::hkCryptHashData(HCRYPTHASH hash, const BYTE* bytes, DWORD len, DWORD flags) {
	BOOL res = oCryptHashData(hash, bytes, len, flags);
	_CryptHashData(res, hash, bytes, len, flags);

	return res;
}