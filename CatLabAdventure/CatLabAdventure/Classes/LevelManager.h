#pragma once

#include <assimp.h>
#include "assimp.h"
#include "aiPostProcess.h"
#include "aiScene.h"

#include "GL/glut.h"
/**
* un livello è composta da vari oggetti e visualizza e definisce le interazioni tra essi
*/
class LevelManager {
public:

			virtual void init() {}

			virtual void render() {}

			/**
			* returna il livello da cambiare solo se si determina una determinata condizione interna.
			* prima di cambiare deve richiamare release
			* Viene eseguita ad ogni rerender per effettuare il passaggio di level
			* se non bisogna passare al level successivo ritorna un puntatore nullo
			* 
			* @return next level
			*/
			/*virtual LevelManager* isChanging() {
						return nullptr;
			};*/

private:
};