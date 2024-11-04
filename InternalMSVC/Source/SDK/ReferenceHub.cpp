#include "../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* ReferenceHub::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(NS_EMPTY, I2CHS("ReferenceHub"));
	return m_cKlass;
}

HashSet* ReferenceHub::GetAllHubs() {
	// We dont even need to check if it exists
	static Il2CppWrapProperty* allHubs = GetClass()->GetProperty(I2CHS("AllHubs"));

	// nullptr as this prop is static
	return allHubs->GetValueAs<HashSet*>(nullptr);
}
ReferenceHub* ReferenceHub::GetLocalHub() {
	static Il2CppWrapProperty* localHub = GetClass()->GetProperty(I2CHS("LocalHub"));

	return localHub->GetValueAs<ReferenceHub*>(nullptr);
}

int ReferenceHub::GetPlayerID() {
	return GetPropValue<int>(I2CHS("PlayerId"));
}

AuthManager* ReferenceHub::GetAuthManager() {
	return GetFieldValue<AuthManager*>(I2CHS("authManager"));
}
void* ReferenceHub::GetCCM() {
	return GetFieldValue<void*>(I2CHS("characterClassManager"));
}
void* ReferenceHub::GetFFHandle() {
	return GetFieldValue<void*>(I2CHS("FriendlyFireHandler"));
}
void* ReferenceHub::GetHintDisplay() {
	return GetFieldValue<void*>(I2CHS("hints"));
}
Inventory* ReferenceHub::GetInventory() {
	return GetFieldValue<Inventory*>(I2CHS("inventory"));
}
NicknameSync* ReferenceHub::GetNicknameSync() {
	return GetFieldValue<NicknameSync*>(I2CHS("nicknameSync"));
}
void* ReferenceHub::GetPlayerInteract() {
	return GetFieldValue<void*>(I2CHS("playerInteract"));
}
void* ReferenceHub::GetPlayerStats() {
	return GetFieldValue<void*>(I2CHS("playerStats"));
}
PlayerRoleManager* ReferenceHub::GetRoleManager() {
	return GetFieldValue<PlayerRoleManager*>(I2CHS("roleManager"));
}
void* ReferenceHub::GetPickupCoord() {
	return GetFieldValue<void*>(I2CHS("searchCoordinator"));
}
void* ReferenceHub::GetServerRoles() {
	return GetFieldValue<void*>(I2CHS("serverRoles"));
}

FPMModule* ReferenceHub::GetFPM() {
	// Doing it like this so we dont call GetClass multiple times (make it faster)
	static Il2CppWrapClass* fpmm = nullptr;
	if (!fpmm)
		fpmm = FPMModule::GetClass();

	return GetGameObject()->GetComponent<FPMModule>(fpmm);
}
CharacterModel* ReferenceHub::GetModel() {
	static Il2CppWrapClass* cmc = nullptr;
	if (!cmc)
		cmc = CharacterModel::GetClass();

	return GetGameObject()->GetComponent<CharacterModel>(cmc);
}

ETeam ReferenceHub::GetTeam() {
	return GetRoleManager()->GetRole()->GetTeam();
}
bool ReferenceHub::IsAlive() {
	return GetTeam() != ETeam_Dead;
}

Transform* ReferenceHub::GetCamRef() {
	return GetFieldValue<Transform*>(I2CHS("PlayerCameraReference"));
}

Il2CppWrapString* ReferenceHub::ToString() {
	static Il2CppWrapMethod* ts = GetClass()->GetMethod(I2CHS("ToString"), Il2CppWrapMethodSig::CreateAsI64(0));
	return ts->GetAs<Il2CppWrapString* (__fastcall*)(ReferenceHub*)>()(this);
}