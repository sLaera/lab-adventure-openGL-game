#include "Suzanne.h"
#include "../Classes/Object.h"

Suzanne::Suzanne(Loader* l, int nodeIndex) : Object(l, nodeIndex)
{
}

Suzanne::Suzanne(Loader* l) : Object(l)
{
}

void Suzanne::init()
{
			angle = 0.f;
			prev_time = 0.f;
}
void Suzanne::render(int externalParam, float scale) {
			if (externalParam == 0)
			{
						glPushMatrix();
						glTranslatef(2.f,0.f,0.f);
						glRotatef(angle, 0.f, 1.f, 0.f);
						glTranslatef(-100.f, 0.f, 0.f);
						Object::render_all(scale);
						glPopMatrix();
			}else if(externalParam == 1)
			{
						glPushMatrix();
						glTranslatef(0.f, 2.f, 0.f);
						glRotatef(angle, 0.f, 1.f, 0.f);
						Object::render_node(0,scale);//---Variante di render
						glPopMatrix();

						glPushMatrix();
						glTranslatef(0.f, 2.f, 0.f);
						Object::render_node(1, scale);//---Variante di render
						glPopMatrix();
			}else
			{
						glPushMatrix();
						glTranslatef(-8.f, 0.f, 0.f);
						glRotatef(angle, 0.f, 1.f, 0.f);
						Object::render_all(scale);//---Variante di render
						glPopMatrix();
			}


			GLint time = glutGet(GLUT_ELAPSED_TIME);
			angle += 0.05f * (time - prev_time);
			prev_time = time;

}

