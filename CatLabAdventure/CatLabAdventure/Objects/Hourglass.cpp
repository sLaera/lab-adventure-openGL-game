#include "Hourglass.h"
#include "../Game/CatLabGame.h"
#include "../Classes/Object.h"
#include <GL/glut.h>

extern CatLabgame* game;
Hourglass::Hourglass(Loader* l, int nodeIndex) : Object(l, nodeIndex)
{
}

Hourglass::Hourglass(Loader* l) : Object(l)
{
}

void Hourglass::init()
{
	x = 0.f;
	y = -1.f;
	z = 0.f;

	//z = -100 + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (zRestart - -100)));
	//x = rand() % 40 - 20;
}

void Hourglass::render()
{
	glPushMatrix();
	glTranslatef(x, y, z);
	Object::render_all(1);
	glPopMatrix();

	doMotion();
}

void Hourglass::doMotion()
{
	z += game->getTimeFrame() * game->gameSpeed;
	if (z > getBoundingBox().back()->x)
	{
		isOutside = true;
	}
}

void Hourglass::spawn() {
	z = game->zBack;
	x = rand() % 40 - 20;
}

bool Hourglass::chkCollision(Object* o) {
	//controlla le collisioni considerando un margine di errore
	if (abs(o->x - x) < 3 && abs(o->y - y) < 3 && abs(o->z - z) < 3) {
		return true;
	}
	return false;
}