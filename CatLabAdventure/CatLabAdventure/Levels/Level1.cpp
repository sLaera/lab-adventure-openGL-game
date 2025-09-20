#include "../Classes/LevelManager.h"
#include "../Classes/Object.h"
#include "Level1.h"
#include "../Objects/suzanne.h"
#include "../Game/CatLabGame.h"
#include "../Constants/LevelIndex.h"
#include "../Objects/Player.h"
#include "../imgui/imgui.h"
#include "../imgui/imgui_impl_glut.h"
#include "../imgui/imgui_impl_opengl2.h"
#include "../Classes/utils.h"
#include "../Constants/appProperties.h"
#include "../Objects/Vial.h"
#include "../Objects/Hourglass.h"
#include "../Objects/Timer.h"
#include "../Objects/Rectangle.h"
#include <irrKlang.h>


extern CatLabgame* game;
Level1::Level1() {
			player = new Player(game->assetList["player"]);
			timer = new Timer();
			rec = new RectangleOBJ(game->assetList["rettangolo"]);
			segmentsList.push_back(new Pavimento(game->assetList["pavimento"]));
			segmentsList.push_back(new Pavimento(game->assetList["pavimento"]));
			//segmentsList.push_back(new Pavimento(game->assetList["pavimento"]));
}

void Level1::init() {
			openImgui = game->showImguiWindow;

			player->init();
			rec->init();

			int i = 0;
			for each (Pavimento* p in segmentsList)
			{
						p->init();
						
						p->setStartZ(-p->lenght * i);
						p->setReStartZ(-p->lenght * (segmentsList.size()-1));
						//p->setReStartZ(-p->lenght * i);
						i++;
			}

			cats.clear();
			vials.clear();

			spownerDelta = 3500;
			vialDelta = 10000;
			godMode = false;
			deltahourglass = 8400;
			isTime = true;
			time = 300000;
			timer->init();
			timer->setStartTime(time);

			prevDiffTime = glutGet(GLUT_ELAPSED_TIME);

			stats.nCats = 0;
			stats.nHGlass = 0;
			stats.nVials = 0;
			stats.time = 0;
			startTimePlay = glutGet(GLUT_ELAPSED_TIME);

			//---sound---
			game->SoundEngine->stopAllSounds();
			game->SoundEngine->play2D("audio/ophelia.mp3", true);
			game->gameSpeed = 60;
}

int lastTime = 0;
void Level1::enemySpowner() {
			const int currentTime = glutGet(GLUT_ELAPSED_TIME);
			int delta = currentTime - lastTime;

			if (delta > spownerDelta) {
				if (cats.size() < 40) {
					std::list<Enemy*> list = {};

					Enemy* e = new Enemy(game->assetList["cat"]);
					e->init();
					e->spawn();
					list.push_front(e);
					cats.push_front(e);
					
					if (game->gameSpeed>80) {
						Enemy* e1 = new Enemy(game->assetList["cat"]);
						e1->init();
						e1->spawn();
						list.push_front(e1);
						cats.push_front(e1);
						chkCatColision(list);
					}

					if (game->gameSpeed > 150) {
						Enemy* e1 = new Enemy(game->assetList["cat"]);
						e1->init();
						e1->spawn();
						list.push_front(e1);
						cats.push_front(e1);
						chkCatColision(list);
					}

					if (game->gameSpeed > 250) {
						Enemy* e1 = new Enemy(game->assetList["cat"]);
						e1->init();
						e1->spawn();
						list.push_front(e1);
						cats.push_front(e1);
						chkCatColision(list);
					}

					if (game->gameSpeed >= 300) {
						Enemy* e1 = new Enemy(game->assetList["cat"]);
						e1->init();
						e1->spawn();
						list.push_front(e1);
						cats.push_front(e1);
						chkCatColision(list);
					}
					//all'aumentare della difficoltà aumenta il numero di nemici per riga

					lastTime = currentTime;
				}
			}
}

int lastTimeHourglass = 0;
void Level1::hourglassSpowner() {
			const int currentTime = glutGet(GLUT_ELAPSED_TIME);
			int delta = currentTime - lastTimeHourglass;

			if (delta > deltahourglass) {
						Hourglass* h = new Hourglass(game->assetList["clessidra"]);
						h->init();
						h->spawn();
						for each (Enemy * e in cats)
						{
									if (abs(e->x - h->x) < 5 && abs(e->y - h->y) < 5 && abs(e->z - h->z) < 5) {
												h->x += 5;
												if (h->x >= 20) {
															h->x += -10;
												}
									}
						}
						hourglasses.push_front(h);
						lastTimeHourglass = currentTime;
			}
}

int lastTimeVial = 0;
void Level1::vialSpowner() {
			const int currentTime = glutGet(GLUT_ELAPSED_TIME);
			int delta = currentTime - lastTimeVial;

			if (delta > vialDelta) {
						Vial* v = new Vial(game->assetList["ampolla"]);
						v->init();
						v->spawn();
						vials.push_front(v);
						lastTimeVial = currentTime;
			}
}

int lastTimemalus = 0;
void Level1::vialSpownerMalus() {
			const int currentTime = glutGet(GLUT_ELAPSED_TIME);
			int delta = currentTime - lastTimemalus;

			if (delta > (vialDelta / 2) +rand() % 100 + 100) {
						Vial* v = new Vial(game->assetList["ampolla_malus"]);
						v->init();
						v->spawn();
						v->isMalus = true;
						vials.push_front(v);
						lastTimemalus = currentTime;
			}
}

float eyex = 0.f, eyey = 7.f, eyez = 15.f,
centerx = 0.0, centery = 2.0, centerz = -5.0,
upx = 0.0, upy = 8.0, upz = 0.0;

float x,y,z,d;
float x1, y_1, z1, d1 , d2, d3;
void Level1::render() {
			//===============Difficoltà==================
			const int currentTime = glutGet(GLUT_ELAPSED_TIME);
			int delta = currentTime - prevDiffTime;
			if (delta>10000) {
						prevDiffTime = glutGet(GLUT_ELAPSED_TIME);
						game->gameSpeed += 10;
						spownerDelta -= 100;//compenso della velocità sullo spawn
						if (spownerDelta <= 500) {
									spownerDelta = 500;
						}
						if (game->gameSpeed>300) {
									game->gameSpeed = 300;
						}
			}
			//===========================================



			/*glDisable(GL_LIGHT0);
			glEnable(GL_LIGHT1);
			GLfloat LightPosition[] = { x, y, z, d };
			GLfloat LightAmbient[] = { x1, x1, x1, d1 };
			GLfloat LightDiffuse[] = { y_1, y_1, y_1, d2 };
			GLfloat LightSpecular[] = { z1, z1, z1, d3 };
			glLightfv(GL_LIGHT1, GL_AMBIENT, LightAmbient);
			glLightfv(GL_LIGHT1, GL_DIFFUSE, LightDiffuse);
			glLightfv(GL_LIGHT1, GL_SPECULAR, LightSpecular);
			glLightfv(GL_LIGHT1, GL_POSITION, LightPosition);*/

			float tmp = 0.5;

			glLoadIdentity();
			gluLookAt(eyex, eyey, eyez, centerx, centery, centerz, upx, upy, upz);
			glScalef(tmp, tmp, tmp);

			player->render();

			//=======================enemy====================
			enemySpowner();
			std::list<Enemy*> toRemove = {};
			for each (Enemy * cat in cats) {
						cat->render();

						if (cat->chkCollision(player) && !godMode) {
									game->SoundEngine->play2D("audio/enemy.wav");
									stats.nCats++;
									player->lives--;
						}

						if (cat->isOutside || cat->chkCollision(player)) {
									toRemove.push_back(cat);
						}
			}
			//--destroy
			for each (Enemy * cat in toRemove) {
						cats.remove(cat);
			}
			toRemove.clear();
			//===============================================

			//===============background===================
			for each (Pavimento * p in segmentsList)
			{
						p->render();
			}
			//=========================================

			//================Hourglass=====================
			hourglassSpowner();
			std::list<Hourglass*> toRemoveHourglass = {};
			for each (Hourglass * hourglass in hourglasses) {
				hourglass->render();

				if (hourglass->chkCollision(player) && !godMode) {
						game->SoundEngine->play2D("audio/bleep.mp3");
						timer->currentTime+=10000;
						stats.nHGlass++;
				}

				if (hourglass->isOutside || hourglass->chkCollision(player)) {
					toRemoveHourglass.push_back(hourglass);
				}
			}
			//--destroy
			for each (Hourglass * hourglass in toRemoveHourglass) {
				hourglasses.remove(hourglass);
			}
			toRemoveHourglass.clear();
			//==============================================

			//===============vials========================
			vialSpowner();
			vialSpownerMalus();
			std::list<Vial*> toRemoveVial = {};
			for each (Vial * vial in vials) {
						vial->render();

						//todo: controlla che � stata cliccata
						if (vial->chkRayCast()) {
									game->SoundEngine->play2D("audio/vial.wav");
									stats.nVials++;
									if (vial->isMalus) {
												if (player->lives > 0) {
															player->lives--;
												}
									}
									else {
												if (player->lives < game->maxLives) {
															player->lives++;
												}
									}
									vial->disappear();//inizia la fase di scomparsa
						}

						if (vial->toDelete) {
									toRemoveVial.push_back(vial);
						}
			}
			//--destroy
			for each (Vial * vial in toRemoveVial) {
						vials.remove(vial);
			}
			toRemoveVial.clear();
			//============================================
			
			glClear(GL_DEPTH_BUFFER_BIT);
			//===lifes===
			for (int i = 0; i < player->lives; i++)
			{
				Life* l = new Life(game->assetList["cuore"]);
				l->init();
				l->x += i*8;
				if (openImgui)
				{
							ImGui::Begin("cuore", &openImgui);
							l->imguiCoordinates(std::to_string(i));
							ImGui::End();
				}
				l->render();
			}

			//================timer==========================
			//glEnable(GL_LIGHT0);
			rec->render();
			//glDisable(GL_LIGHT0);
			//glDisable(GL_LIGHTING);
			timer->render();
			//===============================================


			if (player->lives <= 0 || timer->isTimeOut) {
						stats.time = glutGet(GLUT_ELAPSED_TIME) - startTimePlay;
						Utils::saveStats(stats);
						dead();
			}


			//===================== imgui===================
			if (openImgui)
			{
						Pavimento* p = segmentsList.front();
						ImGui::Begin("Livello 1", &openImgui);
						ImGui::Text("Player");
						ImGui::SliderInt("Vite", &player->lives, 0.f, 3);
						ImGui::SliderFloat("runSpeed", &player->runSpeed, -100.0f, 100.0f);
						ImGui::SliderFloat("coda y", &player->a, -2.0f, 2.0f);
						if (ImGui::Button("god mode")) {
									godMode = true;
						}
						ImGui::Text("Timer");
						Object::imguiCoordinates(&timer->x,&timer->y, &timer->y,"t ");
						ImGui::Text("rec");
						rec->imguiCoordinates("rec");
						ImGui::Text("Pavimento");
						int i = 0;
						for each (Pavimento * p in segmentsList)
						{
									ImGui::Text("--------");
									p->imguiCoordinates(std::to_string(i) + "");
									i++;
						}
						if (ImGui::Button("stop")) {
									for each (Pavimento * p in segmentsList)
									{
												p->stop();
									}
						}
						ImGui::Text("ampolle: %d", vials.size());
						if (vials.size() > 0) {
									vials.front()->imguiCoordinates("front amp: ");
									ImGui::SliderFloat("A", &vials.front()->a, -2000.0f, 1);
						}
						ImGui::Text("Nemici");
						ImGui::Text("Gatti: %d", cats.size());
						/*if (cats.size() > 0) {
									cats.front()->imguiCoordinates("front: ");
						}*/
						ImGui::End();

						ImGui::Begin("Camera Livello 1", &openImgui);
						ImGui::SliderFloat("eyex", &eyex, -50.0, 50.0);
						ImGui::SliderFloat("eyey", &eyey, -50.0, 50.0);
						ImGui::SliderFloat("eyez", &eyez, -50.0, 50.0);
						ImGui::SliderFloat("centerx", &centerx, -50.0, 50.0);
						ImGui::SliderFloat("centery", &centery, -50.0, 50.0);
						ImGui::SliderFloat("centerz", &centerz, -50.0, 50.0);
						ImGui::SliderFloat("upx", &upx, -50.0, 50.0);
						ImGui::SliderFloat("upy", &upy, -50.0, 50.0);
						ImGui::SliderFloat("upz", &upz, -50.0, 50.0);
						ImGui::End();

						ImGui::Begin("luci", &openImgui);
						ImGui::SliderFloat("x ", &x, -100, 100);
						ImGui::SliderFloat("y ", &y, -100, 100);
						ImGui::SliderFloat("z ", &z, -100, 100);
						ImGui::SliderFloat("d ", &d, -1, 1);
						ImGui::SliderFloat("x 1", &x1, -1, 1);
						ImGui::SliderFloat("y_1", &y_1, -1, 1);
						ImGui::SliderFloat("z 1", &z1, -1, 1);
						ImGui::SliderFloat("d 1", &d1, -1, 1);
						ImGui::SliderFloat("d 2", &d2, -1, 1);
						ImGui::SliderFloat("d 3", &d3, -1, 1);

						ImGui::End();
			}
			//==============================================

			
}


void Level1::finish()
{
			game->lvl = LevelIndex::lvl2;
}

void Level1::restart()
{
			game->lvl = LevelIndex::lvl1;
			init();
}

void Level1::dead()
{
			game->lvl = LevelIndex::dead;
			init();
}

void Level1::chkCatColision(std::list<Enemy*> list)
{
	bool isChanged = false;
	for each (Enemy * e in list)
	{
		for each (Enemy * e1 in list) {
			if (e1 != e && abs(e->x - e1->x) < 3 && abs(e->y - e1->y) < 3 && abs(e->z - e1->z) < 3) {
				e->spawn();
				isChanged = true;
			}
		}
	}
	if(isChanged)
		chkCatColision(list);
	return;
}
