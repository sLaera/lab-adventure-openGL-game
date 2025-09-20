#pragma once
#include <string>
#include "../Classes/Object.h"
#include <list>

class Gameover : public Object
{
private:
	float l;
	float a;

public:
	Gameover(Loader* l, int nodeIndex);
	Gameover(Loader* l);
	void render();
	virtual void init() override;
};