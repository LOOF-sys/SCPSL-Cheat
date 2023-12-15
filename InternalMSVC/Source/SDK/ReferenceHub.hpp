#pragma once

class ReferenceHub : public Component {
public:
	static Il2CppWrapClass* GetClass();

	//TODO: Call this only when joined/rejoined a game
	// as the hashset will be the same and only the values will change
	static HashSet* GetAllHubs();
	static ReferenceHub* GetLocalHub();
	//TODO: Add when methodSigs are added to i2cwrap
	static ReferenceHub* GetHub(GameObject* go) { return nullptr; }

	int GetPlayerID();

	void* GetAuthManager(); // Might be something interesting
	void* GetCCM();
	void* GetFFHandle();
	void* GetHintDisplay();
	void* GetInventory();
	NicknameSync* GetNicknameSync();
	void* GetPlayerInteract();
	void* GetPlayerStats();
	PlayerRoleManager* GetRoleManager();
	void* GetPickupCoord();
	void* GetServerRoles();

	ETeam GetTeam();
	bool IsAlive();

	Transform* GetCamRef();

	Il2CppWrapString* ToString();
};