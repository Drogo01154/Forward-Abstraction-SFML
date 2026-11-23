#pragma once

#include "InstanceCache.h"
#include "FileHandler.h"


template<typename Resource>
class ResourceManager {
public:
	ResourceManager(const ExtensionVec& _Extensions, LoadFunction<Resource> _LoadFunction) {
		if (FileHandler::addFileType<Resource>(_Extensions, _LoadFunction)) return;
	}

	Instance<std::string, Resource> getResource(const std::string& _filename) {
		if (_filename.empty()) throw std::runtime_error("Error: File " + _filename + " does not exist!");
		
		Instance<std::string, Resource> retrievedResource = cache.tryGetInstance(_filename);
		if (!retrievedResource.IsValid()) {
			if (std::shared_ptr<Resource> newResource = FileHandler::loadFile<Resource>(_filename)) {
				retrievedResource = cache.emplaceID(_filename, *newResource);
			}
		}

		if (!retrievedResource.IsValid()) {
			throw std::runtime_error("Resource:" + _filename + " Could not be loaded!");
		}

		return retrievedResource;
	}

	bool doesResouceFileExist(const std::string& _filename) {
		return FileHandler::DoesFileExist<Resource>(_filename);
	}

	const std::vector<const char*>& getCharVec() {
		return cache.getCharVec();
	}

protected:
	InstanceCache<std::string, Resource> cache;
};