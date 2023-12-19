#include "../../Source.hpp"

struct Entry {
public:
	bool updated;

	Il2CppWrapString* nick;
	ETeam team;
	int role;
};

PlayerList* myInst = nullptr;
bool updateHubs = true;

std::map<ReferenceHub*, Entry*> entries;

void PlayerList::Start() {
	myInst = this;
}
void PlayerList::Update() {
	if (!myInst->IsActive || !_g->IsConnected)
		return;

	if (updateHubs) {
		HashSet* set = ReferenceHub::GetAllHubs();
		size_t cnt = 0;
		ReferenceHub** hubs = set->GetValues<ReferenceHub*>(&cnt);

		for (size_t i = 0; i < cnt; i++) {
			ReferenceHub* hub = hubs[i];
			NicknameSync* sync = hub->GetNicknameSync();

			Entry* ent = entries[hub];
			if (!ent) {
				ent = new Entry();
				ent->updated = true;
				ent->nick = nullptr;

				if (sync->IsNickSet())
					ent->nick = sync->GetDisplayName();
			}
			else if (!ent->nick && sync->IsNickSet()) 
				ent->nick = sync->GetDisplayName();

			ent->team = hub->GetTeam();

			entries[hub] = ent;
		}

		updateHubs = false;
	}
}

void PlayerList::OnDisconnect() {
	for (std::map<ReferenceHub*, Entry*>::iterator it = entries.begin(); it != entries.end(); it++) {
		delete it->second;
	}

	entries.clear();
}

static IDWriteTextFormat* txtFormat = nullptr;
#define FONT_SIZE 12
void PlayerList::Render(CustomRenderTarget* rt, UINT w, UINT h) {
	if (!myInst || !myInst->IsActive || !_g->IsConnected)
		return;

	if (!rt->CreateFormat(L"Verdana", FONT_SIZE, &txtFormat)) {
		logger->Error("PL: Failed to create format");
		return;
	}

	float ypos = 5;
	for (std::map<ReferenceHub*, Entry*>::iterator it = entries.begin(); it != entries.end(); it++) {
		Entry* ent = it->second;
		if (!ent || !ent->nick)
			continue;
		if (!ent->updated) {
			entries[it->first] = nullptr;
			entries.erase(it->first);

			delete ent;
			continue;
		}

		Il2CppWrapString* nick = ent->nick;
		rt->DrawTextW(nick->GetString(), min(nick->len, 32), txtFormat, D2D1::RectF(5, ypos, w, h), TeamToColor(ent->team)->GetBrush(rt));
		ypos += (FONT_SIZE + 5);
	}

	updateHubs = true;
}