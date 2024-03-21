#include "../../Source.hpp"

struct Entry {
public:
	bool updated;

	ETeam team; // Current team
	ETeam validTeam; // The team that should be used

	ERoleType prevRole = ERoleType_None; // Used for anti film-maker detection
	//ERoleType role; // Current role
	ERoleType validRole; // The role that should be used

	wchar_t* text;
	size_t len;
};

PlayerList* myInst = nullptr;
bool updateHubs = true;

std::map<ReferenceHub*, Entry*> entries;

wchar_t* CreateNick(Il2CppWrapString* name, Il2CppWrapString* role, size_t* len) {
	size_t nlen = min(name->len, 64);
	size_t full = nlen + 3 + role->len;
	*len = full;

	wchar_t* nick = new wchar_t[full];
	memcpy(nick, &name->chars, nlen * sizeof(wchar_t));
	memcpy(nick + nlen, L" - ", 3 * sizeof(wchar_t));
	memcpy(nick + nlen + 3, &role->chars, role->len * sizeof(wchar_t));

	return nick;
}

void PlayerList::Start() {
	myInst = this;
}
void PlayerList::Update() {
	if (!myInst->IsActive || !_g->IsConnected)
		return;

	if (updateHubs) {
		HashSet* set = ReferenceHub::GetAllHubs();
		size_t cnt = 0;
		// This call should use already queried hubs
		ReferenceHub** hubs = set->GetValues<ReferenceHub*>(&cnt); 
		ReferenceHub* localHub = ReferenceHub::GetLocalHub();

		for (size_t i = 0; i < cnt; i++) {
			ReferenceHub* hub = hubs[i];
			if (hub == localHub)
				continue;

			NicknameSync* sync = hub->GetNicknameSync();

			if (!sync->IsNickSet())
				continue;

			Entry* ent = entries[hub];
			if (!ent) {
				ent = new Entry();
				entries[hub] = ent;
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
				ent->validRole = currRole;
				ent->validTeam = team;

				if (ent->text) {
					delete[] ent->text;
					ent->text = nullptr;
				}
			}

			ent->updated = true;
			if (!ent->text)
				ent->text = CreateNick(sync->GetDisplayName(), role->GetRoleName(), &ent->len);
		}

		updateHubs = false;
	}
}

void PlayerList::OnDisconnect() {
	for (std::map<ReferenceHub*, Entry*>::iterator it = entries.begin(); it != entries.end(); it++) {
		Entry* ent = it->second;
		if (ent->text)
			delete[] ent->text;

		delete ent;
	}

	entries.clear();
}

static IDWriteTextFormat* txtFormat = nullptr;
#define FONT_SIZE 12
void PlayerList::Render(CustomRenderTarget* rt, UINT w, UINT h) {
	if (!myInst || !myInst->IsActive || !_g->IsConnected)
		return;

	if (!rt->CreateFormat(L"Verdana", FONT_SIZE, &txtFormat)) {
#if !PRODUCTION
		logger->Error("PL: Failed to create format");
#else
		logger->Error("[0x3_2]: 0x1");
#endif // !PRODUCTION

		return;
	}

	float ypos = 5;
	for (std::map<ReferenceHub*, Entry*>::iterator it = entries.begin(); it != entries.end(); it++) {
		Entry* ent = it->second;
		if (!ent)
			continue;
		if (!ent->updated) {
			if (ent->text)
				delete[] ent->text;

			entries.erase(it->first);
			delete ent;

			continue;
		}
		if (!ent->text)
			continue;

		rt->DrawTextW(ent->text, ent->len, txtFormat, D2D1::RectF(5, ypos, w, h), TeamToColor(ent->validTeam)->GetBrush(rt));
		ypos += (FONT_SIZE + 5);

		ent->updated = false;
	}

	updateHubs = true;
}