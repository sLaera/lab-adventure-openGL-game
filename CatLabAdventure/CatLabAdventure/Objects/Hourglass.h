#pragma once
#include <string>
#include "../Classes/Object.h"
#include <list>
class Hourglass : public Object
{
private:

public:
	bool isOutside = false;

public:
	Hourglass(Loader* l, int nodeIndex);
	Hourglass(Loader* l);
	void render();
	virtual void init() override;
	bool Hourglass::chkCollision(Object* o);
	/**
	* Sposta la clessidra all'inizio del corridoio in una posizione random
	**/
	void spawn();

private:
	void doMotion();

};