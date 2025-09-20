#pragma once
#include "../Classes/Object.h"

class Life : public Object
{
private:
	float lu;
	float al;

public:
	Life(Loader* l, int nodeIndex);
	Life(Loader* l);
	void render();
	virtual void init() override;
	bool chkClick();

};
