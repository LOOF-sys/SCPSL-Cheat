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

Color* Feature::TeamToColor(ETeam t) {
	Color* c = teamToColor[t];
	if (!c)
		return defaultCol;

	return c;
}