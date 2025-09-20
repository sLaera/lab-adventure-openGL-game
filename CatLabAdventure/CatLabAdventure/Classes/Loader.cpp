//---Questa classe è pensata per contenere tutte le informazioni necessarie per mostrare un oggetto
#include "Loader.h"
#include "assimp.h"
#include "aiPostProcess.h"
#include "aiScene.h"
#include "GL/glut.h"
#include <IL/il.h>
#include <string.h>
#include <map>
#include <string>
#include "utils.h"

Loader::Loader(std::string basepath, std::string assetFileName/*, GLfloat x = 0.0, GLfloat y = 0.0, GLfloat z = 0.0*/) {
			this->assetFileName = assetFileName;
			this->basepath = basepath;
			//this->x = x;
			//this->y = y;
			//this->z;

}

Loader::~Loader() {
			//aiReleaseImport(scene);
}

int Loader::load() {
			if (!loadasset()) {
						printf("Loading asset Error");
						return 0;
			}

			if (!Utils::LoadGLTextures(scene, textureIdMap, textureIds, basepath))
			{
						printf("Loading texture Error");
						return 0;
			}

			return 1;
}


void Loader::releaseImport() {
			aiReleaseImport(scene);
}

int Loader::loadasset()
{
			const std::string path = basepath + "\\" + assetFileName;
			scene = aiImportFile(path.c_str(), aiProcessPreset_TargetRealtime_Quality);

			if (scene) {
						Utils::get_bounding_box(&scene_min, &scene_max, scene);
						scene_center.x = (scene_min.x + scene_max.x) / 2.0f;
						scene_center.y = (scene_min.y + scene_max.y) / 2.0f;
						scene_center.z = (scene_min.z + scene_max.z) / 2.0f;
						return 1;
			}
			return 0;
}
