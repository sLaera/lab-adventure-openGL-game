#pragma once

#include "../Classes/Game.h"
#include "../Classes/LevelManager.h"
#include "../Levels/ExampleLevel.h"
#include "../Levels/Level1.h"
#include "../Levels/Dead.h"
#include "../Levels/Start.h"
#include "../Constants/LevelIndex.h"
#include "../Levels/Start.h"
#include "../Levels/Statistics.h"

class CatLabgame : public Game {
private:
			ExampleLevel* livelloEsempio = nullptr;
			Level1* livello1 = nullptr;
			Dead* deadLevel = nullptr;
			Start* startLevel = nullptr;
			Statistics* statisticsLevel = nullptr;
			LevelIndex prevLvl = start;
			bool open;

public:
			LevelIndex lvl = start;
			float gravity = 0;
			bool showImguiWindow = DEBUG;
			float gameSpeed = 0;
			float zBack;
			int maxLives = 0;

public:
			CatLabgame();

			virtual void init() override;

			virtual void render() override;

			/*
			Dato il numero di oggetti a schermo calcola il delta tra gli spawn successivi
			*/
			float getDeltaSpawn(float nObj);
};