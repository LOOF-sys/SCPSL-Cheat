#pragma once

enum PlayerMovementState : uint8_t {
	PlayerMovementState_Crouching,
	PlayerMovementState_Sneaking,
	PlayerMovementState_Walking,
	PlayerMovementState_Sprinting
};

struct FpcSyncData {
public:
	PlayerMovementState _state;
	RelativePosition _pos;
	uint16_t _rotH;
	uint16_t _rotV;
	bool _bitMouseLook;
	bool _bitPosition;
	bool _bitCustom;
};