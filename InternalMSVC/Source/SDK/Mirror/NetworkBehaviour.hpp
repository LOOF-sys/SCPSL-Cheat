#pragma once

class NetworkBehaviour : public Component {
public:
	uint32_t GetNetID() {
		return GetPropValue<uint32_t>(I2CHS("netId"));
	}
};