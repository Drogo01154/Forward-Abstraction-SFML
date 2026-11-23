#include "FileHandler.h"
#include <nlohmann/json.hpp>
#include <stdio.h>
#include <fstream>
#include "Converters.h"

using json = nlohmann::json;

class SerialisationManager {
public:
    SerialisationManager() {
        FileHandler::addFileType<json>({ ".json", ".bson" }, [](const std::string& _filename, const std::wstring& _filePath, const std::string& _extension)->std::shared_ptr<json> {
            std::shared_ptr<json> output = nullptr;
            if (_extension == ".bson") {

                std::ifstream inFile(_filePath, std::ios::binary);
                if (!inFile) throw std::runtime_error("Error opening file " + _filename + " for reading!");

                std::vector<std::uint8_t> as_bson((std::istreambuf_iterator<char>(inFile)), std::istreambuf_iterator<char>());
                output = std::make_shared<json>(nlohmann::json::from_bson(as_bson));

                // Close the file after reading
                inFile.close();
                
            }
            else if (_extension == ".json") {
                std::ifstream inFile(_filePath);
                if (!inFile) throw std::runtime_error("Error opening file " + _filename + " for reading!");

                std::stringstream buffer;
                buffer << inFile.rdbuf();
   
                output = std::make_shared<json>(nlohmann::json::parse(buffer.str()));
                inFile.close();
            }
            return output;
       });
	}

    void saveFile(const json& _data, const std::string& _filename, bool _asBson) {
        const std::wstring ext = _asBson ? L".bson" : L".json";
        const std::wstring path = L"res/levelData/" + Converters::convert_to_wstring(_filename) + ext;

        std::ofstream outFile(path, std::ios::binary);
        if (!outFile) throw std::runtime_error("Error opening file " + _filename + " for writing!");

        if (_asBson) {
            const std::vector<std::uint8_t> as_bson = nlohmann::json::to_bson(_data);
            outFile.write(reinterpret_cast<const char*>(as_bson.data()),
                static_cast<std::streamsize>(as_bson.size()));
        }
        else {
            outFile << _data.dump(4);
        }

        if (!outFile) throw std::runtime_error("Error writing file " + _filename + "!");
    }

    std::shared_ptr<json> loadFile(const std::string& _filename) {
        return FileHandler::loadFile<json>(_filename);
    }
};