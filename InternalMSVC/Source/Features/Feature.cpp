#include "../Source.hpp"

static std::map<ETeam, Color*> teamToColor = {
	{ ETeam_SCP, new Color32(220, 0, 0) },
	{ ETeam_FoundationForces, new Color32(20, 80, 220) },
	{ ETeam_ChaosInsurgency, new Color32(0, 120, 30) },
	{ ETeam_Scientists, new Color32(220, 190, 60) },
	{ ETeam_ClassD, new Color32(230, 110, 20) },
	{ ETeam_Dead, new Color32(100, 100, 100) },
	{ ETeam_OtherAlive, new Color32(210, 20, 190) }
};
static Color* defaultCol = new Color(0, 0, 0);

/*static const wchar_t SCP_team[4]{L"SCP"};
static const wchar_t MTF_team[4]{ L"MTF" };
static const wchar_t CHAOS_team[6]{ L"CHAOS" };
static const wchar_t SCIENTIST_team[4]{ L"SCI" };
static const wchar_t DCLASS_team[7]{ L"DCLASS" };
static const wchar_t SPECTATOR_team[5]{ L"SPEC" }; //TODO: Randomize this string maybe if not used in Player tab
static const wchar_t TUTORIAL_team[4]{ L"TUT" };

static std::map<ETeam, uint64_t> teamToName = {
	{ ETeam_SCP, encodeString(SCP_team) },
	{ ETeam_FoundationForces, encodeString(MTF_team) },
	{ ETeam_ChaosInsurgency, encodeString(CHAOS_team) },
	{ ETeam_Scientists, encodeString(SCIENTIST_team) },
	{ ETeam_ClassD, encodeString(DCLASS_team) },
	{ ETeam_Dead, encodeString(SPECTATOR_team) },
	{ ETeam_OtherAlive, encodeString(TUTORIAL_team) }
};*/

void Feature::InvalidateColors() {
	for (std::map<ETeam, Color*>::iterator it = teamToColor.begin(); it != teamToColor.end(); it++) {
		Color* c = it->second;
		if (!c)
			continue;

		c->InvalidateBrushes();
	}

	if (defaultCol)
		defaultCol->InvalidateBrushes();
}

Color* Feature::TeamToColor(ETeam t) {
	Color* c = teamToColor[t];
	if (!c)
		return defaultCol;

	return c;
}
/*const wchar_t* Feature::GetTeamName(ETeam t, uint32_t* len) {
	uint64_t n = teamToName[t];
	if (!n) {
		*len = 5;
		return L"NONE";
	}

	return decodeString(n, len);
}*/
bool Feature::IsFriendly(ETeam myTeam, ETeam pTeam, bool dclassAsTeam) {
	if (myTeam == pTeam)
		if ((myTeam == ETeam_OtherAlive || pTeam == ETeam_OtherAlive) || ((myTeam == ETeam_ClassD || pTeam == ETeam_ClassD) && !dclassAsTeam))
			return false;
		else return true;

	if (myTeam == ETeam_Dead || pTeam == ETeam_Dead)
		return true;

	if (pTeam == ETeam_FoundationForces && myTeam == ETeam_Scientists)
		return true;
	if (pTeam == ETeam_ChaosInsurgency && myTeam == ETeam_ClassD)
		return true;
	if (pTeam == ETeam_Scientists && myTeam == ETeam_FoundationForces)
		return true;
	if (pTeam == ETeam_ClassD && myTeam == ETeam_ChaosInsurgency)
		return true;

	return false;
}