#pragma once

//---Questa classe è pensata per contenere tutte le informazioni necessarie per mostrare un oggetto
#include "assimp.h"
#include "aiPostProcess.h"
#include "aiScene.h"
#include "GL/glut.h"
#include <IL/il.h>
#include <string.h>
#include <map>
#include <string>
#include "utils.h"

/**
Definisce un elemento visibile generato da un file obj
Effettua la load di tutti gli elementi necessari alla visualizzazione
*/
class Loader {
public:
			const struct aiScene* scene = NULL;
			struct aiVector3D scene_min, scene_max, scene_center;
			std::map<std::string, GLuint*> textureIdMap;

private:
			GLuint* textureIds;
			std::string basepath;
			std::string assetFileName;


public:
			Loader(std::string basepath, std::string assetFileName/*, GLfloat x = 0.0, GLfloat y = 0.0, GLfloat z = 0.0*/);


			~Loader();

			int load();

			void releaseImport();


protected:
			/*
			Lettura dei file necessari per la visualizzazione del file obj
			*/
			int loadasset();
};