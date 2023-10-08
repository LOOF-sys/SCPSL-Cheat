#include "..\Source.hpp"

constexpr uint64_t GetWalkSpeed = 0x4D9690; // float return value
constexpr uint64_t SetMouseLock = 0x3F5850;
constexpr uint64_t SetPosition = 0x4D9860;
constexpr uint64_t FPCConstructor = 0x36D920;
constexpr uint64_t GetPosition = 0x4D96F0; // FirstPersonMovementModule::get_Position

namespace Offsets // using constexpr/inlining here will cause linker errors
{
	uint64_t GetWalkSpeedOffset()
	{
		return GetWalkSpeed;
	}

	uint64_t GetSetMouseLockOffset()
	{
		return SetMouseLock;
	}

	uint64_t GetSetPositionOffset()
	{
		return SetPosition;
	}

	uint64_t GetFPCConstructorOffset()
	{
		return FPCConstructor;
	}

	uint64_t GetGetPositionOffset()
	{
		return GetPosition;
	}
}