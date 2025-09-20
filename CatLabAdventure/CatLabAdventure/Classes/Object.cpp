#include "Object.h"
#include "assimp.h"
#include "aiPostProcess.h"
#include "aiScene.h"
#include "GL/glut.h"
#include <IL/il.h>
#include <string.h>
#include <map>
#include <string>
#include "utils.h"
#include "../imgui/imgui.h"

Object::Object(Loader* l, int nodeIndex) {
			this->l = l;
			this->nd = l->scene->mRootNode->mChildren[nodeIndex];

			x = 0.f;
			y = 0.f;
			z = 0.f;
}

Object::Object(Loader* l) {
			this->l = l;
			this->nd = l->scene->mRootNode;

			x = 0.f;
			y = 0.f;
			z = 0.f;
}

void Object::render_all(float scale) const
{
			recursive_render(l->scene, nd, scale, l->textureIdMap);
}

void Object::render_node(int nodeIndex,float scale) const
{
			recursive_render(l->scene, nd->mChildren[nodeIndex], scale, l->textureIdMap);
}

/*
[min, max]
*/
std::vector<aiVector3D*> Object::getBoundingBox()
{
			std::vector<aiVector3D*> ret;
			struct aiVector3D* min = new aiVector3D();
			struct aiVector3D* max = new aiVector3D();
			struct aiMatrix4x4 trafo;
			aiIdentityMatrix4(&trafo);

			min->x = min->y = min->z = 1e10f;
			max->x = max->y = max->z = -1e10f;
			Utils::get_bounding_box_for_node(nd, min, max, &trafo, l->scene);
			ret.push_back(min);
			ret.push_back(max);
			return ret;
}

void Object::recursive_render(const struct aiScene* sc, const struct aiNode* nd, const float scale, std::map<std::string, GLuint*> &textureIdMap)
{
			unsigned int i;
			unsigned int n = 0, t;
			struct aiMatrix4x4 m = nd->mTransformation;

			//printf("Node name: %s\n", nd->mName.data);

			m.Scaling(aiVector3D(scale, scale, scale), m);

			// update transform
			m.Transpose();
			glPushMatrix();
			glMultMatrixf((float*)&m);

			// draw all meshes assigned to this node
			for (; n < nd->mNumMeshes; ++n)
			{
						const struct aiMesh* mesh = sc->mMeshes[nd->mMeshes[n]];

						///
						//printf("Drawing MESH with this name: %s\n", mesh->mName.data);

						Utils::apply_material(sc->mMaterials[mesh->mMaterialIndex], textureIdMap);


						if (mesh->HasTextureCoords(0))
									glEnable(GL_TEXTURE_2D);
						else
									glDisable(GL_TEXTURE_2D);
						if (mesh->mNormals == NULL)
						{
									glDisable(GL_LIGHTING);
						}
						else
						{
									glEnable(GL_LIGHTING);
						}

						if (mesh->mColors[0] != NULL)
						{
									glEnable(GL_COLOR_MATERIAL);
						}
						else
						{
									glDisable(GL_COLOR_MATERIAL);
						}



						for (t = 0; t < mesh->mNumFaces; ++t) {
									const struct aiFace* face = &mesh->mFaces[t];
									GLenum face_mode;

									switch (face->mNumIndices)
									{
									case 1: face_mode = GL_POINTS; break;
									case 2: face_mode = GL_LINES; break;
									case 3: face_mode = GL_TRIANGLES; break;
									default: face_mode = GL_POLYGON; break;
									}

									glBegin(face_mode);

									for (i = 0; i < face->mNumIndices; i++)		// go through all vertices in face
									{
												int vertexIndex = face->mIndices[i];	// get group index for current index
												if (mesh->mColors[0] != NULL)
															Utils::Color4f(&mesh->mColors[0][vertexIndex]);
												if (mesh->mNormals != NULL)

															if (mesh->HasTextureCoords(0))		//HasTextureCoords(texture_coordinates_set)
															{
																		glTexCoord2f(mesh->mTextureCoords[0][vertexIndex].x, 1 - mesh->mTextureCoords[0][vertexIndex].y); //mTextureCoords[channel][vertex]
															}

												glNormal3fv(&mesh->mNormals[vertexIndex].x);
												glVertex3fv(&mesh->mVertices[vertexIndex].x);
									}

									glEnd();

						}

			}


			// draw all children
			for (n = 0; n < nd->mNumChildren; ++n)
			{
						//do animation on single element of object
						if (nd->mName.data) {

						}
						recursive_render(sc, nd->mChildren[n], scale, textureIdMap);
			}

			glPopMatrix();
}

const struct aiNode* Object::getRootNode() const
{
			return l->scene->mRootNode;
}

const struct aiNode* Object::getNode(int nodeIndex) const
{
			return l->scene->mRootNode->mChildren[nodeIndex];
}

/*
NON FUNZIONA
*/
bool Object::chkCollision(Object* o)
{
			struct aiVector3D* min;
			struct aiVector3D* max;
			struct aiVector3D* oMin;
			struct aiVector3D* oMax;
			struct aiMatrix4x4 trafo;
			aiIdentityMatrix4(&trafo);

			min->x = min->y = min->z = 1e10f;
			max->x = max->y = max->z = -1e10f;
			Utils::get_bounding_box_for_node(nd, min, max, &trafo, l->scene);

			oMin->x = oMin->y = oMin->z = 1e10f;
			oMax->x = oMax->y = oMax->z = -1e10f;
			Utils::get_bounding_box_for_node(o->nd, oMin, oMax, &trafo, o->l->scene);

			// collision x-axis?
			bool collisionX = max->x >= oMin->x &&
						oMax->x >= min->x;
			// collision y-axis?
			bool collisionY = max->y >= oMin->y &&
						oMax->y >= min->y;
			// collision z-axis?
			bool collisionZ = max->z >= oMin->z &&
						oMax->z >= min->z;
			// collision only if on both axes
			return collisionX && collisionY && collisionZ;
}

void Object::imguiCoordinates(std::string name)
{
			ImGui::SliderFloat((name + "X").c_str(), &x, -100.0f, 100.0f);
			ImGui::SliderFloat((name + "Y").c_str(), &y, -100.0f, 100.0f);
			ImGui::SliderFloat((name + "Z").c_str(), &z, -1000.0f, 1000.0f);
}

void Object::imguiCoordinates(float* x, float* y, float* z, std::string name)
{
			ImGui::SliderFloat((name + "X").c_str(), x, -100.0f, 100.0f);
			ImGui::SliderFloat((name + "Y").c_str(), y, -100.0f, 100.0f);
			ImGui::SliderFloat((name + "Z").c_str(), z, -1000.0f, 1000.0f);
}
