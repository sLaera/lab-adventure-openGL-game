#pragma once
#include <string>
#include "../Classes/Object.h"

class Suzanne : public Object
{
public:
			float angle = 0.f;
			GLint prev_time = 0.0;

public:
			Suzanne(Loader* l, int nodeIndex);
			Suzanne(Loader* l);
			void render(int externalParam,float scale = 1.0);
			virtual void init() override;
};

