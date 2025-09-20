#include "Vial.h"
#include "../Classes/Object.h"
#include "../Game/CatLabGame.h"
#include <GL/glut.h>
#include "../../glm/ext/matrix_transform.hpp"
#include "../../glm/vec2.hpp"
#include "../../glm/vec3.hpp" // glm::vec3
#include "../../glm/vec4.hpp" // glm::vec4
#include "../../glm/gtc/matrix_inverse.hpp"
#include "../../glm/mat4x4.hpp"

extern int mouseX;
extern int mouseY;
extern bool mouseIsPressed;

extern CatLabgame* game;
Vial::Vial(Loader* l, int nodeIndex) : Object(l, nodeIndex)
{
}

Vial::Vial(Loader* l) : Object(l)
{
}

void Vial::init()
{
			x = 0.f;
			y = 0.f;
			z = -40.f;
			animationTime = 500;
			timePrev = NULL;
			scale = 0;
			state = 0;//grow,idle,shrink
			toDelete = false;
			yStart = 0;
			t = 0;
			timeToLive = 3000;
			isMalus = false;
			//timeToLive = 300000000000000;
}

void Vial::disappear()
{
			if (state != 2) {
						state = 2;//inizia la fase di shrink
						timePrev = glutGet(GLUT_ELAPSED_TIME);
			}
}

void Vial::render()
{
			if(timePrev == NULL)
						timePrev = glutGet(GLUT_ELAPSED_TIME);

			//l'ampolla appena viene creata ingrandisce, poi scompare rimpicciolendosi
			if (state == 0)//grow
						grow();
			if (state == 2)
						shrink();

			glClear(GL_DEPTH_BUFFER_BIT);
			glPushMatrix();
			glTranslatef(x, y, z);
			Object::render_all(scale);
			glPopMatrix();

			doMotion();
}

void Vial::doMotion()
{
			//z += game->getTimeFrame() * game->gameSpeed * 0.3f;// le ampolle vanno pi� lente
			//if (z > getBoundingBox().back()->x)
			//{
			//			toDelete = true;// � fuori dallo schermo
			//}
			int time = glutGet(GLUT_ELAPSED_TIME);
			int delta = time - timePrev;
			if (delta >= timeToLive && state != 2)
						disappear();// scompare dopo un po

			t += game->getTimeFrame() * game->gameSpeed * 0.007;
			if (t >= 360)
						t = t - 360;
			y = yStart + 6 * sin(t);
}

void Vial::spawn() {
			z = z + rand() % 20 - 10;
			x = rand() % 15 + 5;
			if (rand() > RAND_MAX/2) {
						x = -x;
			}
			y = rand() % 25 - 15;
			yStart = y;
}

bool Vial::chkRayCast()
{
			if (state <= 1 && mouseIsPressed)
						return Utils::chkRayCastCollision(x,y,z,2);

			return false;
}

void Vial::shrink() {
			int time = glutGet(GLUT_ELAPSED_TIME);
			int delta = time - timePrev;
			scale = 1 - (static_cast<float>(delta) / animationTime);
			if (delta >= animationTime) {
						state = 3;
						toDelete = true;
			}
}

void Vial::grow() {
			int time = glutGet(GLUT_ELAPSED_TIME);
			int delta = time - timePrev;
			scale = static_cast<float>(delta) / animationTime;
			if (delta >= animationTime) {
						state = 1;
			}
}