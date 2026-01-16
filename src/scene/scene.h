#pragma once
#include <memory>
#include "terrain.h"
#include "path.h"
#include "plane.h"
#include "camera.h"
#include "emitter.h"
#include "target.h"

class Scene {
private:
	std::shared_ptr<Terrain> _terrain;
	std::shared_ptr<Path> _path;
	std::shared_ptr<Plane> _plane;
	std::shared_ptr<Target> _target;
	std::shared_ptr<ParticleEmitter> _emitter;
	std::vector<std::shared_ptr<Camera>> _cameras;
	bool _sceneRunning;
	bool _rocketOneFired;
	bool _rocketTwoFired;
public:
	std::shared_ptr<Camera> activeCamera;

	Scene();
	bool init();
	void draw();
	void update();
	void animStart();
	void animStop();
	void animReset();
	void animStep();
	~Scene();
};