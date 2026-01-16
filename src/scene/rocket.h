#include <memory>
#include <glad/glad.h>
#include <vector>
#include <glm/gtc/matrix_transform.hpp>
#include "emitter.h"
#include "target.h"

class Rocket {
private:
	glm::mat4 _modelMatrix;
	glm::vec3 _direction;
	std::shared_ptr<Target> _target;
	float _speed;
	static GLuint _program;
	static GLuint _vertexArrayObject;
	bool useTrail;
	std::shared_ptr<ParticleEmitter> _trailEmitter;
	static std::vector<unsigned int> _indices;
	static int _numVerts; //Store number of vertices to draw.
	//glm::vec3 _destPos;

public:
	Rocket(glm::vec3 startPos, std::shared_ptr<Target>& target, float speed);
	static void init();
	void draw(glm::mat4 viewMatrix, glm::mat4 projectionMatrix);
	bool update(float deltaTime, glm::vec3 camPos);
	static bool loadOBJ(
		const char* path,
		std::vector<glm::vec3>& out_vertices,
		std::vector<glm::vec2>& out_uvs,
		std::vector<glm::vec3>& out_normals);
	~Rocket();
};