#pragma once

#include "Game.h"
#include <assimp.h>
#include <irrKlang.h>
static class Framework {
private:
			static const int FPS = 60;

public:
			/**
			Funzione di avvio del framework
			*/
			static void start(char* windowName,
						aiLogStream stream,
						float* LightAmbient,
						float* LightDiffuse,
						float* LightPosition,
						int argc,
						char** argv, 
						irrklang::ISoundEngine* SoundEngine);

			

private:
			static void idle();

			static void display(void);

			static void reshape(int width, int height);
			static void keyboard(unsigned char key, int x, int y);
			static void keyboardUp(unsigned char key, int x, int y);
			static void tiemrFunction(int value);
			static void mouseFunction(int button, int state, int x, int y);

			static void passiveMotion(int x, int y);

			static int InitGL(float* LightAmbient, float* LightDiffuse, float* LightPosition);
};