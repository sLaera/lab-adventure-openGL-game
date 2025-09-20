#include "Life.h"
#include "../Game/CatLabGame.h"
#include "../Classes/Object.h"

extern CatLabgame* game;
Life::Life(Loader* l, int nodeIndex) : Object(l, nodeIndex)
{
}

Life::Life(Loader* l) : Object(l)
{
}

void Life::init()
{
	x = -70.f;
	y = 15.3f;
	z = -100.f;
}

void Life::render()
{
	glPushMatrix();
	glTranslatef(x, y, z);
	glRotatef(40,0,1,0);
	Object::render_all(0.8);
	glPopMatrix();
}
