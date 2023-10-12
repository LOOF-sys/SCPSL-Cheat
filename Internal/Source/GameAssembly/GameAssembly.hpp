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

namespace GameAssembly
{
	void TestFeature();
	void SetWalkSpeed(float WalkSpeed);
	void SetSprinting(bool State);
	void SetSprintSpeed(float SprintSpeed);
	void SetSneakSpeed(float SneakSpeed);
	void SetCrouchSpeed(float CrouchSpeed);
	void SetJumpSpeed(float JumpSpeed);
	void AimbotScan(AIMING_AT Aiming, bool TeamKill);
	void TriggerBot(bool TeamKill);
	void SilentAimScan(AIMING_AT Aiming, bool TeamKill);
	void InitalizeGameAssembly(HMODULE GameAssembly);
}