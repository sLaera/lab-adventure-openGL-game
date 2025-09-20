#include "../Classes/Game.h"
#include "../Classes/LevelManager.h"
#include "../Levels/ExampleLevel.h"
#include "CatLabGame.h"
#include "../imgui/imgui.h"
#include "../imgui/imgui_impl_glut.h"
#include "../imgui/imgui_impl_opengl2.h"

CatLabgame::CatLabgame() : Game(
{
			{"player", new Loader("models\\player", "player.obj")},
			{"pavimento", new Loader("models\\pavimento", "pavimento.obj")},
			{"pavimento", new Loader("models\\pavimento", "pavimento.obj")},
			{"ampolla", new Loader("models\\ampolla", "ampolla.obj")},
			{"ampolla_malus", new Loader("models\\ampolla", "ampolla_malus.obj")},
			{"clessidra", new Loader("models\\clessidra", "clessidra.obj")},
			{"gameover", new Loader("models\\gameover", "gameover.obj")},
			{"cat", new Loader("models\\cat", "cat.obj")},
			{"menu", new Loader("models\\menu", "menu.obj")},
			{"rettangolo", new Loader("models\\rettangolo", "rettangolo.obj")},
			{"cuore", new Loader("models\\Cuore", "cuore.obj")}
}
) {
			//---Dovrebbe rimanere vuoto
}

void CatLabgame::init() {
			Game::init();
			assetList;
			gravity = -90;//costante
			zBack = -500;//costante
			gameSpeed = 60; // cambia in base alla difficolt�
			maxLives = 3;// cambia in base alla difficolt�

			livelloEsempio = new ExampleLevel();
			livello1 = new Level1();
			deadLevel = new Dead();
			startLevel = new Start();
			statisticsLevel = new Statistics();

			//Indice del livello mostrato
			lvl = start;
			startLevel->init();

			//todo:solo per test
			//lvl = lvl1;
			//livello1->init();
			showImguiWindow = DEBUG;
			open = showImguiWindow;

			//glutInitDisplayMode(GLUT_MULTISAMPLE);
			/*glEnable(GL_POLYGON_SMOOTH);
			glEnable(GL_LINE_SMOOTH);
			glEnable(GL_POINT_SMOOTH);*/
}

void CatLabgame::render() {
			open = showImguiWindow;
			Game::render();

			LevelManager* currentLevel = nullptr;

			switch (lvl) {
			case lvl1:
				currentLevel = livello1;
				break;
			case lvl2:
				currentLevel = livelloEsempio;
				break;
			case dead:
				currentLevel = deadLevel;
				break;
			case start:
				currentLevel = startLevel;
				break;
			case statsLvl:
				currentLevel = statisticsLevel;
				break;
			default:
				currentLevel = livelloEsempio;
			}

			//---se cambio livello devo fare init del nuovo livello mostrato
			if (prevLvl != lvl)
			{
						SoundEngine->stopAllSounds();
						currentLevel->init();
			}
			prevLvl = lvl;


			//=================luci=============
			if (lvl == start || lvl == dead)
			{
						glDisable(GL_LIGHT0);
						glEnable(GL_LIGHT1);
						GLfloat LightPosition[] = { 0, 34.52, 20.3, 0.31 };
						GLfloat LightAmbient[] = { 0.315, 0.315, 0.315, 0 };
						GLfloat LightDiffuse[] = { 1, 1, 1, 0 };
						GLfloat LightSpecular[] = { 0.071, 0.071, 0.071, 0 };
						glLightfv(GL_LIGHT1, GL_AMBIENT, LightAmbient);
						glLightfv(GL_LIGHT1, GL_DIFFUSE, LightDiffuse);
						glLightfv(GL_LIGHT1, GL_SPECULAR, LightSpecular);
						glLightfv(GL_LIGHT1, GL_POSITION, LightPosition);
			}
			else {
						glEnable(GL_LIGHT0);
			}

			/*glEnable(GL_LIGHT2);
			GLfloat LightPosition1[] = { 0, 26.9, -2, 0.031 };
			GLfloat LightAmbient1[] = { 0.22, 0.22, 0.22, 0 };
			GLfloat LightDiffuse1[] = { 0.9, 0.9, 0.9, 0 };
			GLfloat LightSpecular1[] = { 0.02, 0.02, 0.02, 0 };
			glLightfv(GL_LIGHT2, GL_AMBIENT, LightAmbient1);
			glLightfv(GL_LIGHT2, GL_DIFFUSE, LightDiffuse1);
			glLightfv(GL_LIGHT2, GL_SPECULAR, LightSpecular1);
			glLightfv(GL_LIGHT2, GL_POSITION, LightPosition1);*/

			/*glEnable(GL_LIGHT3);
			GLfloat LightPosition2[] = { 0, 100, 100, 0.8 };
			GLfloat LightAmbient2[] = { 0, 0, 0, 0 };
			GLfloat LightDiffuse2[] = { 2, 2, 2, 2 };
			GLfloat LightSpecular2[] = { 0, 0, 0, 0 };
			glLightfv(GL_LIGHT3, GL_AMBIENT, LightAmbient2);
			glLightfv(GL_LIGHT3, GL_DIFFUSE, LightDiffuse2);
			glLightfv(GL_LIGHT3, GL_SPECULAR, LightSpecular2);
			glLightfv(GL_LIGHT3, GL_POSITION, LightPosition2);*/
			//==================================


			glClearColor(146.f/255.f, 175.f/ 255.f, 215.f/ 255.f, 1);

			currentLevel->render();

			//===================== imgui===================
			if (open)
			{
						ImGui::Begin("Global game", &open);
						ImGui::Text("Game Speed");
						ImGui::SliderFloat("gravity", &gravity, -1000.0f, 1000.0f);
						ImGui::SliderFloat("gameSpeed", &gameSpeed, -1000.0f, 1000.0f);
						ImGui::End();
			}
			//==============================================

}

float CatLabgame::getDeltaSpawn(float nObj)
{
			return -1 * zBack/(getTimeFrame()*gameSpeed* nObj);//s=v*t => t= s/v
}
