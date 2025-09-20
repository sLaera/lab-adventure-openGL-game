#pragma once

#include "assimp.h"
#include "aiPostProcess.h"
#include "aiScene.h"

#include "GL/glut.h"
#include <IL/il.h>

//to map image filenames to textureIds
#include <string.h>
#include <map>
#include <list>

class Utils {
public:
			static void get_bounding_box(struct aiVector3D* min, struct aiVector3D* max, const struct aiScene* scene);

			static void get_bounding_box_for_node(const struct aiNode* nd,
						struct aiVector3D* min,
						struct aiVector3D* max,
						struct aiMatrix4x4* trafo,
						const struct aiScene* scene
			);

			static void apply_material(const struct aiMaterial* mtl, std::map<std::string, GLuint*> &textureIdMap);

			static void color4_to_float4(const struct aiColor4D* c, float f[4]);

			// ----------------------------------------------------------------------------

			static void set_float4(float f[4], float a, float b, float c, float d);

			static void Color4f(const struct aiColor4D* color);

			static int LoadGLTextures(const aiScene* scene, std::map<std::string, GLuint*> &textureIdMap, GLuint* textureIds, std::string basepath);

			static void initWindow(std::string windowName, int argc, char** argv);

			/*
			Langia un raggio in base alla posizione del mouse e controlla la collisione con un cerchio alla z prefissata
			*/
			static bool chkRayCastCollision(float x, float y, float z, float radius);

			static bool chkRayCastCollision(float x, float y, float z, float maxX, float maxY, float minX, float minY);

			static bool saveStats(struct Stats stats);

			static std::list<Stats> readStats();

			static void text(float x, float y, std::string str, bool noTransazioni = false);
};

