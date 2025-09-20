#pragma once
#include "../Classes/Object.h"
#include "../Objects/suzanne.h"
#include "../Constants/appProperties.h"
#include "../Objects/Menu.h"

class Start : public LevelManager {

private:

	bool openImgui;
	Menu* catlab;
	Menu* StartRect;
	Menu* StatsRect;
	Menu* toggleRect;
	Menu* startScritta;
	Menu* StatsScritta;
	Menu* toggleScritta;
	Menu* omino;
	Menu* sfondo;
	Menu* a;

public:
	Start();

	void init() override;

	void render() override;
};