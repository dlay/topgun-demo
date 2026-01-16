#include "rocket.h"
#include <vector>
#include <iostream>
#include <stdexcept>
#include <glm/glm.hpp>
#include <glm/gtc/random.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "../util/utils.h"
#include "../config.h"
#include "../util/time.h"

// the program only needs to be initialized once, then used by as many objects as you want
GLuint Rocket::_program = 0;
GLuint Rocket::_vertexArrayObject = 0;
int Rocket::_numVerts;

Rocket::Rocket(glm::vec3 startPos, std::shared_ptr<Target>& target, float speed):
	_target(target), _speed(speed), useTrail(true)
{
	// add some randomness to start and endpoint
	startPos += glm::ballRand(1.5f);
	// _destPos += glm::ballRand(1.5f);
	_modelMatrix = glm::translate(glm::mat4(1.f), startPos);
	_direction = glm::normalize(_target->getTargetPos() - startPos);
	_modelMatrix = glm::scale(_modelMatrix, glm::vec3(0.2f));

	// align modelMatrix x axis with flight direction for simple traversal
	glm::vec3 rotationAxis = glm::cross(glm::vec3(1.f, 0.f, 0.f), _direction);
	float angle = glm::acos(glm::dot(glm::vec3(1.f, 0.f, 0.f), _direction));
	glm::mat4 rotMat = glm::rotate(glm::mat4(1.f), angle, rotationAxis);
	_modelMatrix = _modelMatrix * rotMat;

	if (useTrail) {
		// make trail a little bit behind the rocket, emitting in oposite direction
		_trailEmitter = std::make_shared<ParticleEmitter>(startPos - _direction * 10.f, -_direction, glm::radians(20.f), 0.01f, 1.0f, 0.5f);
		_trailEmitter->init();
	}
}

/// @brief Load vertices & normals from OBJ file, based on http://www.opengl-tutorial.org/beginners-tutorials/tutorial-7-model-loading/
/// @param path Path to obj file
/// @param out_vertices Variable to store vertices
/// @param out_uvs Variable to store texture coordinates
/// @param out_normals Variable to store normals.
/// @return Boolean whether load was successful.
bool Rocket::loadOBJ(
	const char* path,
	std::vector<glm::vec3>& out_vertices,
	std::vector<glm::vec2>& out_uvs,
	std::vector<glm::vec3>& out_normals
) {
	printf("Loading OBJ file %s...\n", path);

	std::vector<unsigned int> vertexIndices, uvIndices, normalIndices;
	std::vector<glm::vec3> temp_vertices;
	std::vector<glm::vec2> temp_uvs;
	std::vector<glm::vec3> temp_normals;


	FILE* file = fopen(path, "r");
	if (file == NULL) {
		printf("Impossible to open the file ! Are you in the right path ? See Tutorial 1 for details\n");
		getchar();
		return false;
	}

	while (1) {

		char lineHeader[128];
		// read the first word of the line
		int res = fscanf(file, "%s", lineHeader);
		if (res == EOF)
		{
			std::cout << "Reached EOF!";
			break; // EOF = End Of File. Quit the loop.
		}

		// else : parse lineHeader

		if (strcmp(lineHeader, "v") == 0) {
			glm::vec3 vertex;
			fscanf(file, "%f %f %f\n", &vertex.x, &vertex.y, &vertex.z);
			temp_vertices.push_back(vertex);
		}
		else if (strcmp(lineHeader, "vt") == 0) {
			glm::vec2 uv;
			fscanf(file, "%f %f\n", &uv.x, &uv.y);
			uv.y = -uv.y; // Invert V coordinate since we will only use DDS texture, which are inverted. Remove if you want to use TGA or BMP loaders.
			temp_uvs.push_back(uv);
		}
		else if (strcmp(lineHeader, "vn") == 0) {
			glm::vec3 normal;
			fscanf(file, "%f %f %f\n", &normal.x, &normal.y, &normal.z);
			temp_normals.push_back(normal);
		}
		else if (strcmp(lineHeader, "f") == 0) {
			std::string vertex1, vertex2, vertex3;
			unsigned int vertexIndex[3], uvIndex[3], normalIndex[3];
			/// Tex coords would come in between the two slashes (//), but we don't have tex coords in our OBJ file.
			// int matches = fscanf(file, "%d/%d/%d %d/%d/%d %d/%d/%d\n", &vertexIndex[0], &uvIndex[0], &normalIndex[0], &vertexIndex[1], &uvIndex[1], &normalIndex[1], &vertexIndex[2], &uvIndex[2], &normalIndex[2] );
			int matches = fscanf(file, "%d//%d %d//%d %d//%d\n", &vertexIndex[0], &normalIndex[0], &vertexIndex[1], &normalIndex[1], &vertexIndex[2], &normalIndex[2]);
			if (matches != 6) {
				std::cout << "matches:" << matches;
				printf("File can't be read by our simple parser :-( Try exporting with other options\n");
				fclose(file);
				return false;
			}
			vertexIndices.push_back(vertexIndex[0]);
			vertexIndices.push_back(vertexIndex[1]);
			vertexIndices.push_back(vertexIndex[2]);
			/// Our OBJ does not contain texture coords. This would cause error.
			uvIndices.push_back(0);
			uvIndices.push_back(0);
			uvIndices.push_back(0);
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
	for (unsigned int i = 0; i < vertexIndices.size(); i++) {

		// Get the indices of its attributes
		unsigned int vertexIndex = vertexIndices[i];
		// unsigned int uvIndex = uvIndices[i];
		unsigned int normalIndex = normalIndices[i];

		// Get the attributes thanks to the index
		glm::vec3 vertex = temp_vertices[vertexIndex - 1];
		// glm::vec2 uv = temp_uvs[ uvIndex-1 ];
		glm::vec2 uv = glm::vec2(0.f, 0.f); // uv tex coords not supported yet.
		glm::vec3 normal = temp_normals[normalIndex - 1];

		// Put the attributes in buffers
		out_vertices.push_back(vertex);
		out_uvs.push_back(uv);
		out_normals.push_back(normal);

	}
	fclose(file);
	return true;
}

void Rocket::init()
{
	std::vector<glm::vec3> positions;
	std::vector<glm::vec3> normals;
	//std::vector<unsigned int> indices;
	std::vector<glm::vec2> texCoords;

	/// START OBJ LOAD
	/// OBJ FILE MUST BE COPIED INTO THE BUILD FOLDER SO IT CAN BE FOUND!
	/// Texcoords not supported yet in loadOBJ(), returns zeros.
	bool success = loadOBJ("models/Right_Missile.obj", positions, texCoords, normals);
	if (!success) {
		std::cout << "Error loading OBJ file!";
	}
	_numVerts = positions.size();
	std::cout << "_numVerts:" << _numVerts;

	/// END OBJ LOAD CODE

	for (auto& v : positions) {
		v.z -= 42.f;
		v.x += 18.f;
		v.y += 3.f;
	}

	///// OLD TEMP ROCKET MODEL
	//// debug rocket model
	//glm::vec3 frontUp = glm::vec3(1.f, 0.2f, 0.f);
	//glm::vec3 leftUp = glm::vec3(0.f, 0.2f, -0.6f);
	//glm::vec3 rightUp = glm::vec3(0.f, 0.2f, 0.6f);
	//glm::vec3 frontDown = glm::vec3(1.f, -0.2f, 0.f);
	//glm::vec3 leftDown = glm::vec3(0.f, -0.2f, -0.6f);
	//glm::vec3 rightDown = glm::vec3(0.f, -0.2f, 0.6f);
	//positions.push_back(frontUp);
	//positions.push_back(leftUp);
	//positions.push_back(rightUp);
	//positions.push_back(frontDown);
	//positions.push_back(leftDown);
	//positions.push_back(rightDown);
	//normals.push_back(glm::vec3(0.f, 1.f, 0.f));
	//normals.push_back(glm::vec3(0.f, 1.f, 0.f));
	//normals.push_back(glm::vec3(0.f, 1.f, 0.f));
	//normals.push_back(glm::vec3(0.f, -1.f, 0.f));
	//normals.push_back(glm::vec3(0.f, -1.f, 0.f));
	//normals.push_back(glm::vec3(0.f, -1.f, 0.f));
	//indices.push_back(0); indices.push_back(1); indices.push_back(2);
	//indices.push_back(3); indices.push_back(5); indices.push_back(4);
	//indices.push_back(0); indices.push_back(4); indices.push_back(1);
	//indices.push_back(0); indices.push_back(3); indices.push_back(4);
	//indices.push_back(0); indices.push_back(5); indices.push_back(3);
	//indices.push_back(0); indices.push_back(2); indices.push_back(5);
	//indices.push_back(1); indices.push_back(4); indices.push_back(5);
	//indices.push_back(1); indices.push_back(5); indices.push_back(2);

	//// OLD Version create VAO
	//if (Rocket::_vertexArrayObject == 0)
	//	glGenVertexArrays(1, &Rocket::_vertexArrayObject);
	//glBindVertexArray(Rocket::_vertexArrayObject);

	//GLuint positionBuffer;
	//glGenBuffers(1, &positionBuffer);
	//glBindBuffer(GL_ARRAY_BUFFER, positionBuffer);
	//glBufferData(GL_ARRAY_BUFFER, positions.size() * 3 * sizeof(float), positions.data(), GL_STATIC_DRAW);
	//glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	//glEnableVertexAttribArray(0);

	//GLuint normalsBuffer;
	//glGenBuffers(1, &normalsBuffer);
	//glBindBuffer(GL_ARRAY_BUFFER, normalsBuffer);
	//glBufferData(GL_ARRAY_BUFFER, normals.size() * 3 * sizeof(float), normals.data(), GL_STATIC_DRAW);
	//glVertexAttribPointer(1, 3, GL_FLOAT, GL_TRUE, 0, 0);
	//glEnableVertexAttribArray(1);

	//GLuint indexBuffer;
	//glGenBuffers(1, &indexBuffer);
	//glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);
	//glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

	//glBindVertexArray(0);
	//glDeleteBuffers(1, &positionBuffer);
	//glDeleteBuffers(1, &normalsBuffer);
	//glDeleteBuffers(1, &indexBuffer);

	//if (!util::verifyGLError()) {
	//	throw std::runtime_error("rocket init error.");
	//}
	///// END OLD TEMP MODEL

	// create VAO
	if (Rocket::_vertexArrayObject == 0)
		glGenVertexArrays(1, &Rocket::_vertexArrayObject);
	glBindVertexArray(Rocket::_vertexArrayObject);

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
		throw std::runtime_error("Rocket init error.");
	}



	// create shader program
	Rocket::_program = glCreateProgram();
	GLuint vs = util::compileShader(GL_VERTEX_SHADER, util::getShaderFromFile("shader/rocket.vs.glsl"));
	GLuint fs = util::compileShader(GL_FRAGMENT_SHADER, util::getShaderFromFile("shader/rocket.fs.glsl"));
	glAttachShader(Rocket::_program, vs);
	glAttachShader(Rocket::_program, fs);
	glLinkProgram(Rocket::_program);

	util::verifyProgram(Rocket::_program, "rocket");
}

void Rocket::draw(glm::mat4 viewMatrix, glm::mat4 projectionMatrix)
{
	if (useTrail) {
		_trailEmitter->draw(viewMatrix, projectionMatrix);
	}

	glUseProgram(Rocket::_program);

	glBindVertexArray(Rocket::_vertexArrayObject);

	glUniform1f(glGetUniformLocation(Rocket::_program, "uAnim"), Config::animationPos);
	glUniformMatrix4fv(glGetUniformLocation(Rocket::_program, "uProjection"), 1, GL_FALSE, glm::value_ptr(projectionMatrix));
	glUniformMatrix4fv(glGetUniformLocation(Rocket::_program, "uView"), 1, GL_FALSE, glm::value_ptr(viewMatrix));
	glUniformMatrix4fv(glGetUniformLocation(Rocket::_program, "uModel"), 1, GL_FALSE, glm::value_ptr(_modelMatrix));
	
	//glDrawElements(GL_TRIANGLES, 8 * 3, GL_UNSIGNED_INT, 0);
	// _indices.size important to allow more triangles!! (when using glDrawElements)
	// glDrawElements(GL_TRIANGLES, _indices.size()*3, GL_UNSIGNED_INT, 0); /// Used when indices are avaiable.
	/// Use DrawArrays because OBJ parser does not yet create indices.
	glDrawArrays(GL_TRIANGLES, 0, _numVerts);


	glBindVertexArray(0);

	if (!util::verifyGLError()) {
		throw std::runtime_error("rocket draw error.");
	}
}

bool Rocket::update(float deltaTime, glm::vec3 camPos)
{
	// move rocket along direction (encoded in modeMatrix as x axis)
	glm::vec3 pos = glm::vec3(_modelMatrix * glm::vec4(0.f, 0.f, 0.f, 1.f));
	float distance = glm::dot(_direction, _target->getTargetPos() - pos);
	float step = _speed * deltaTime * 0.2f;
	_modelMatrix = glm::translate(_modelMatrix, glm::vec3(step, 0.f, 0.f));

	if (useTrail) {
		glm::vec3 newPos = glm::vec3(_modelMatrix * glm::vec4(0.f, 0.f, 0.f, 1.f));
		_trailEmitter->updatePosition(newPos);
		_trailEmitter->update(deltaTime, camPos);
	}

	// despawn rocket if target is hit
	if (distance < 0.f) {
		_target->triggerExplosion();
		return true;
	}
	return false;
}

Rocket::~Rocket()
{
}
