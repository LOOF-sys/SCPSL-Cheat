#pragma once

#if !PRODUCTION

class DebugTab : public Tab {
public:
	void Init() override;
	void Draw(DRAW_ARGS) override;
};

#endif