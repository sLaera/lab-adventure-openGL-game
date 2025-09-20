#pragma once
#include <string>
#include "../Classes/Object.h"
#include <list>

class Player : public Object
{
private:
			float currentSpeed = 0;
			float upSpeed = 0;
			float jumpPower = 0;
			int nJump = 0;
			bool isReleased = false;
			std::list<Object*> objectsToCheckCollisions;
			float t;
			float r;

public:
			int lives = 0;
			float runSpeed = 0;
			float a;

public:
			Player(Loader* l, int nodeIndex);
			Player(Loader* l);
			void render();
			virtual void init() override;
			void setObjectToCheckCollisions(std::list<Object*> objectsToCheckCollisions);
			Object* checkCollisions();

private:
			void doMotion();
			
};

