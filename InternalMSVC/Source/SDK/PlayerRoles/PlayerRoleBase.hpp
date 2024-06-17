#pragma once

enum ERoleType : int8_t {
	ERoleType_None = -1,
	ERoleType_SCP173,
	ERoleType_ClassD,
	ERoleType_Spectator,
	ERoleType_SCP106,
	ERoleType_NtfSpecialist,
	ERoleType_SCP049,
	ERoleType_Scientist,
	ERoleType_SCP079,
	ERoleType_ChaosConscript,
	ERoleType_SCP096,
	ERoleType_SCP0492,
	ERoleType_NtfSergant,
	ERoleType_NtfCaptain,
	ERoleType_NtfPrivate,
	ERoleType_Tutorial,
	ERoleType_FacilityGuard,
	ERoleType_SCP939,
	ERoleType_CustomRole,
	ERoleType_ChaosRifleman,
	ERoleType_ChaosMaruder,
	ERoleType_ChaosRepressor,
	ERoleType_Overwatch,
	ERoleType_Filmmaker
};
enum ETeam : uint8_t {
	ETeam_SCP,
	ETeam_FoundationForces, // MTF
	ETeam_ChaosInsurgency,
	ETeam_Scientists,
	ETeam_ClassD,
	ETeam_Dead, // Spec, Film maker, overwatch
	ETeam_OtherAlive // This includes Tutorials
};

class Color;
class PlayerRoleBase : public Il2CppWrapObject {
public:
	static Il2CppWrapClass* GetClass();

	ERoleType GetRoleType();
	ETeam GetTeam();
	Color GetRoleColor();

	// Add GetRoleAvatar (FpcStandardRoleBase::RoleAvatar)

	Il2CppWrapString* GetRoleName();
};