#include "Gameover.h"
#include "../Game/CatLabGame.h"
#include "../Classes/Object.h"
#include <GL/glut.h>

extern CatLabgame* game;
Gameover::Gameover(Loader* l, int nodeIndex) : Object(l, nodeIndex)
{
}

Gameover::Gameover(Loader* l) : Object(l)
{
}

void Gameover::init()
{
	x = 0.f;
	y = 0.f;
	z = 0.f;

	l = getBoundingBox().back()->x - getBoundingBox().front()->x;
	a = getBoundingBox().back()->y - getBoundingBox().front()->y;
}

void Gameover::render()
{
	glPushMatrix();
	glTranslatef(x, y, z);
	Object::render_all(1);
	glPopMatrix();
}