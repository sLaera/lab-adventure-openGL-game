#pragma once

#include "../Classes/Object.h"

class Timer
{

public:
			Timer();
			void render();
			void init();
			int startTime;
			int currentTime;
			bool isTimeOut;
			float x, y;


private:
			void output(float x, float y, std::string str);

public:
			void setStartTime(int  t);


};
