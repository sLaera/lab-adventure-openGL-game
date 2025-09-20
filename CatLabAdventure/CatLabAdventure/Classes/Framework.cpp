#include <assimp.h>
#include "assimp.h"
#include "aiPostProcess.h"
#include "aiScene.h"

#include "GL/glut.h"
#include <IL/il.h>

#include <windows.h>

//to map image filenames to textureIds
#include <string.h>
#include <map>
#include "LevelManager.h"
#include "utils.h"
#include <list>
#include "../Game/CatLabGame.h"
#include "Framework.h"
#include "../imgui/imgui.h"
#include "../imgui/imgui_impl_glut.h"
#include "../imgui/imgui_impl_opengl2.h"
#include <irrKlang.h>

#define TRUE                1
#define FALSE               0

extern CatLabgame* game;
extern irrklang::ISoundEngine* SoundEngine;
void Framework::start(char* windowName, aiLogStream stream, float* LightAmbient, float* LightDiffuse, float* LightPosition, int argc, char** argv, irrklang::ISoundEngine* SoundEngine) {
			Utils::initWindow("the Cat Lab Game", argc, argv);

			HWND win_handle = FindWindow(0, L"the Cat Lab Game");
			if (!win_handle)
			{
						printf("!!! Failed FindWindow\n");
						return ;
			}

			SetWindowLong(win_handle, GWL_STYLE, (GetWindowLong(win_handle, GWL_STYLE) | WS_MAXIMIZE));
			ShowWindowAsync(win_handle, SW_SHOWMAXIMIZED);

			//=====imgui======
			ImGui::CreateContext();
			ImGui::StyleColorsDark();
			ImGui_ImplGLUT_Init();
			ImGui_ImplOpenGL2_Init();
			ImGui_ImplGLUT_InstallFuncs();
			//===================

			glutDisplayFunc(display);
			glutReshapeFunc(reshape);
			glutIdleFunc(idle);
			glutKeyboardFunc(keyboard);
			glutKeyboardUpFunc(keyboardUp);
			glutTimerFunc(0, tiemrFunction, 0);
			glutMouseFunc(mouseFunction);
			glutPassiveMotionFunc(passiveMotion);

			// get a handle to the predefined STDOUT log stream and attach
			// it to the logging system. It will be active for all further
			// calls to aiImportFile(Ex) and aiApplyPostProcessing.

			stream = aiGetPredefinedLogStream(aiDefaultLogStream_STDOUT, NULL);
			aiAttachLogStream(&stream);

			// ... exactly the same, but this stream will now write the
			// log file to assimp_log.txt
			stream = aiGetPredefinedLogStream(aiDefaultLogStream_FILE, "assimp_log.txt");
			aiAttachLogStream(&stream);

			//============INIT DEL GAME========================
			game->SoundEngine = SoundEngine;
			game->init();
			InitGL(LightAmbient, LightDiffuse, LightPosition);
			//=================================================

			glutMainLoop();

			game->release();

			// We added a log stream to the library, it's our job to disable it
			// again. This will definitely release the last resources allocated
			// by Assimp.
			aiDetachAllLogStreams();

			SoundEngine->drop();

			//=====imgui======
			ImGui_ImplOpenGL2_Shutdown();
			ImGui_ImplGLUT_Shutdown();
			ImGui::DestroyContext();
}

void Framework::idle() {
			//La gestione dei movimenti viene fatta nei render delle varie classi, quindi aggiorna periodicamente i frame
			
}

void Framework::display(void)
{
			float tmp;

			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

			//==========imgui==========
			ImGui_ImplOpenGL2_NewFrame();
			ImGui_ImplGLUT_NewFrame();
			//=========================

			glMatrixMode(GL_MODELVIEW);
			glLoadIdentity();
			gluLookAt(0.f, 0.f, 3.f, 0.f, 0.f, -5.f, 0.f, 1.f, 0.f);

			game->render();

			//==========imgui==========
			ImGui::Render();
			ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
			//=========================

			glutSwapBuffers();
			glutPostRedisplay();
}

void Framework::reshape(int width, int height)
{
			const double aspectRatio = (float)width / height, fieldOfView = 35.0;

			glMatrixMode(GL_PROJECTION);
			glLoadIdentity();
			gluPerspective(fieldOfView, aspectRatio,
						1.0, 1000.0);  // Znear and Zfar 
			glViewport(0, 0, width, height);
			//==========imgui==========
			ImGui_ImplGLUT_ReshapeFunc(width, height);
}

void Framework::keyboard(unsigned char key, int x, int y)
{
			game->keyboard(key,x,y);
			//==========imgui==========
			ImGui_ImplGLUT_KeyboardFunc(key, x, y);
}

void Framework::keyboardUp(unsigned char key, int x, int y)
{
			game->keyboardUp(key,x,y);

			//==========imgui==========
			ImGui_ImplGLUT_KeyboardUpFunc(key, x, y);
}

void Framework::tiemrFunction(int value)
{
			// Chiamare la funzione glutPostRedisplay per richiedere il ridisegno della finestra
			//glutPostRedisplay();

			// Impostare un timer per chiamare di nuovo questa funzione dopo un intervallo di tempo specifico
			//lutTimerFunc(1000 / FPS, tiemrFunction, 0);
}

void Framework::mouseFunction(int button, int state, int x, int y)
{
			game->mouse(button, state, x, y);
			ImGui_ImplGLUT_MouseFunc(button, state, x, y);
}

void Framework::passiveMotion(int x, int y)
{
			game->mouse(3, 3, x, y);
}


int Framework::InitGL(float* LightAmbient, float* LightDiffuse, float* LightPosition)					 // All Setup For OpenGL goes here
{
			glEnable(GL_TEXTURE_2D);
			glShadeModel(GL_SMOOTH);		 // Enables Smooth Shading
			glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
			glClearDepth(1.0f);				// Depth Buffer Setup
			glEnable(GL_DEPTH_TEST);		// Enables Depth Testing
			glDepthFunc(GL_LEQUAL);			// The Type Of Depth Test To Do
			glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);	// Really Nice Perspective Calculation

			glEnable(GL_STENCIL_TEST);

			glEnable(GL_LIGHTING);
			glEnable(GL_LIGHT0);    // Uses default lighting parameters
			glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
			glEnable(GL_NORMALIZE);

			glLightfv(GL_LIGHT1, GL_AMBIENT, LightAmbient);
			glLightfv(GL_LIGHT1, GL_DIFFUSE, LightDiffuse);
			glLightfv(GL_LIGHT1, GL_POSITION, LightPosition);
			glEnable(GL_LIGHT1);

			glColorMaterial(GL_FRONT_AND_BACK, GL_DIFFUSE);

			return TRUE;					// Initialization Went OK
}