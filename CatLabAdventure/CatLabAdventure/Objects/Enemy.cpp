#include "Enemy.h"
#include "../Game/CatLabGame.h"
#include "../Classes/Object.h"
#include <GL/glut.h>

extern CatLabgame* game;
Enemy::Enemy(Loader* l, int nodeIndex) : Object(l, nodeIndex)
{
}

Enemy::Enemy(Loader* l) : Object(l)
{
}

void Enemy::init()
{
			x = 0.f;
			y = 2.f;
			z = 0.f;
			//z = -100 + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (zRestart - -100)));
			//x = rand() % 40 - 20;
}

void Enemy::render()
{
			glPushMatrix();
			glTranslatef(x, y, z);
			glRotatef(90, 0, 1, 0);
			Object::render_all(1);
			glPopMatrix();

			doMotion();
}

void Enemy::doMotion()
{
			z += game->getTimeFrame() * game->gameSpeed;
			if (z > getBoundingBox().back()->x)
			{
						isOutside = true;
			}
}

void Enemy::spawn() {
			z = game->zBack;
			x = rand() % 40 -20;
}

bool Enemy::chkCollision(Object* o) {
			//controlla le collisioni considerando un margine di errore
			if (abs(o->x - x) < 3 && abs(o->y - y) < 3 && abs(o->z - z) < 3) {
						return true;
			}
			return false;
}