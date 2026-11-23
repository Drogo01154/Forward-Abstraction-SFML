#pragma once
#include "Camera.h"
#include <memory>
#include <vector>

using CameraPtr = std::shared_ptr<Camera2D>;

class CameraManager {
public:
	CameraManager() : viewMatrix(1.f) {}


	const glm::mat3& getViewMatrix() { return viewMatrix; }

	const CameraPtr& getSelectedCamera() { 
		return (cameras.size() > 0 && selectedCamera < cameras.size())
			? cameras[selectedCamera]
			: nullptr;
	}

	CameraPtr addCamera(const glm::vec2& _position = { 0, 0 }, float _rotation = 0.f, float _zoom = 1.f, const glm::vec2& _viewport = { 1920.f, 1080.f }) 
	{
		CameraPtr newCamera = std::make_shared<Camera2D>(_position, _rotation, _zoom, _viewport);
		cameras.push_back(newCamera);
		selectedCamera = cameras.size() - 1;
		forceUpdate = true;
		return newCamera;
	}

	bool setSelectedCamera(uint32_t _cameraID) {
		if (_cameraID >= cameras.size()) return false; 
		selectedCamera = _cameraID;
		forceUpdate = true;
		return true;
	}

	bool isCamera() {
		return cameras.size() > 0;
	}

	void update(float _dt) {
		if (cameras.size() > 0 && selectedCamera < cameras.size()) {
			CameraPtr camera = cameras[selectedCamera];
			if (forceUpdate || camera->getUpdated()) {
				viewMatrix = camera->getViewMatrix();
				camera->setUpdated(false);
				forceUpdate = false;
			}
		}
	}

protected:
	glm::mat3 viewMatrix;

	std::vector<CameraPtr> cameras;

	uint32_t selectedCamera = 0;

	bool forceUpdate = true;
};