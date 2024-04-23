#include "../../Source.hpp"

#pragma region Types & Definitions

#define FONT_SIZE 12

struct Entry {
	bool updating;

	ETeam team; // Current team
	ETeam validTeam; // The team that should be used

	ERoleType prevRole = ERoleType_None; // Used for anti film-maker detection
	//ERoleType role; // Current role
	ERoleType validRole; // The role that should be used

	wchar_t* text;
	size_t len;
};

#pragma endregion
#pragma region Variables

static PlayerList* myInst = nullptr;
static ReferenceHub* localHub = nullptr;
static std::map<ReferenceHub*, Entry*> entries;

static IDWriteTextFormat* m_txtFormat = nullptr;

#pragma endregion
#pragma region Functions

static wchar_t* CreateNick(Il2CppWrapString* name, Il2CppWrapString* role, size_t* len) {
	size_t nlen = min(name->len, 64);
	size_t full = nlen + 3 + role->len;
	*len = full;

	wchar_t* nick = new wchar_t[full];
	memcpy(nick, &name->chars, nlen * sizeof(wchar_t));
	memcpy(nick + nlen, L" - ", 3 * sizeof(wchar_t));
	memcpy(nick + nlen + 3, &role->chars, role->len * sizeof(wchar_t));

	return nick;
}

#pragma endregion

void PlayerList::Start() {
	myInst = this;

	Config::AddEntry(hashWideString(L"PlayerList_active"), &IsActive);
	Config::AddEntry(hashWideString(L"PlayerList_antifilm"), &antiFilmMaker);
}
void PlayerList::Update() {
	if (!IsActive || !_g->IsConnected)
		return;

	HashSet* set = ReferenceHub::GetAllHubs();
	std::map<ReferenceHub*, Entry*> oldPlrs = entries;

	size_t cnt = 0;
	ReferenceHub** hubs = set->GetValues<ReferenceHub*>(&cnt);
	for (size_t i = 0; i < cnt; i++) {
		ReferenceHub* hub = hubs[i];

		// Skip our client
		if (hub == localHub)
			continue;

		NicknameSync* sync = hub->GetNicknameSync();
		Il2CppWrapString* plrNick = sync->GetDisplayName();
		if (!sync->IsNickSet()) {
#if !PRODUCTION
			if (FeatureManager::debugMode) {
				std::cout << "Skipped due to nick not being set" << std::endl;
			}
#endif
			continue;
		}

		Entry* ent = entries[hub];
		if (ent)
			oldPlrs.erase(hub);

		bool created = false;
		if (!ent) {
			ent = new Entry();
			created = true;
		}

		PlayerRoleBase* role = hub->GetRoleManager()->GetRole();
		ERoleType currRole = role->GetRoleType();
		ETeam team = role->GetTeam();

		if (antiFilmMaker) {
			if (currRole == ERoleType_Spectator || currRole == ERoleType_Overwatch) {
				ent->prevRole = ERoleType_None;
				goto EXIT_FILMMAKER;
			}

			if (currRole == ERoleType_Filmmaker && ent->prevRole != ERoleType_None) {
				currRole = ent->prevRole;
				team = ent->team;
			}

			if (ent->prevRole != currRole && currRole != ERoleType_Filmmaker)
				ent->prevRole = currRole;
		}
	EXIT_FILMMAKER:
		if (currRole != ent->validRole) {
			ent->updating = true;

			ent->validRole = currRole;
			ent->validTeam = team;

			if (ent->text) {
				delete[] ent->text;
				ent->text = nullptr;
			}
		}

		if (!ent->text) {
			ent->updating = true;
			ent->text = CreateNick(plrNick, role->GetRoleName(), &ent->len);
		}
		ent->updating = false;

		if (created)
			entries[hub] = ent;
	}

	for (std::map<ReferenceHub*, Entry*>::iterator it = oldPlrs.begin(); it != oldPlrs.end(); it++) {
		ReferenceHub* hub = it->first;
		if (!hub)
			continue;

		entries.erase(hub);
	}
}

void PlayerList::OnConnect() {
	localHub = ReferenceHub::GetLocalHub();
}
void PlayerList::OnDisconnect() {
	for (std::map<ReferenceHub*, Entry*>::iterator it = entries.begin(); it != entries.end(); it++) {
		Entry* ent = it->second;
		if (!ent)
			continue;

		if (ent->text)
			delete[] ent->text;

		delete ent;
	}
	entries.clear();
}

#pragma region Rendering

bool PlayerList::D2DInit() {
	if (!D2DRenderer::CreateFormat(L"Verdana", FONT_SIZE, &m_txtFormat)) {
#if !PRODUCTION
		logger->Error("[PL]: Failed to create format");
#else
		logger->Error("[0x3_2]: 0x1");
#endif // !PRODUCTION
		return false;
	}

	return true;
}
void PlayerList::Render(CustomRenderTarget* rt, UINT w, UINT h) {
	if (!myInst || !myInst->IsActive || !_g->IsConnected)
		return;

	float ypos = 10 + 15 /*SCP's fontsize for ping*/;
	std::map<ReferenceHub*, Entry*> current = entries;
	for (std::map<ReferenceHub*, Entry*>::iterator it = current.begin(); it != current.end(); it++) {
		Entry* ptr = it->second;
		if (!ptr)
			continue;

		// Wait for the game thread to update the player
		while (ptr->updating)
			Sleep(1);

		// Deref the pointer so we get the updated values without the game being able to fuck our render
		Entry ent = *ptr;
		if (!ent.text)
			continue;

		Color* col = TeamToColor(ent.validTeam);
		rt->DrawTextW(
			ent.text,
			ent.len,
			m_txtFormat,
			D2D1::RectF(
				5,
				ypos,
				w,
				h
			),
			col->GetBrush(rt)
		);
		ypos += (FONT_SIZE + 5);
	}
}

#pragma endregion
