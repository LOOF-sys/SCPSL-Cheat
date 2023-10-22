#include "..\Source.hpp"

constexpr uint64_t SetMouseLock = 0x3F5850;
constexpr uint64_t SetPosition = 0x4D9860;
constexpr uint64_t FPCConstructor = 0x36D920;
constexpr uint64_t GetPosition = 0x4D96F0; // FirstPersonMovementModule::get_Position
constexpr uint64_t GetMaxMovementSpeed = 0x4D9690;
constexpr uint64_t GetInaccuracy = 0x5D10E0; // useless function, never called
constexpr uint64_t VelocityForState = 0x4D92E0; // used to determine speed (speed hack use)
constexpr uint64_t GetLightIntensity = 0x21030C0; // its called but idk what for
constexpr uint64_t SetLightIntensity = 0x2103560; // not useful but changes Light classes
constexpr uint64_t DealDamage = 0x40C930; // used for all client damage (client godmode use)
constexpr uint64_t NoclipIsPermitted = 0x4DF4D0;
constexpr uint64_t SetNoclipActive = 0x4E07F0; // sets the state of noclip (remote active noclip)
constexpr uint64_t TeslaGatePlayerInDamageRadius = 0x774EB0;
constexpr uint64_t KillLocalPlayer = 0x40CCD0;
constexpr uint64_t ReadStaminaValue = 0x4393F0; // never called
constexpr uint64_t ModifyStaminaValue = 0x439380; // never called

namespace Offsets // using constexpr/inlining here will cause linker errors
{
	uint64_t SetMouseLockOffset()
	{
		return SetMouseLock;
	}

	uint64_t SetPositionOffset()
	{
		return SetPosition;
	}

	uint64_t FPCConstructorOffset()
	{
		return FPCConstructor;
	}

	uint64_t GetPositionOffset()
	{
		return GetPosition;
	}

	// unused function
	uint64_t GetMaxMovementSpeedOffset()
	{
		return GetMaxMovementSpeed;
	}

	uint64_t GetInaccuracyOffset()
	{
		return GetInaccuracy;
	}

	uint64_t VelocityForStateOffset()
	{
		return VelocityForState;
	}

	uint64_t GetLightIntensityOffset()
	{
		return GetLightIntensity;
	}

	uint64_t SetLightIntensityOffset()
	{
		return SetLightIntensity;
	}

	uint64_t DealDamageOffset()
	{
		return DealDamage;
	}

	uint64_t NoclipIsPermittedOffset()
	{
		return NoclipIsPermitted;
	}

	uint64_t SetNoclipActiveOffset()
	{
		return SetNoclipActive;
	}

	uint64_t TeslaGatePlayerInDamageRadiusOffset()
	{
		return TeslaGatePlayerInDamageRadius;
	}

	uint64_t KillLocalPlayerOffset()
	{
		return KillLocalPlayer;
	}

	uint64_t ReadStaminaValueOffset()
	{
		return ReadStaminaValue;
	}

	uint64_t ModifyStaminaValueOffset()
	{
		return ModifyStaminaValue;
	}
}