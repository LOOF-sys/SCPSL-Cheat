#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <thread>

enum AIMING_AT
{
	AIMING_AT_TORSO,
	AIMING_AT_HEAD,
	AIMING_AT_RANDOM
};

struct ESP_SETTINGS // by default esp has boxes with team color, team name and usernames displayed
{
	bool TeamEsp;
	bool WeaponsEsp;
	bool AmmoEsp;
	bool MedkitEsp;
	bool Tracers;
	bool Skeletons;
};

namespace GameAssembly
{
	extern Il2CppContext* context;
	extern Il2CppWrapImage* AssemblyCS;
	extern Il2CppWrapImage* UECoreModule;

	void TestFeature();
	void RenderEsp(ESP_SETTINGS EspSettings);
	void SetInfiniteStamina(bool Enabled);
	void SetNoclipState(bool State);
	void SetClientGodmode(bool State);
	void SetMovementSpeed(bool Enabled, float MovementSpeed);
	void SetFreeCamState(bool Indicator);
	void SetFullBright(bool Indicator);
	void SetWalkSpeed(float WalkSpeed);
	void SetSprintSpeed(float SprintSpeed);
	void SetSneakSpeed(float SneakSpeed);
	void SetCrouchSpeed(float CrouchSpeed);
	void SetJumpSpeed(float JumpSpeed);
	void AimbotScan(AIMING_AT Aiming, bool TeamKill);
	void TriggerBot(bool TeamKill);
	void SilentAimScan(AIMING_AT Aiming, bool TeamKill);
	void InitalizeGameAssembly(HMODULE GameAssembly);
}