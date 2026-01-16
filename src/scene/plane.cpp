#include "plane.h"
#include <vector>
#include <iostream>
#include <stdexcept>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "../util/utils.h"
#include "../config.h"
#include "../util/image.h"
#include "path.h"

Plane::Plane(std::shared_ptr<Target>& target):
	_vertexArrayObject(0), _program(0), _modelMatrix(1.f),
	_label(), _rockets(), _target(target)
{
}

/// @brief Load vertices & normals from OBJ file, based on http://www.opengl-tutorial.org/beginners-tutorials/tutorial-7-model-loading/
/// @param path Path to obj file
/// @param out_vertices Variable to store vertices
/// @param out_uvs Variable to store texture coordinates
/// @param out_normals Variable to store normals.
/// @return Boolean whether load was successful.
bool Plane::loadOBJ(
	const char * path, 
	std::vector<glm::vec3> & out_vertices, 
	std::vector<glm::vec2> & out_uvs,
	std::vector<glm::vec3> & out_normals
){
	printf("Loading OBJ file %s...\n", path);

	std::vector<unsigned int> vertexIndices, uvIndices, normalIndices;
	std::vector<glm::vec3> temp_vertices; 
	std::vector<glm::vec2> temp_uvs;
	std::vector<glm::vec3> temp_normals;


	FILE * file = fopen(path, "r");
	if( file == NULL ){
		printf("Impossible to open the file ! Are you in the right path ? See Tutorial 1 for details\n");
		getchar();
		return false;
	}

	while( 1 ){

		char lineHeader[128];
		// read the first word of the line
		int res = fscanf(file, "%s", lineHeader);
		if (res == EOF)
		{
			std::cout << "Reached EOF!";
			break; // EOF = End Of File. Quit the loop.
		}

		// else : parse lineHeader
		
		if ( strcmp( lineHeader, "v" ) == 0 ){
			glm::vec3 vertex;
			fscanf(file, "%f %f %f\n", &vertex.x, &vertex.y, &vertex.z );
			temp_vertices.push_back(vertex);
		}else if ( strcmp( lineHeader, "vt" ) == 0 ){
			glm::vec2 uv;
			fscanf(file, "%f %f\n", &uv.x, &uv.y );
			uv.y = -uv.y; // Invert V coordinate since we will only use DDS texture, which are inverted. Remove if you want to use TGA or BMP loaders.
			temp_uvs.push_back(uv);
		}else if ( strcmp( lineHeader, "vn" ) == 0 ){
			glm::vec3 normal;
			fscanf(file, "%f %f %f\n", &normal.x, &normal.y, &normal.z );
			temp_normals.push_back(normal);
		}else if ( strcmp( lineHeader, "f" ) == 0 ){
			std::string vertex1, vertex2, vertex3;
			unsigned int vertexIndex[3], uvIndex[3], normalIndex[3];
			/// Tex coords would come in between the two slashes (//), but we don't have tex coords in our OBJ file.
			// int matches = fscanf(file, "%d/%d/%d %d/%d/%d %d/%d/%d\n", &vertexIndex[0], &uvIndex[0], &normalIndex[0], &vertexIndex[1], &uvIndex[1], &normalIndex[1], &vertexIndex[2], &uvIndex[2], &normalIndex[2] );
			int matches = fscanf(file, "%d//%d %d//%d %d//%d\n", &vertexIndex[0], &normalIndex[0], &vertexIndex[1], &normalIndex[1], &vertexIndex[2], &normalIndex[2] );
			if (matches != 6){
				std::cout << "matches:" << matches;
				printf("File can't be read by our simple parser :-( Try exporting with other options\n");
				fclose(file);
				return false;
			}
			vertexIndices.push_back(vertexIndex[0]);
			vertexIndices.push_back(vertexIndex[1]);
			vertexIndices.push_back(vertexIndex[2]);
			/// Our OBJ does not contain texture coords. This would cause error.
			// uvIndices    .push_back(uvIndex[0]);
			// uvIndices    .push_back(uvIndex[1]);
			// uvIndices    .push_back(uvIndex[2]);
			uvIndices    .push_back(0);
			uvIndices    .push_back(0);
			uvIndices    .push_back(0);
			normalIndices.push_back(normalIndex[0]);
			normalIndices.push_back(normalIndex[1]);
			normalIndices.push_back(normalIndex[2]);
		}
		else
		{
			// Probably a comment, eat up the rest of the line
			char stupidBuffer[1000];
			fgets(stupidBuffer, 1000, file);
		}
	}

	// For each vertex of each triangle
	for( unsigned int i=0; i<vertexIndices.size(); i++ ){

		// Get the indices of its attributes
		unsigned int vertexIndex = vertexIndices[i];
		// unsigned int uvIndex = uvIndices[i];
		unsigned int normalIndex = normalIndices[i];
		
		// Get the attributes thanks to the index
		glm::vec3 vertex = temp_vertices[ vertexIndex-1 ];
		// glm::vec2 uv = temp_uvs[ uvIndex-1 ];
		glm::vec2 uv = glm::vec2(0.f, 0.f); // uv tex coords not supported yet.
		glm::vec3 normal = temp_normals[ normalIndex-1 ];
		
		// Put the attributes in buffers
		out_vertices.push_back(vertex);
		out_uvs     .push_back(uv);
		out_normals .push_back(normal);
	
	}
	fclose(file);
	return true;
}

void Plane::init()
{
	std::vector<glm::vec3> positions;
	std::vector<glm::vec3> normals;
	// std::vector<unsigned int> _indices;
	std::vector<glm::vec2> texCoords;

	/// START OBJ LOAD
	/// OBJ FILE MUST BE COPIED INTO THE BUILD FOLDER SO IT CAN BE FOUND!
	/// Texcoords not supported yet in loadOBJ(), returns zeros.
	bool success = loadOBJ("models/f-18_wo_missiles.obj", positions, texCoords, normals);
	if (!success) {
		std::cout << "Error loading OBJ file!";
	}
	_numVerts = positions.size();
	std::cout << "_numVerts:" << _numVerts;

	/// END OBJ LOAD CODE

	/// OLD TEMP JET MODEL
	// // debug plane model
	// glm::vec3 frontUp = glm::vec3(1.f, 0.2f, 0.f);
	// glm::vec3 leftUp = glm::vec3(0.f, 0.2f, -0.6f);
	// glm::vec3 rightUp = glm::vec3(0.f, 0.2f, 0.6f);
	// glm::vec3 frontDown = glm::vec3(1.f, -0.2f, 0.f);
	// glm::vec3 leftDown = glm::vec3(0.f, -0.2f, -0.6f);
	// glm::vec3 rightDown = glm::vec3(0.f, -0.2f, 0.6f);
	// //for top fin
	// glm::vec3 midBackLeft = glm::vec3(-0.2f, 0.2f, -0.05f);
	// glm::vec3 midBackUpLeft = glm::vec3(-0.2f, 2.8f, -0.05f);
	// glm::vec3 midBackRight = glm::vec3(-0.2f, 0.2f, 0.05f);
	// glm::vec3 midBackUpRight = glm::vec3(-0.2f, 2.8f, 0.05f);
	// glm::vec3 middleUp = glm::vec3(0.5f, 0.2f, 0.f);
	// positions.push_back(frontUp); //0
	// positions.push_back(leftUp); //1
	// positions.push_back(rightUp); //2
	// positions.push_back(frontDown); //3
	// positions.push_back(leftDown); //4
	// positions.push_back(rightDown); //5
	// //for top fin
	// positions.push_back(midBackLeft); //6
	// positions.push_back(midBackUpLeft); //7
	// positions.push_back(midBackRight); //8
	// positions.push_back(midBackUpRight); //9
	// positions.push_back(middleUp); //10
	// normals.push_back(glm::vec3(0.f, 1.f, 0.f));
	// normals.push_back(glm::vec3(0.f, 1.f, 0.f));
	// normals.push_back(glm::vec3(0.f, 1.f, 0.f));
	// normals.push_back(glm::vec3(0.f, -1.f, 0.f));
	// normals.push_back(glm::vec3(0.f, -1.f, 0.f));
	// normals.push_back(glm::vec3(0.f, -1.f, 0.f));
	// //for top fin
	// normals.push_back(glm::vec3(0.f, 0.f, -1.f));
	// normals.push_back(glm::vec3(0.f, 0.f, -1.f));
	// normals.push_back(glm::vec3(0.f, 0.f, 1.f));
	// normals.push_back(glm::vec3(0.f, 0.f, 1.f));
	// normals.push_back(glm::vec3(0.f, 1.f, 0.f));
	// _indices.push_back(0); _indices.push_back(1); _indices.push_back(2);
	// _indices.push_back(3); _indices.push_back(5); _indices.push_back(4);
	// _indices.push_back(0); _indices.push_back(4); _indices.push_back(1);
	// _indices.push_back(0); _indices.push_back(3); _indices.push_back(4);
	// _indices.push_back(0); _indices.push_back(5); _indices.push_back(3);
	// _indices.push_back(0); _indices.push_back(2); _indices.push_back(5);
	// _indices.push_back(1); _indices.push_back(4); _indices.push_back(5);
	// _indices.push_back(1); _indices.push_back(5); _indices.push_back(2);
	// //for top fin
	// _indices.push_back(10); _indices.push_back(6); _indices.push_back(7);
	// _indices.push_back(10); _indices.push_back(9); _indices.push_back(8);
	/// END OLD TEMP MODEL

	// create VAO
	if (_vertexArrayObject == 0)
		glGenVertexArrays(1, &_vertexArrayObject);
	glBindVertexArray(_vertexArrayObject);

	GLuint positionBuffer;
	glGenBuffers(1, &positionBuffer);
	glBindBuffer(GL_ARRAY_BUFFER, positionBuffer);
	glBufferData(GL_ARRAY_BUFFER, positions.size() * 3 * sizeof(float), positions.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);

	GLuint normalsBuffer;
	glGenBuffers(1, &normalsBuffer);
	glBindBuffer(GL_ARRAY_BUFFER, normalsBuffer);
	glBufferData(GL_ARRAY_BUFFER, normals.size() * 3 * sizeof(float), normals.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_TRUE, 0, 0);
	glEnableVertexAttribArray(1);

	/// No index buffer (yet) for OBJ import vertices.
	// GLuint indexBuffer;
	// glGenBuffers(1, &indexBuffer);
	// glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);
	// glBufferData(GL_ELEMENT_ARRAY_BUFFER, _indices.size() * sizeof(unsigned int), _indices.data(), GL_STATIC_DRAW);

	glBindVertexArray(0);
	glDeleteBuffers(1, &positionBuffer);
	glDeleteBuffers(1, &normalsBuffer);
	// glDeleteBuffers(1, &indexBuffer);

	if (!util::verifyGLError()) {
		throw std::runtime_error("plane init error.");
	}

	// create shader program
	_program = glCreateProgram();
	GLuint vs = util::compileShader(GL_VERTEX_SHADER, util::getShaderFromFile("shader/plane.vs.glsl"));
	GLuint fs = util::compileShader(GL_FRAGMENT_SHADER, util::getShaderFromFile("shader/plane.fs.glsl"));
	glAttachShader(_program, vs);
	glAttachShader(_program, fs);
	glLinkProgram(_program);

	util::verifyProgram(_program, "plane");

	_label.init("images/f18_blue.png", 0.1f);
	Rocket::init();
}

void Plane::draw(glm::mat4 viewMatrix, glm::mat4 projectionMatrix)
{
	glUseProgram(_program);

	glBindVertexArray(_vertexArrayObject);

	glUniform1f(glGetUniformLocation(_program, "uAnim"), Config::animationPos);
	glUniformMatrix4fv(glGetUniformLocation(_program, "uProjection"), 1, GL_FALSE, glm::value_ptr(projectionMatrix));
	glUniformMatrix4fv(glGetUniformLocation(_program, "uView"), 1, GL_FALSE, glm::value_ptr(viewMatrix));
	glUniformMatrix4fv(glGetUniformLocation(_program, "uModel"), 1, GL_FALSE, glm::value_ptr(_modelMatrix));

	// _indices.size important to allow more triangles!! (when using glDrawElements)
	// glDrawElements(GL_TRIANGLES, _indices.size()*3, GL_UNSIGNED_INT, 0); /// Used when indices are avaiable.
	/// Use DrawArrays because OBJ parser does not yet create indices.
	glDrawArrays(GL_TRIANGLES, 0, _numVerts);

	glBindVertexArray(0);

	if (!util::verifyGLError()) {
		throw std::runtime_error("plane draw error.");
	}

	
	for (const auto& r : _rockets)
		r->draw(viewMatrix, projectionMatrix);
	_label.draw(viewMatrix, projectionMatrix);
}

void Plane::update(float deltaTime, glm::vec3 camPos)
{
	// get position, direction, normals from spline generator

	// all of this is mostly gonna be tweaked/removed
	// glm::vec3 pos = glm::vec3(Config::animationPos, glm::sin(10 * Config::animationPos), glm::cos(10 * Config::animationPos));
	int tVal = Config::animationPos * Path::resolution;
	// std::cout << tVal << std::endl;
	glm::vec3 pos = Path::calcPathPos(tVal, Path::resolution);
	// pos = pos * glm::vec3(1000.f, 10.f, 10.f);

	// _modelMatrix = glm::translate(glm::mat4(1.f), glm::vec3(0.f, 51.2f, 300.f));
	_modelMatrix = glm::translate(glm::mat4(1.f), glm::vec3(0.f, 0.f, 0.f));
	_modelMatrix = glm::translate(_modelMatrix, pos);
	// _modelMatrix = glm::scale(_modelMatrix, glm::vec3(15.f, 5.f, 10.f));
	
	const float PI = 3.14159265359;
	glm::vec3 tangvec = Path::calcPathTangent(tVal, Path::resolution);
	// std::cout << "tangvecx" << tangvec.x << " y" << tangvec.y << " z" << tangvec.z << std::endl;
	// calculate angle of tangent relative to flat ground vector.
	float pitchAngle = acos(glm::dot(tangvec, glm::vec3(1.f, 0.f, 0.f)));
	// Compare tangent to vertical vectro to determine if angle is positive or negative.
	pitchAngle = glm::dot(tangvec, glm::vec3(0.f, 1.f, 0.f)) >= 0 ? pitchAngle : -pitchAngle;
	// Rotate around z axis to pitch jet in x-plane.
	_modelMatrix = glm::rotate(_modelMatrix, pitchAngle, glm::vec3(0.f, 0.f, 1.f));

	// Start jet roll logic.
	if (tVal >= Path::endFlatPhase) {
		// Roll angle multipled to make it faster, subtract PI to shift it a bit later.
		float rollAngle = 15 * 2*PI * (tVal - Path::endFlatPhase) / Path::resolution - PI;
		if (rollAngle >= 2*PI) // Stop rolling while going over mountain.
		{
			float limitedRollAngle = glm::min(rollAngle, 3 * PI);
			if (rollAngle >= 4*PI) // Roll back to up orientation.
			{
				if (rollAngle <= 5*PI)
				{ // Roll in roll range
					limitedRollAngle = -glm::min(rollAngle - PI, 4*PI);
				} else { // Stop rolling, (0 is same as 4*PI upright).
					limitedRollAngle = 0;
				}
			}
			// std::cout << "rollAngle" << rollAngle << std::endl;
			_modelMatrix = glm::rotate(_modelMatrix, limitedRollAngle, glm::vec3(1.f, 0.f, 0.f));
		}
	}

	// _modelMatrix = glm::scale(_modelMatrix, glm::vec3(10.f, 2.f, 10.f)); // scale for temp model
	_modelMatrix = glm::scale(_modelMatrix, glm::vec3(0.1f, 0.1f, 0.1f)); // scale for F-18 OBJ model

	// spawn rocket at keyPress, only for debug
	if (Config::spawnRocket) {
		glm::vec3 planePos = glm::vec3(_modelMatrix * glm::vec4(0.f, 0.f, 0.f, 1.f));
		_rockets.push_back(std::make_shared<Rocket>(planePos, _target, 2.5f));
		Config::spawnRocket = false;
	}

	_label.update();
	
	// remove rockets from vector once they reach the destination
	_rockets.erase(
		std::remove_if(
			_rockets.begin(),
			_rockets.end(),
			[deltaTime, camPos](const auto & r) { return r->update(deltaTime, camPos); }
	), _rockets.end());
}

void Plane::fireRocket()
{
	glm::vec3 planePos = glm::vec3(_modelMatrix * glm::vec4(0.f, 0.f, 0.f, 1.f));
	_rockets.push_back(std::make_shared<Rocket>(planePos, _target, 2.5f));
}

glm::vec3 Plane::getCurrentPosition()
{
	return glm::vec3(_modelMatrix * glm::vec4(0.f, 0.f, 0.f, 1.f));
}

Plane::~Plane()
{
	glDeleteVertexArrays(1, &_vertexArrayObject);
	glDeleteProgram(_program);
}
