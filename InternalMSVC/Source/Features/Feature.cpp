#include "../Source.hpp"

std::map<ETeam, Color*> teamToColor = {
	{ ETeam_SCP, new Color32(220, 0, 0) },
	{ ETeam_FoundationForces, new Color32(20, 80, 220) },
	{ ETeam_ChaosInsurgency, new Color32(0, 120, 30) },
	{ ETeam_Scientists, new Color32(220, 190, 60) },
	{ ETeam_ClassD, new Color32(230, 110, 20) },
	{ ETeam_Dead, new Color32(100, 100, 100) },
	{ ETeam_OtherAlive, new Color32(210, 20, 190) }
};
Color* defaultCol = new Color(0, 0, 0);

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