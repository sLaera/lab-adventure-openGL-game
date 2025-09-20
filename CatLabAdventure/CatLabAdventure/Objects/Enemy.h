#pragma once
#include <string>
#include "../Classes/Object.h"
#include <list>
class Enemy : public Object
{
private:

public:
			bool isOutside = false;

public:
			Enemy(Loader* l, int nodeIndex);
			Enemy(Loader* l);
			void render();
			virtual void init() override;
			bool Enemy::chkCollision(Object* o);
			/**
			* Sposta il nemico all'inizio del corridoio in una posizione random
			**/
			void spawn();

private:
			void doMotion();

};

