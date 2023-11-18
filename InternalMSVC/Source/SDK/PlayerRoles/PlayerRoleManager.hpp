#pragma once

class PlayerRoleManager : public Component {
public:
	PlayerRoleBase* GetRole() {
		return GetPropValue<PlayerRoleBase*>(I2CHS("CurrentRole"));
	}
};