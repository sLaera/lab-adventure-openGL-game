#pragma once
#include "../Classes/Loader.h"
#include "../Classes/Object.h"
class Vial : public Object
{
private:
			int timePrev = NULL;
			int animationTime = 0;
			int state = 0;
			float scale = 0;
			float yStart = 0;
			float t = 0;
			float timeToLive = 0;

public:
			bool toDelete = false;
			float a = 1;
			bool isMalus = false;

public:
			Vial(Loader* l, int nodeIndex);
			Vial(Loader* l);
			void render();
			virtual void init() override;
			void disappear();
			void spawn();
			bool chkRayCast();

private:
			void grow();
			void shrink();
			void doMotion();

};

