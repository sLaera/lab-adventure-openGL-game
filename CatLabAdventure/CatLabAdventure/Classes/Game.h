#pragma once

#include "LevelManager.h"
#include "Loader.h"
#include <irrKlang.h>

/**
Visualizza le scene e gesstisce le variabili globali del gioco, può esistere un solo gioco nel programma
*/
class Game {
private:
			int lastFrameTime = 0;
			int delta;

public:
			std::map<std::string, Loader*> assetList;
			bool keyStates[256];
			irrklang::ISoundEngine* SoundEngine;
			

public:
			explicit Game(const std::map<std::string, Loader*> &assetList);
			virtual ~Game() = default;

			virtual void init();

			virtual void render();

			/**
			* release di tutte le scene
			*/
			virtual void release();
			void keyboard(unsigned char key, int x, int y);
			void keyboardUp(unsigned char key, int x, int y);
			void mouse(int button, int state, int x, int y);


			/**
			 * \brief ritorna il numero di secondi necessari a visualizzare un frame
			 */
			float getTimeFrame() const;
};