#include "../Classes/LevelManager.h"
#include "../Classes/Object.h"
#include "Start.h"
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
Start::Start() {
	catlab = new Menu(game->assetList["menu"], 0);
	StartRect = new Menu(game->assetList["menu"], 1);
	StatsRect = new Menu(game->assetList["menu"], 2);
	toggleRect = new Menu(game->assetList["menu"], 3);
	startScritta = new Menu(game->assetList["menu"], 4);
	StatsScritta = new Menu(game->assetList["menu"], 5);
	toggleScritta = new Menu(game->assetList["menu"], 6);
	omino = new Menu(game->assetList["menu"], 7);
	sfondo = new Menu(game->assetList["menu"], 8);
}

void Start::init() {
	openImgui = game->showImguiWindow;

}

bool prevClick = false;

float rotation = 0;
int lastTimeClick = 0;
void Start::render() {
	glLoadIdentity();
	gluLookAt(0.0, 0.0, 39.238, 0.0, -7.4, 0.0, 0.0, 8.0, 0.0);

	if (mouseIsPressedPrev != mouseIsPressed && mouseIsPressed) {
				if (StartRect->chkClick()) {
							game->lvl = lvl1;
				}

				if (StatsRect->chkClick()) {
					game->lvl = statsLvl;
				}

				if (toggleRect->chkClick() && !prevClick) {
							game->showImguiWindow = !game->showImguiWindow;
							prevClick = true;
							lastTimeClick = glutGet(GLUT_ELAPSED_TIME);
				}
				const int currentTime = glutGet(GLUT_ELAPSED_TIME);
				int delta = currentTime - lastTimeClick;
				if (prevClick && delta>100) {
							prevClick = false;
				}
	}

	catlab->init();
	StartRect->init();
	StatsRect->init();
	toggleRect->init();
	startScritta->init();
	StatsScritta->init();
	toggleScritta->init();
	omino->init();
	sfondo->init();

	if (StartRect->chkClick()) {
				StartRect->z += 0.5;
				startScritta->z += 0.5;
	}
	if (StatsRect->chkClick()) {
				StatsRect->z += 0.5;
				StatsScritta->z += 0.5;
	}
	if (toggleRect->chkClick()) {
				toggleRect->z += 0.5;
				toggleScritta->z += 0.5;
	}

	catlab->render();
	StartRect->render();
	StatsRect->render();
	toggleRect->render();
	startScritta->render();
	StatsScritta->render();
	toggleScritta->render();
	//sfondo->render();

	rotation += game->getTimeFrame() * 100;
	glPushMatrix();
	glTranslatef(-8,-8,0);
	glRotatef(rotation,0,1,0);
	omino->render();
	glPopMatrix();

	
}