#pragma once

struct FirearmStatus {
	uint8_t ammo;
	uint8_t Flag_None : 2;
	uint8_t Flag_Cocked : 1;
	uint8_t Flag_MagazineInserted : 1;
	uint8_t Flag_FlashlightEnabled : 1;
	uint8_t Flag_Chambered : 1;

	uint32_t attachments;
};