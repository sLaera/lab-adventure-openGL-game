#include "Game/CatLabGame.h"
#include "Classes/Framework.h"

#include <irrKlang.h>

CatLabgame* game;


int mouseX = 0;
int mouseY = 0;
bool mouseIsPressed = false;
bool mouseIsPressedPrev = false;

int main(int argc, char** argv) {

			irrklang::ISoundEngine* SoundEngine = irrklang::createIrrKlangDevice();

			GLfloat LightAmbient[] = { 0.5f, 0.5f, 0.5f, 1.0f };
			GLfloat LightDiffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
			GLfloat LightPosition[] = { 0.0f, 0.0f, 15.0f, 1.0f };

			struct aiLogStream stream = aiLogStream();
			game = new CatLabgame();

			Framework::start("the Cat Lab Game", stream, LightAmbient, LightDiffuse, LightPosition, argc, argv, SoundEngine);

}