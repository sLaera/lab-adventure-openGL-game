#include "Menu.h"
#include "../Game/CatLabGame.h"
#include "../Classes/Object.h"
#include <GL/glut.h>

extern CatLabgame* game;
Menu::Menu(Loader* l, int nodeIndex) : Object(l, nodeIndex)
{
}

Menu::Menu(Loader* l) : Object(l)
{
}

void Menu::init()
{
	x = 0.f;
	y = 0.f;
	z = 0.f;

	lu = getBoundingBox().back()->x - getBoundingBox().front()->x;
	al = getBoundingBox().back()->y - getBoundingBox().front()->y;
}

void Menu::render()
{
	glPushMatrix();
	glTranslatef(x, y, z);
	Object::render_all(1);
	glPopMatrix();
}

bool Menu::chkClick(float offset) {
			std::vector<aiVector3D*> b = getBoundingBox();
			return Utils::chkRayCastCollision(x,y,z,b.back()->x, b.back()->y+ offset, b.front()->x, b.front()->y + 0.5);
}