#pragma once

struct ShotMessage {
public:
	uint32_t TargetNetId;
	RelativePosition TargetPosition;
	Quaternion TargetRotation;
	uint16_t ShooterWeaponSerial;
	RelativePosition ShooterPosition;
	Quaternion ShooterCamRot;

	friend std::ostream& operator<<(std::ostream& os, const ShotMessage& msg) {
		os << "ShotMsg: {" << std::endl;
		os << "\tTargetNetId: " << msg.TargetNetId << std::endl;
		os << "\tTargetRot: " << msg.TargetRotation << std::endl;
		os << "\tWeaponSerial: " << msg.ShooterWeaponSerial << std::endl;
		os << "\tCameraRot: " << msg.ShooterCamRot << std::endl;
		os << "}";

		return os;
	}
};