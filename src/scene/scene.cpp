#include "scene.h"
#include "../util/time.h"
#include "../config.h"

Scene::Scene() :
	_sceneRunning(false), _rocketOneFired(false), _rocketTwoFired(false)
{

	glm::vec3 startPos = glm::vec3(2490.f, 10.f, 700.f);
	glm::vec3 targetPosition = glm::vec3(3490.0f, -6.f, 650.0f);

	_terrain = std::make_shared<Terrain>();
	_path = std::make_shared<Path>();
	_target = std::make_shared<Target>(targetPosition);
	_plane = std::make_shared<Plane>(_target);
	_emitter = std::make_shared<ParticleEmitter>(glm::vec3(200.f), glm::vec3(0.f, 1.f, 0.f), glm::radians(30.f), 0.01f, 5.0f, 1.0f);
	_cameras.push_back(std::make_shared<Camera>(glm::vec3(2200.f, 420.f, 935.f), false, startPos));
	_cameras.push_back(std::make_shared<Camera>(startPos + glm::vec3(-100.f, 200.f, 50.f), true, startPos));

	activeCamera = _cameras[0];
}

bool Scene::init()
{
	_terrain->init();
	_path->init();
	_plane->init();
	_target->init();
	_emitter->init();
	return true;
}

void Scene::draw()
{
	_terrain->draw(activeCamera->getViewMatrix(), activeCamera->getProjectionMatrix());
	_path->draw(activeCamera->getViewMatrix(), activeCamera->getProjectionMatrix());
	_plane->draw(activeCamera->getViewMatrix(), activeCamera->getProjectionMatrix());
	_target->draw(activeCamera->getViewMatrix(), activeCamera->getProjectionMatrix());
	_emitter->draw(activeCamera->getViewMatrix(), activeCamera->getProjectionMatrix());
}

void Scene::update()
{
	if (_sceneRunning)
		animStep();
	_plane->update(Time::getDeltaTime(), activeCamera->getPosition());
	_target->update(Time::getDeltaTime());
	_emitter->update(Time::getDeltaTime(), activeCamera->getPosition());
}

void Scene::animStart()
{
	activeCamera = _cameras[1];
	_sceneRunning = true;
}

void Scene::animStop()
{
	// activeCamera = _cameras[0];
	_sceneRunning = false;
}

void Scene::animReset()
{
	Config::animationPos = 0.f;
	activeCamera = _cameras[0];
	_rocketOneFired = false;
	_rocketTwoFired = false;
	_target->reset();
	_sceneRunning = false;
}

void Scene::animStep()
{
	// step in timeline
	Config::animationPos += 0.00025f;

	// camera control
	if (Config::animationPos < 0.6f)
		activeCamera->update(true, _plane->getCurrentPosition() + glm::vec3(-100.f, 200.f, 50.f), _plane->getCurrentPosition());
	else
		activeCamera->update(false, glm::vec3(1.f), _plane->getCurrentPosition());

	// firing rockets
	if (!_rocketOneFired && Config::animationPos > 0.4f) {
		_plane->fireRocket();
		_rocketOneFired = true;
	}
	if (!_rocketTwoFired && Config::animationPos > 0.41f) {
		_plane->fireRocket();
		_rocketTwoFired = true;
	}

	// end condition
	if (Config::animationPos > 1.f) {
		Config::animationPos = 1.f;
		_sceneRunning = false;
		activeCamera = _cameras[0];
	}
}

Scene::~Scene()
{
}
