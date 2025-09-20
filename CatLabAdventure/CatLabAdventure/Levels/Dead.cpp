#include "../Classes/LevelManager.h"
#include "../Classes/Object.h"
#include "Dead.h"
#include "../Objects/suzanne.h"
#include "../Game/CatLabGame.h"
#include "../Constants/LevelIndex.h"
#include "../Objects/Player.h"
#include "../imgui/imgui.h"
#include "../imgui/imgui_impl_glut.h"
#include "../imgui/imgui_impl_opengl2.h"
#include "../Classes/utils.h"
#include "../Constants/appProperties.h"
#include "../Objects/Menu.h"

extern int mouseX;
extern int mouseY;
extern bool mouseIsPressed;
extern bool mouseIsPressedPrev;
extern CatLabgame* game;
Dead::Dead() {
	gameover = new Menu(game->assetList["gameover"], 0);
	riavvia = new Menu(game->assetList["gameover"], 1);
	menu = new Menu(game->assetList["gameover"], 2);
	statistiche = new Menu(game->assetList["gameover"], 3);
	riavviascritta = new Menu(game->assetList["gameover"], 4);
	menuscritta = new Menu(game->assetList["gameover"], 5);
	impostazioniscritta = new Menu(game->assetList["gameover"], 6);
	omino = new Menu(game->assetList["gameover"], 7);
	sangue = new Menu(game->assetList["gameover"], 8);
}

void Dead::init() {
	openImgui = game->showImguiWindow;
}



void Dead::render() {
	glLoadIdentity();
	gluLookAt(0.0, 0.0, 39.238, 0.0, -7.4, 0.0, 0.0, 8.0, 0.0);

	gameover->init();
	riavvia->init();
	menu->init();
	statistiche->init();
	riavviascritta->init();
	menuscritta->init();
	impostazioniscritta->init();
	omino->init();
	sangue->init();

	if (mouseIsPressed != mouseIsPressedPrev && mouseIsPressed) {
				if (riavvia->chkClick()) {
							game->lvl = lvl1;
				}else
				if (menu->chkClick()) {
							game->lvl = start;
				}else
				if (statistiche->chkClick()) {
					game->lvl = statsLvl;
				}
	}

	if (riavvia->chkClick()) {
				riavvia->z += 0.5;
				riavviascritta->z += 0.5;
	}
	if (riavvia->chkClick()) {
				riavvia->z += 0.5;
				riavviascritta->z += 0.5;
	}
	if (menu->chkClick()) {
				menu->z += 0.5;
				menuscritta->z += 0.5;
	}
	if (statistiche->chkClick()) {
				statistiche->z += 0.5;
				impostazioniscritta->z += 0.5;
	}

	gameover->render();
	riavvia->render();
	menu->render();
	statistiche->render();
	riavviascritta->render();
	menuscritta->render();
	impostazioniscritta->render();
	omino->render();
	sangue->render();
}