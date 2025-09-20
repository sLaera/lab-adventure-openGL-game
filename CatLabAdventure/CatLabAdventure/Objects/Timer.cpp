#include "Timer.h"
#include "../Game/CatLabGame.h"
#include "../Classes/Object.h"
#include <cmath>

extern CatLabgame* game;
Timer::Timer()
{
}

void Timer::init()
{
			x = 0.f;
			y = 14.976;
			startTime = 0.f;
			currentTime = 0.f;
			isTimeOut = false;
}

void Timer::output(float x, float y, std::string str)
{
			int len, i;
			glDisable(GL_LIGHTING);
			glPushMatrix();
			glColor3f(0,0,0);
			glRasterPos2f(x, y);
			len = str.length();
			for (i = 0; i < len; i++) {
						glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, str[i]);
			}
			glColor3f(0, 0, 0);
			glPopMatrix();
			glEnable(GL_LIGHTING);
}

void Timer::render()
{
			currentTime -= game->getTimeFrame()*1000;
			if (currentTime <= 0) {
						isTimeOut = true;
			}

			long milli;
			milli = currentTime;
			
			long min = milli / 60000;
			milli = milli - 60000 * min;

			//1000 milliseconds in a second
			long sec = milli / 1000;
			milli = milli - 1000 * sec;

			output(x-0.5f,y, min >= 10 ? std::to_string(min) : "0" + std::to_string(min));
			output(x+0.5f, y, sec >= 10 ? std::to_string(sec) : "0" + std::to_string(sec));
			//output(x + 1, y, milli >= 10 ? std::to_string(milli) : "0" + std::to_string(milli));

}

void Timer::setStartTime(int t)
{
			startTime = t;
			currentTime = t;
}