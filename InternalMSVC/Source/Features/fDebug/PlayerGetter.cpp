#include "../../Source.hpp"

void PlayerGetter::Start() {}
void PlayerGetter::TestFunc() {
	if (!i2c_ctx->Attach()) {
		logger->Error("Attach failed");
		return;
	}

	HashSet* set = ReferenceHub::GetAllHubs();
	size_t len = 0;
	ReferenceHub** hubs = set->GetValues<ReferenceHub*>(&len);

	for (size_t i = 0; i < len; i++) {
		ReferenceHub* hub = hubs[i];
		NicknameSync* nns = hub->GetNicknameSync();

		char* str = nns->GetDisplayName()->GetStringAnsi(true);
		std::cout << "Hub#" << std::dec << i << ": " << str << std::endl;
		delete[] str;
	}

	delete[] hubs;
}