#pragma once

struct ShotMessage {
public:
	uint32_t TargetNetId;
	RelativePosition TargetPosition;
	Quaternion TargetRotation;
	uint16_t ShooterWeaponSerial;
	RelativePosition ShooterPosition;
	Quaternion ShooterCamRot;
};