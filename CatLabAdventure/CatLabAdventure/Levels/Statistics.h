#pragma once

#include "../Classes/LevelManager.h"
#include <list>
#include "../Classes/Struct.h"

class Statistics : public LevelManager
{

private:
	std::list<Stats> statsList;
	bool openImgui;

public:
			Statistics();

			void init() override;

			void render() override;


};

