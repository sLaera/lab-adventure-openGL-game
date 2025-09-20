#pragma once
#include "../Classes/Object.h"
#include "../Objects/suzanne.h"
#include "../Objects/Player.h"
#include "../Objects/Pavimento.h"
#include "../Constants/appProperties.h"
#include "../Objects/Enemy.h"
#include "../Objects/Vial.h"
#include "../Objects/Hourglass.h"
#include "../Objects/Timer.h"
#include "../Objects/Rectangle.h"
#include "../Classes/Struct.h"
#include "../Classes/LevelManager.h"
#include "../Objects/Life.h"

class Level1 : public LevelManager {
private:
			Player* player;
			Timer* timer;
			RectangleOBJ* rec;
			std::list<Pavimento*> segmentsList = {};
			bool openImgui;
			int spownerDelta;
			int vialDelta;
			std::list<Enemy*> cats = {};
			std::list<Vial*> vials = {};
			std::list<Hourglass*> hourglasses = {};
			bool godMode = false;
			int deltahourglass;
			bool isTime = false;
			int time = 0;
			int prevDiffTime = 0;
			Stats stats;
			int startTimePlay;
			

public:
			Level1();

			void init() override;

			void render() override;

			void finish();

			void restart();

			void dead();

			void chkCatColision(std::list<Enemy*> list);

private:
			void enemySpowner();
			void vialSpowner();
			void vialSpownerMalus();
			void hourglassSpowner();
};