#include "Rectangle.h"
#include "../Classes/Object.h"
#include "../Game/CatLabGame.h"
#include <GL/glut.h>

extern CatLabgame* game;
RectangleOBJ::RectangleOBJ(Loader* l, int nodeIndex) : Object(l, nodeIndex)
{
}

RectangleOBJ::RectangleOBJ(Loader* l) : Object(l)
{
}

void RectangleOBJ::init()
{
			x = 0.4f;
			y = 16.3;
			z = -30.f;
}

void RectangleOBJ::render()
{
			glPushMatrix();
			glTranslatef(x, y, z);
			Object::render_all(1);
			glPopMatrix();
}


