#pragma once
#include "../Classes/Object.h"

class Pavimento : public Object
{
private:
			bool isMooving = true;
public:
			float lenght;
			float zRestart = 0;

public:
			Pavimento(Loader* l, int nodeIndex);
			Pavimento(Loader* l);
			void render();
			virtual void init() override;
			void setStartZ(float z);
			void setReStartZ(float zRestart);
			void stop();

private:
			void doMotion();
};

