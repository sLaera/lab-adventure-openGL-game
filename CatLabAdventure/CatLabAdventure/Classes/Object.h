#pragma once

#include "Loader.h"
#include <vector>

class Object
{
private:
			Loader* l;
			const struct aiNode* nd;

public:
			float x = 0.f, y = 0.f, z = 0.f;

public:
			Object(Loader* l, int nodeIndex);
			Object(Loader* l);

			virtual void init() {}
			/**
			Visualizza l'elemento all'interno della scena
			*/
			void render_all(float scale = 1.0) const;
			void render_node(int nodeIndex, float scale = 1.0) const;
			std::vector<aiVector3D*> getBoundingBox();

			bool chkCollision(Object* o);
			void imguiCoordinates(std::string name);
			static void imguiCoordinates(float* x, float* y, float* z, std::string name);

		private:
			/*
			Render di tutti gli elementi di un file obj
			*/
			static void recursive_render(const struct aiScene* sc, const struct aiNode* nd, float scale, std::map<std::string, GLuint*> &textureIdMap);
			const aiNode* getRootNode() const;
			const aiNode* getNode(int nodeIndex) const;
};

