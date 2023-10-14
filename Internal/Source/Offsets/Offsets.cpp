#include "..\Source.hpp"

constexpr uint64_t SetMouseLock = 0x3F5850;
constexpr uint64_t SetPosition = 0x4D9860;
constexpr uint64_t FPCConstructor = 0x36D920;
constexpr uint64_t GetPosition = 0x4D96F0; // FirstPersonMovementModule::get_Position
constexpr uint64_t GetMaxMovementSpeed = 0x4D9690;
constexpr uint64_t GetInaccuracy = 0x5D10E0; // untested offset
constexpr uint64_t VelocityForState = 0x4D92E0;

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
}