#pragma once
#include <string>
#include "../Classes/Object.h"

class RectangleOBJ : public Object
{
private:
			std::list<Object> ObjectsToCheckCollisions;

public:
			RectangleOBJ(Loader* l, int nodeIndex);
			RectangleOBJ(Loader* l);
			void render();
			virtual void init() override;
			

private:
			
			
};

