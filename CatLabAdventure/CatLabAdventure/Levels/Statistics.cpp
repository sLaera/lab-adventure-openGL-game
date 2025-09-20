#include "Statistics.h"
#include "../Classes/utils.h"
#include "../Game/CatLabGame.h"
#include "../imgui/imgui.h"

extern int mouseX;
extern int mouseY;
extern bool mouseIsPressed;

extern CatLabgame* game;
Statistics::Statistics()
{
}

void Statistics::init()
{
	statsList =  Utils::readStats();
	openImgui = game->showImguiWindow;
}


float rectX = -97, rectY = -93;
float rectH = 10, rectW = 20;
float indX = 5.5, indY = 3.2;
float textX = -95, textY = 98;

void drawRect(float w, float h, float rectX, float rectY,  float r, float g, float b) {
	glPushMatrix();
	glTranslatef(rectX, rectY, 0);
	glBegin(GL_QUADS);   
	glColor3f(r/255.f,g/255.f,b/255.f);
	glVertex2f(0, 0);
	glVertex2f(0, h);
	glVertex2f(w, h);
	glVertex2f(w, 0);
	glEnd();
	glPopMatrix();
}

bool compareStats(const Stats& a, const Stats& b) {
	return a.time < b.time;
}

void Statistics::render()
{
			glClearColor(146.f / 255.f, 175.f / 255.f, 215.f / 255.f, 1);
	glDisable(GL_LIGHTING);
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluLookAt(0, 0, 1, 0, 0, 0, 0, 1, 0);
	gluOrtho2D(-100,100,-100,100);
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	//drawRect(200, 200, -100, -100, 146.f, 175.f, 215.f);

	//===================stats==================
	int i = 0;

	int y = textY - 14 * statsList.size();
	for each (Stats s in statsList)
	{
		i++;

		long milli;
		milli = s.time;

		long min = milli / 60000;
		milli = milli - 60000 * min;

		//1000 milliseconds in a second
		long sec = milli / 1000;
		milli = milli - 1000 * sec;

		statsList.sort(compareStats);

		Utils::text(textX, y, 
			std::to_string(statsList.size() - i + 1) + ".   " +
			"    Gatti colpiti: " + std::to_string(s.nCats) + 
			"    Clessidre prese: " + std::to_string(s.nHGlass)+ 
			"    Ampolle prese: " + std::to_string(s.nVials)+
			"    Tempo di sopravvivenza: " + (min >= 10 ? std::to_string(min) : "0" + std::to_string(min)) + ":" + (sec >= 10 ? std::to_string(sec) : "0" + std::to_string(sec)) + ":" + (milli >= 10 ? std::to_string(milli) : "0" + std::to_string(milli) + ":")
		);


		/*glColor3f(0.1f, 0.1f, 0.1f);
		glPushMatrix();
		glRasterPos2f(textX, y);
		Utils::text(textX, y, std::to_string(i) + ".    ");
		Utils::text(textX, y, "    Gatti colpiti: " + std::to_string(s.nCats), true);
		Utils::text(textX, y, "    Clessidre prese: " + std::to_string(s.nHGlass), true);
		Utils::text(textX, y, "    Gatti colpiti: " + std::to_string(s.nCats), true);

		long milli;
		milli = s.time;

		long min = milli / 60000;
		milli = milli - 60000 * min;

		//1000 milliseconds in a second
		long sec = milli / 1000;
		milli = milli - 1000 * sec;
		Utils::text(textX, y, "Tempo: " + std::to_string(s.nCats), true);

		glPopMatrix();*/

		y += 14;
	}
	//=========================================

	//====================uscita===================
	drawRect(rectW, rectH, rectX, rectY, 67.f, 240.f, 102.f);
	Utils::text(rectX + indX, rectY + indY, "Indietro");

	if (mouseIsPressed && Utils::chkRayCastCollision(rectX, rectY, 0, rectX + rectW, rectY + rectH, rectX, rectY))
		game->lvl = start;
	//===========================================

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();

	glEnable(GL_LIGHTING);

	if (openImgui) {
		ImGui::Begin("Stats", &openImgui);
		ImGui::SliderFloat("rectx", &rectX, -100.f, 100);
		ImGui::SliderFloat("recty", &rectY, -100.f, 100);
		ImGui::SliderFloat("rectW", &rectW, -100.f, 100);
		ImGui::SliderFloat("rectH", &rectH, -100.f, 100);
		ImGui::SliderFloat("indietrox", &indX, -10.f, 10);
		ImGui::SliderFloat("indietroy", &indY, -10.f, 10);
		ImGui::SliderFloat("textx", &textX, -10.f, 10);
		ImGui::SliderFloat("texty", &textY, -10.f, 10);
		ImGui::End();
	}

}
