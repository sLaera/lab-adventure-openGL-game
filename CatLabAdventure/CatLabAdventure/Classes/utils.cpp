#include "assimp.h"
#include "aiPostProcess.h"
#include "aiScene.h"

#include "GL/glut.h"
#include <IL/il.h>

//to map image filenames to textureIds
#include <string.h>
#include <map>
#include <list>
#include "utils.h"
#include <fstream>

#include "../imgui/imgui.h"
#include "../imgui/imgui_impl_glut.h"
#include "../imgui/imgui_impl_opengl2.h"
#include "../Levels/Level1.h"
#include <iostream>
#include <sstream>
#include <direct.h>


#define aisgl_min(x,y) (x<y?x:y)
#define aisgl_max(x,y) (y>x?y:x)

extern int mouseX;
extern int mouseY;
extern bool mouseIsPressed;

void Utils::get_bounding_box(struct aiVector3D* min, struct aiVector3D* max, const struct aiScene* scene)
{
			struct aiMatrix4x4 trafo;
			aiIdentityMatrix4(&trafo);

			min->x = min->y = min->z = 1e10f;
			max->x = max->y = max->z = -1e10f;
			Utils::get_bounding_box_for_node(scene->mRootNode, min, max, &trafo, scene);
}

void Utils::get_bounding_box_for_node(const struct aiNode* nd,
			struct aiVector3D* min,
			struct aiVector3D* max,
			struct aiMatrix4x4* trafo,
			const struct aiScene* scene
) {
			struct aiMatrix4x4 prev;
			unsigned int n = 0, t;

			prev = *trafo;
			aiMultiplyMatrix4(trafo, &nd->mTransformation);

			for (; n < nd->mNumMeshes; ++n) {
						const struct aiMesh* mesh = scene->mMeshes[nd->mMeshes[n]];
						for (t = 0; t < mesh->mNumVertices; ++t) {

									struct aiVector3D tmp = mesh->mVertices[t];
									aiTransformVecByMatrix4(&tmp, trafo);

									min->x = aisgl_min(min->x, tmp.x);
									min->y = aisgl_min(min->y, tmp.y);
									min->z = aisgl_min(min->z, tmp.z);

									max->x = aisgl_max(max->x, tmp.x);
									max->y = aisgl_max(max->y, tmp.y);
									max->z = aisgl_max(max->z, tmp.z);
						}
			}

			for (n = 0; n < nd->mNumChildren; ++n) {
						get_bounding_box_for_node(nd->mChildren[n], min, max, trafo, scene);
			}
			*trafo = prev;
}

void Utils::apply_material(const struct aiMaterial* mtl, std::map<std::string, GLuint*> &textureIdMap)
{
			float c[4];

			GLenum fill_mode;
			int ret1, ret2;
			struct aiColor4D diffuse;
			struct aiColor4D specular;
			struct aiColor4D ambient;
			struct aiColor4D emission;
			float shininess, strength;
			int two_sided;
			int wireframe;
			int max;

			int texIndex = 0;
			aiString texPath;	//contains filename of texture
			glBindTexture(GL_TEXTURE_2D, 0);
			if (AI_SUCCESS == mtl->GetTexture(aiTextureType_DIFFUSE, texIndex, &texPath))
			{
						//bind texture
						unsigned int texId = *textureIdMap[texPath.data];
						glBindTexture(GL_TEXTURE_2D, texId);
			}

			set_float4(c, 0.8f, 0.8f, 0.8f, 1.0f);
			if (AI_SUCCESS == aiGetMaterialColor(mtl, AI_MATKEY_COLOR_DIFFUSE, &diffuse))
						color4_to_float4(&diffuse, c);
			glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, c);

			set_float4(c, 0.0f, 0.0f, 0.0f, 1.0f);
			if (AI_SUCCESS == aiGetMaterialColor(mtl, AI_MATKEY_COLOR_SPECULAR, &specular))
						color4_to_float4(&specular, c);
			glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, c);

			set_float4(c, 0.2f, 0.2f, 0.2f, 1.0f);
			if (AI_SUCCESS == aiGetMaterialColor(mtl, AI_MATKEY_COLOR_AMBIENT, &ambient))
						color4_to_float4(&ambient, c);
			glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, c);

			set_float4(c, 0.0f, 0.0f, 0.0f, 1.0f);
			if (AI_SUCCESS == aiGetMaterialColor(mtl, AI_MATKEY_COLOR_EMISSIVE, &emission))
						color4_to_float4(&emission, c);
			glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, c);

			max = 1;
			ret1 = aiGetMaterialFloatArray(mtl, AI_MATKEY_SHININESS, &shininess, (unsigned int*)&max);
			max = 1;
			ret2 = aiGetMaterialFloatArray(mtl, AI_MATKEY_SHININESS_STRENGTH, &strength, (unsigned int*)&max);
			if ((ret1 == AI_SUCCESS) && (ret2 == AI_SUCCESS))
						glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess * strength);
			else {
						glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 0.0f);
						set_float4(c, 0.0f, 0.0f, 0.0f, 0.0f);
						glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, c);
			}

			max = 1;
			if (AI_SUCCESS == aiGetMaterialIntegerArray(mtl, AI_MATKEY_ENABLE_WIREFRAME, &wireframe, (unsigned int*)&max))
						fill_mode = wireframe ? GL_LINE : GL_FILL;
			else
						fill_mode = GL_FILL;
			glPolygonMode(GL_FRONT_AND_BACK, fill_mode);

			max = 1;
			if ((AI_SUCCESS == aiGetMaterialIntegerArray(mtl, AI_MATKEY_TWOSIDED, &two_sided, (unsigned int*)&max)) && two_sided)
						glEnable(GL_CULL_FACE);
			else
						glDisable(GL_CULL_FACE);
}

void Utils::color4_to_float4(const struct aiColor4D* c, float f[4])
{
			f[0] = c->r;
			f[1] = c->g;
			f[2] = c->b;
			f[3] = c->a;
}

// ----------------------------------------------------------------------------

void Utils::set_float4(float f[4], float a, float b, float c, float d)
{
			f[0] = a;
			f[1] = b;
			f[2] = c;
			f[3] = d;
}

void Utils::Color4f(const struct aiColor4D* color)
{
			glColor4f(color->r, color->g, color->b, color->a);
}

int Utils::LoadGLTextures(const aiScene* scene, std::map<std::string, GLuint*> &textureIdMap, GLuint* textureIds, std::string basepath)
{
			ILboolean success;

			/* Before calling ilInit() version should be checked. */
			if (ilGetInteger(IL_VERSION_NUM) < IL_VERSION)
			{
						ILint test = ilGetInteger(IL_VERSION_NUM);
						/// wrong DevIL version ///
						std::string err_msg = "Wrong DevIL version. Old devil.dll in system32/SysWow64?";
						char* cErr_msg = (char*)err_msg.c_str();

						return -1;
			}

			ilInit(); /* Initialization of DevIL */

			//if (scene->HasTextures()) abortGLInit("Support for meshes with embedded textures is not implemented");

			/* getTexture Filenames and Numb of Textures */
			for (unsigned int m = 0; m < scene->mNumMaterials; m++)
			{
						int texIndex = 0;
						aiReturn texFound = AI_SUCCESS;

						aiString path;	// filename

						while (texFound == AI_SUCCESS)
						{
									texFound = scene->mMaterials[m]->GetTexture(aiTextureType_DIFFUSE, texIndex, &path);
									textureIdMap[path.data] = NULL; //fill map with textures, pointers still NULL yet
									texIndex++;
						}
			}

			int numTextures = textureIdMap.size();

			/* array with DevIL image IDs */
			ILuint* imageIds = NULL;
			imageIds = new ILuint[numTextures];

			/* generate DevIL Image IDs */
			ilGenImages(numTextures, imageIds); /* Generation of numTextures image names */

			/* create and fill array with GL texture ids */
			textureIds = new GLuint[numTextures];
			glGenTextures(numTextures, textureIds); /* Texture name generation */

			/* define texture path */
			//std::string texturepath = "../../../test/models/Obj/";

			/* get iterator */
			std::map<std::string, GLuint*>::iterator itr = textureIdMap.begin();

			for (int i = 0; i < numTextures; i++)
			{

						//save IL image ID
						std::string filename = (*itr).first;  // get filename
						(*itr).second = &textureIds[i];	  // save texture id for filename in map
						itr++;								  // next texture


						ilBindImage(imageIds[i]); /* Binding of DevIL image name */
						std::string fileloc = basepath + "\\" + filename;	/* Loading of image */
						success = ilLoadImage((const wchar_t*)fileloc.c_str());

						fprintf(stdout, "Loading Image: %s\n", fileloc.data());

						if (success) /* If no error occured: */
						{
									success = ilConvertImage(IL_RGB, IL_UNSIGNED_BYTE); /* Convert every colour component into
									unsigned byte. If your image contains alpha channel you can replace IL_RGB with IL_RGBA */
									if (!success)
									{
												/* Error occured */
												fprintf(stderr, "Couldn't convert image");
												return -1;
									}
									//glGenTextures(numTextures, &textureIds[i]); /* Texture name generation */
									glBindTexture(GL_TEXTURE_2D, textureIds[i]); /* Binding of texture name */
									//redefine standard texture values
									glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); /* We will use linear
									interpolation for magnification filter */
									glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); /* We will use linear
									interpolation for minifying filter */
									glTexImage2D(GL_TEXTURE_2D, 0, ilGetInteger(IL_IMAGE_BPP), ilGetInteger(IL_IMAGE_WIDTH),
												ilGetInteger(IL_IMAGE_HEIGHT), 0, ilGetInteger(IL_IMAGE_FORMAT), GL_UNSIGNED_BYTE,
												ilGetData()); /* Texture specification */
						}
						else
						{
									/* Error occured */
									fprintf(stderr, "Couldn't load Image: %s\n", fileloc.data());
						}
			}
			ilDeleteImages(numTextures, imageIds); /* Because we have already copied image data into texture data
			we can release memory used by image. */

			//Cleanup
			delete[] imageIds;
			imageIds = NULL;

			//return success;
			return 1;
}

void Utils::initWindow(std::string windowName, int argc, char** argv) {
			glutInit(&argc, argv);
			glutInitWindowSize(1920, 1080);
			glutInitWindowPosition(0, 100);
			glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | GLUT_MULTISAMPLE);
			glEnable(GL_LINE_SMOOTH);
			glutCreateWindow(windowName.c_str());
			//glutFullScreen();
}

bool Utils::chkRayCastCollision(float x, float y, float z, float radius)
{
			bool chk = false;
			GLdouble objWinX, objWinY, objWinZ;
			double matModelView[16], matProjection[16];
			int viewport[4];
			glGetDoublev(GL_MODELVIEW_MATRIX, matModelView);
			glGetDoublev(GL_PROJECTION_MATRIX, matProjection);
			glGetIntegerv(GL_VIEWPORT, viewport);
			double winX = (double)mouseX;
			double winY = viewport[3] - (double)mouseY;
			gluProject(x, y, z, matModelView, matProjection,
						viewport, &objWinX, &objWinY, &objWinZ);
			GLdouble X, Y, Z;
			gluUnProject(winX, winY, objWinZ, matModelView, matProjection,
						viewport, &X, &Y, &Z);
			if (abs(X - x) <= radius) {
						chk = true;
			}

			if (chk && abs(Y - y) <= radius) {
						chk = true;
			}
			else {
						chk = false;
			}

			/*gluUnProject(winX, winY, 0.0, matModelView, matProjection,
						viewport, &m_startX, &m_startY, &m_startZ);
			gluUnProject(winX, winY, 1.0, matModelView, matProjection,
						viewport, &m_endX, &m_endY, &m_endZ);

			GLdouble X, Y, Z;
			gluUnProject(winX, winY, (m_startZ - m_endZ + z) / (m_startZ - m_endZ), matModelView, matProjection,
						viewport, &X, &Y, &Z);
			*/

			return chk;
}

bool Utils::chkRayCastCollision(float x, float y, float z, float maxX,float maxY, float minX, float minY)
{
			bool chk = false;
			GLdouble objWinX, objWinY, objWinZ;
			double matModelView[16], matProjection[16];
			int viewport[4];
			glGetDoublev(GL_MODELVIEW_MATRIX, matModelView);
			glGetDoublev(GL_PROJECTION_MATRIX, matProjection);
			glGetIntegerv(GL_VIEWPORT, viewport);
			double winX = (double)mouseX;
			double winY = viewport[3] - (double)mouseY;
			gluProject(x, y, z, matModelView, matProjection,
						viewport, &objWinX, &objWinY, &objWinZ);
			GLdouble X, Y, Z;
			gluUnProject(winX, winY, objWinZ, matModelView, matProjection,
						viewport, &X, &Y, &Z);
			if (minX<=X && X<=maxX) {
						chk = true;
			}

			if (chk && minY <= Y && Y <= maxY) {
						chk = true;
			}
			else {
						chk = false;
			}

			/*gluUnProject(winX, winY, 0.0, matModelView, matProjection,
						viewport, &m_startX, &m_startY, &m_startZ);
			gluUnProject(winX, winY, 1.0, matModelView, matProjection,
						viewport, &m_endX, &m_endY, &m_endZ);

			GLdouble X, Y, Z;
			gluUnProject(winX, winY, (m_startZ - m_endZ + z) / (m_startZ - m_endZ), matModelView, matProjection,
						viewport, &X, &Y, &Z);
			*/

			return chk;
}

bool Utils::saveStats(Stats stats)
{
			// Apriamo un file in scrittura
			mkdir("./stats/");
			std::ofstream file;
			file.open("./stats/stats.txt", std::ios_base::app);

			if (!file.is_open()) {
						std::cout << "Errore nell'apertura del file!" << std::endl;
						return false;
			}

			// Scriviamo qualcosa nel file
			file << std::to_string(stats.nCats) + ","+ std::to_string(stats.nHGlass) + "," + std::to_string(stats.nVials) + "," + std::to_string(stats.time) + "\n" << std::endl;

			// Chiudiamo il file
			file.close();

			return true;
}

std::list<Stats> Utils::readStats()
{
			std::list<Stats> list = {};
			std::string RigheLette;
			std::ifstream DocumentoCaricato("stats/stats.txt");
			while (getline(DocumentoCaricato, RigheLette))
			{
				if (RigheLette.size() > 1) {
					struct Stats s;
					std::istringstream ss(RigheLette);
					std::string token;

					std::getline(ss, token, ',');
					s.nCats = atoi(token.c_str());

					std::getline(ss, token, ',');
					s.nHGlass = atoi(token.c_str());

					std::getline(ss, token, ',');
					s.nVials = atoi(token.c_str());

					std::getline(ss, token, ',');
					s.time = atoi(token.c_str());

					list.push_back(s);
				}
			}
			DocumentoCaricato.close();

			return list;
}

void Utils::text(float x, float y, std::string str, bool noTransazioni) {
	int len, i;
	glColor3f(0.1f, 0.1f, 0.1f);
	if (!noTransazioni) {
		glPushMatrix();
		glRasterPos2f(x, y);
	}
	len = str.length();
	for (i = 0; i < len; i++) {
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, str[i]);
	}
	if (!noTransazioni)
		glPopMatrix();
}


