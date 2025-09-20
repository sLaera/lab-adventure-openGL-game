#pragma once
#include <string>
#include "../Classes/Object.h"
#include <list>
class Menu : public Object
{
private:
	float lu;
	float al;

public:
	Menu(Loader* l, int nodeIndex);
	Menu(Loader* l);
	void render();
	virtual void init() override;
	bool chkClick(float offset = 0.5);

};