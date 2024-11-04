#pragma once

class AuthManager : public NetworkBehaviour {
public:
	static Il2CppWrapClass* GetClass();

	bool HasDNT();
	Il2CppWrapString* GetSteamID();
};