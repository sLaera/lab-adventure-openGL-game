#include "Pavimento.h"
#include "../Classes/Object.h"
#include "../Game/CatLabGame.h"
#include <GL/glut.h>


extern CatLabgame* game;
Pavimento::Pavimento(Loader* l, int nodeIndex) : Object(l, nodeIndex)
{
}

Pavimento::Pavimento(Loader* l) : Object(l)
{
}

void Pavimento::init()
{
			x = 0.0;
			y = 0.0;
			z = 0.0;
			lenght = 666;
}

void Pavimento::setStartZ(float z)
{
			this->z = z;
}

void Pavimento::setReStartZ(float zRestart)
{
	//if (this->z >= this->z+ lenght) {
		this->zRestart = zRestart;
	//}
}

void Pavimento::stop()
{
			isMooving = false;
}

void Pavimento::render()
{
			glPushMatrix();
			glTranslatef(x, y - 2, z);
			glRotatef(270, 0, 1, 0);
			Object::render_all(2);
			glPopMatrix();

			if(isMooving)
						doMotion();
}

void Pavimento::doMotion() {
			z += game->getTimeFrame() * game->gameSpeed;
			if (z > lenght)			// Reset position for the background
			{
						z = zRestart + (z - lenght);
			}
}
