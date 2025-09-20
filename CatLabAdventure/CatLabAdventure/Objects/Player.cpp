#include "Player.h"
#include "../Classes/Object.h"
#include "../Game/CatLabGame.h"
#include <GL/glut.h>

extern CatLabgame* game;
Player::Player(Loader* l, int nodeIndex) : Object(l, nodeIndex)
{
}

Player::Player(Loader* l) : Object(l)
{
}

void Player::init()
{
			x = 0.f;
			y = 0.f;
			z = 0.f;

			lives = 3;

			isReleased = false;
			nJump = 0;
			upSpeed = 0.f;
			currentSpeed = 0.f;
			runSpeed = 30;//constant
			jumpPower = 31;
			t = 0.f;
			r = 0.f;
			a = 0;
}

void Player::setObjectToCheckCollisions(std::list<Object*> objectsToCheckCollisions)
{
			this->objectsToCheckCollisions = objectsToCheckCollisions;
}

void Player::render()
{
	glPushMatrix();

	glPushMatrix();
	glTranslatef(x, y, z);
	//glRotatef(270, 0, 1, 0);
	glRotatef(r / 8, 0, 1, 0);
	glRotatef(y*3, 1, 0, 0);
	glTranslatef(0, 0, 2);
	Object::render_node(1, 0.7);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(x, y + a, z);
	glRotatef(r / 8, 0, 1, 0);
	glRotatef(y * 3, 1, 0, 0);
	glRotatef(r, 0, 0, 1);
	glTranslatef(0, 0, 2);
	Object::render_node(0, 0.68);
	glPopMatrix();

	glPopMatrix();

	doMotion();

}


void Player::doMotion()
{
	//animazione
	t += game->getTimeFrame() * game->gameSpeed * 0.05;
	if (t >= 360)
		t = t - 360;
	r = 90* sin(t);

	if (game->keyStates['d'])
	{
		currentSpeed = runSpeed;
	}
	else if (game->keyStates['a'])
	{
		currentSpeed = -runSpeed;
	}
	else
	{
		currentSpeed = 0.f;
	}

	x += currentSpeed * game->getTimeFrame();
	if (x >= 18)
		x = 18;
	if (x <= -18)
		x = -18;

	//=========gravit�===============
	upSpeed += game->gravity * game->getTimeFrame();
	y += upSpeed * game->getTimeFrame();

	Object* objCollision = checkCollisions();
	//todo: trovare x,y,z verso dove traportare il player dopo la collisione
	if (y <= 0.0)
	{
		nJump = 0;
		upSpeed = 0.f;
		y = 0.f;
	}

	if (nJump == 1 && !game->keyStates['w'])
	{
		isReleased = true;
	}

	if (game->keyStates['w'] && y > 0 && nJump == 1 && isReleased)
	{
		upSpeed = jumpPower - 5;
		nJump++;
		isReleased = false;
	}

	if (game->keyStates['w'] && y <= 0)
	{
		upSpeed = jumpPower;
		nJump++;
	}
}

/**
Controlla se ci sono collisioni con una lista di oggetti restituisce l'oggetto con cui si � colliso oppure null
**/
Object* Player::checkCollisions()
{
			for (auto const& o : objectsToCheckCollisions)
			{
						if (chkCollision(o)) {
									return o;//ritornare una matrice con x,y,z della collisione
						}
			}
			return nullptr;
}


