#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <thread>

namespace Offsets
{
	/* GameAssembly.dll + Offset */
	uint64_t SetMouseLockOffset();
	uint64_t SetPositionOffset();
	uint64_t FPCConstructorOffset();
	uint64_t GetPositionOffset();
	uint64_t GetMaxMovementSpeedOffset();
	uint64_t GetInaccuracyOffset();
	uint64_t VelocityForStateOffset();
	uint64_t GetLightIntensityOffset();
	uint64_t SetLightIntensityOffset();
	uint64_t DealDamageOffset();
	uint64_t NoclipIsPermittedOffset();
	uint64_t SetNoclipActiveOffset();
	uint64_t TeslaGatePlayerInDamageRadiusOffset();
	uint64_t KillLocalPlayerOffset();
	uint64_t ReadStaminaValueOffset();
	uint64_t ModifyStaminaValueOffset();
}