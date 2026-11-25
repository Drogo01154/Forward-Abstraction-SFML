#pragma once
#include <unordered_map>
#include <filesystem>
#include <functional>
#include <memory>
#include <typeindex>
#include <string>
#include <vector>
#include <cstdint> 
#include <stdexcept>
#include <algorithm> 
#include <typeinfo>
#include "Forward_Abstraction/utility.h"
#include <iostream>


using ExtensionVec = std::vector<std::string>;
template<typename Type>
using LoadFunction = std::function<std::shared_ptr<Type>(const std::string&, const std::wstring&, const std::string&)>;

struct FileData {
	FileData() = default;
	FileData(const std::wstring& _path, uint32_t _extension) : filePath(_path), extension(_extension) {}
	std::wstring filePath;
	uint32_t extension = 0;
};

struct FileTypeBase {
	virtual ~FileTypeBase() = default;
	ExtensionVec typeExtensions;
	std::unordered_map<std::string, FileData> filePaths;
	std::shared_ptr<std::vector<const char*>> charVec = nullptr;
};

template<typename Type>
struct FileType : public FileTypeBase {
	LoadFunction<Type> loadFunction;
};


class FileHandler {
public:

	inline static void VerifyFolderExists(const std::string& _folder) {
		if (std::filesystem::create_directory(_folder))
			std::cout << "Created Directory at path " + _folder << "\n";
	}

	template<typename Type>
	static inline bool addFileType(const ExtensionVec& _Extensions, const LoadFunction<Type>& _function) {
		std::type_index key = getTypeKey<Type>();
		auto [it, inserted] = fileMap.try_emplace(key);
		if (inserted) {
			it->second = std::make_unique<FileType<Type>>();
			FileType<Type>* newType = static_cast<FileType<Type>*>(it->second.get());
			newType->typeExtensions = _Extensions;
			for (auto& ext : newType->typeExtensions) {
				utils::toLower(ext);
			}
			newType->loadFunction = _function;
			return true;
		}
		return false;
	}

	static inline void resetCharVec(FileTypeBase* _type) {
		std::shared_ptr<std::vector<const char*>>& characterVec = _type->charVec;
		characterVec.reset();
		characterVec = std::make_shared<std::vector<const char*>>();
		characterVec->reserve(_type->filePaths.size());
		uint32_t i = 0;
		for (auto& it : _type->filePaths) {
			characterVec->push_back(it.first.c_str());
			++i;
		}
	}

	template<typename Type>
	static inline std::shared_ptr<std::vector<const char*>> getCharVec() {
		auto typeIt = fileMap.find(getTypeKey<Type>());
		if (typeIt == fileMap.end()) return nullptr;           // type not registered

		FileTypeBase* type = typeIt->second.get();
		if (!type->charVec) resetCharVec(type);
			

		return type->charVec;
	}

	template<typename Type>
	static inline bool addFile(const std::string& _fileName, const std::wstring& _path, std::string& _extension) {
		
		auto typeIt = fileMap.find(getTypeKey<Type>());
		if (typeIt == fileMap.end()) return false;           // type not registered

		FileTypeBase* type = typeIt->second.get();

		utils::toLower(_extension);

		auto extIt = std::find(type->typeExtensions.begin(), type->typeExtensions.end(), _extension);
		if (extIt == type->typeExtensions.end()) return false;   // extension not supported by this type

		uint32_t i = static_cast<uint32_t>(extIt - type->typeExtensions.begin());
		
		auto [fileIt, inserted] = type->filePaths.try_emplace(_fileName, _path, i);
		if (!inserted) throw std::runtime_error("Duplicate file: " + _fileName);

		type->charVec.reset();
		return true;
	}

	template<typename Type>
	static inline std::shared_ptr<Type> loadFile(const std::string& _fileName) {
		auto typeIt = fileMap.find(getTypeKey<Type>());
		if (typeIt != fileMap.end()) {
			FileType<Type>* newType = static_cast<FileType<Type>*>(typeIt->second.get());
			auto fileIt = newType->filePaths.find(_fileName);
			if (fileIt != newType->filePaths.end()) {
				const FileData& data = fileIt->second;
				return newType->loadFunction(_fileName, data.filePath, newType->typeExtensions[data.extension]);
			}
		}
		return nullptr;
	}

	static inline void LocateFilesInFolder(const wchar_t* _DirectoryPath) {

		std::string extension;	//String for storing files extension type

		std::error_code ec;
		if (!std::filesystem::is_directory(_DirectoryPath, ec)) {
			std::wcout << L"Folder not found: " << std::filesystem::absolute(_DirectoryPath, ec) << L"\n";
			return;
		}

		std::filesystem::recursive_directory_iterator it(_DirectoryPath, std::filesystem::directory_options::skip_permission_denied, ec);
		for (const auto& entry : it) {
			//If regular file
			if (entry.is_regular_file())
			{
				//Get current files extension
				extension = entry.path().extension().string();
				utils::toLower(extension);

				for (auto& [key, type] : fileMap) {

					auto& extensions = type->typeExtensions;
					auto extensionIt = std::find(extensions.begin(), extensions.end(), extension);
					
					if (extensionIt == extensions.end()) continue;

					//Get current files name
					const std::string stringName = entry.path().stem().string();

					uint32_t i = static_cast<uint32_t>(extensionIt - extensions.begin());
					std::wstring inputPath = entry.path().wstring();

					auto [fileIt, inserted] = type->filePaths.try_emplace(stringName, inputPath, i);
					if (!inserted) throw std::runtime_error("Duplicate file: " + stringName);

					type->charVec.reset();
					break;	
				}
			}
		}
	}

	template<typename Type>
	inline static bool DoesFileExist(const std::string& _fileName) {
		auto typeIt = fileMap.find(getTypeKey<Type>());
		if (typeIt == fileMap.end()) return false;
		return typeIt->second->filePaths.contains(_fileName);
	}

protected:
	template<typename File>
	inline static std::type_index getTypeKey() { return std::type_index(typeid(File)); }
	inline static std::unordered_map<std::type_index, std::unique_ptr<FileTypeBase>> fileMap;
};

