#include "Game.h"
#include <irrKlang.h>
extern int mouseX;
extern int mouseY;
extern bool mouseIsPressed;
extern bool mouseIsPressedPrev;

Game::Game(const std::map<std::string, Loader*>& assetList) {
			this->assetList = assetList;
			for (bool& keyState : keyStates)
			{
						keyState = false;
			}

			lastFrameTime = 0;
}

void Game::init()
{
			//carico tutti gli asset
			for (auto const& x : assetList)
			{
						if (!x.second->load())
						{
									printf("Error Loading asset %s \n", x.first.c_str());
									return;
						}
			}

			//----pulisco gli eventi da tastiera
			for (bool& keyState : keyStates)
			{
						keyState = false;
			}

			lastFrameTime = 0;
}

void Game::render()
{
			if (lastFrameTime == 0)
						lastFrameTime = glutGet(GLUT_ELAPSED_TIME);
			const int currentFrameTime = glutGet(GLUT_ELAPSED_TIME);
			delta = currentFrameTime - lastFrameTime;
			lastFrameTime = currentFrameTime;
}

float Game::getTimeFrame() const
{
			return static_cast<float>(delta)/1000.f;
}

void Game::release()
{
			for (auto const& x : assetList)
			{
						x.second->releaseImport();
			}
}

void Game::keyboard(unsigned char key, int x, int y)
{
			keyStates[key] = true;
}

void Game::keyboardUp(unsigned char key, int x, int y)
{
			keyStates[key] = false;
}

void Game::mouse(int button, int state, int x, int y)
{
	mouseIsPressedPrev = mouseIsPressed;
	mouseIsPressed = false;
	mouseX = x;
	mouseY = y;
	switch (button) {
	case GLUT_LEFT_BUTTON:
		if (state == GLUT_DOWN) {
			//printf("\n %d,%d", x, y);
			mouseIsPressed = true;
		}
		break;
	default:
		break;
	}
}
