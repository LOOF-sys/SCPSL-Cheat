#pragma once

class NicknameSync : public Component {
public:
	Il2CppWrapString* GetDisplayName() {
		return GetPropValue<Il2CppWrapString*>(I2CHS("DisplayName"));
	}
};