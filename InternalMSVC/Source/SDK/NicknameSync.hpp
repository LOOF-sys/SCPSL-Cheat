#pragma once

class NicknameSync : public Component {
public:
	bool IsNickSet() {
		return GetPropValue<bool>(I2CHS("NickSet"));
	}

	Il2CppWrapString* GetDisplayName() {
		return GetPropValue<Il2CppWrapString*>(I2CHS("DisplayName"));
	}
};