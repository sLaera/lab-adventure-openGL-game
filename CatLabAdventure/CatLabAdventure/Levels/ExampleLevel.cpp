#include "../Classes/LevelManager.h";
#include "../Classes/Object.h";
#include "ExampleLevel.h"
#include "../Objects/suzanne.h"
#include "../Game/CatLabGame.h"
#include "../Constants/LevelIndex.h"

extern CatLabgame* game;
ExampleLevel::ExampleLevel() {
			const auto l = game->assetList["player"];
			suzanne = new Suzanne(l);
			suzanne2 = new Suzanne(l, 1);
}

void ExampleLevel::init() {
			suzanne->init();
			suzanne2->init();
}

void ExampleLevel::render() {
			float tmp = 0.1;
			glScalef(tmp, tmp, tmp);

			suzanne->render(2, 0.5);

			suzanne->render(1, 1);

			suzanne2->render(0, 1);
}

void ExampleLevel::finish()
{
			//game->lvl = Level2;
}

void ExampleLevel::restart()
{
			//game->lvl = Level1;
			//init();
}
