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
            if (_extension == ".json") {

                std::ifstream inFile(_filePath, std::ios::binary);
                if (!inFile) throw std::runtime_error("Error opening file " + _filename + " for reading!");

                std::vector<std::uint8_t> as_bson((std::istreambuf_iterator<char>(inFile)), std::istreambuf_iterator<char>());
                output = std::make_shared<json>(nlohmann::json::from_bson(as_bson));

                // Close the file after reading
                inFile.close();
                
            }
            else if (_extension == ".bson") {
                std::ifstream inFile(_filePath);
                if (!inFile) throw std::runtime_error("Error opening file " + _filename + " for reading!");

                std::stringstream buffer;
                buffer << inFile.rdbuf();
                inFile.close();
                output = std::make_shared<json>(nlohmann::json::parse(buffer.str()));
            }
            return output;
       });
	}

    void saveFile(const json& _data, const std::string& _filename, bool _asBson) {
        std::ofstream outFile;
        if (_asBson) {
            std::wstring input = L"res/levelData/" + Converters::convert_to_wstring(_filename) + L".json";
            outFile = std::ofstream(input, std::ios::binary);
            if(!outFile.is_open()) throw std::runtime_error("Error opening file " + _filename + " for writing!");
            outFile << _data.dump();
            
        }
        else {
            std::wstring input = L"res/levelData/" + Converters::convert_to_wstring(_filename) + L".json";
            outFile = std::ofstream(input);
            if (!outFile.is_open()) throw std::runtime_error("Error opening file " + _filename + " for writing!");
            std::vector<std::uint8_t> as_bson = nlohmann::json::to_bson(_data);
            outFile.write(reinterpret_cast<const char*>(as_bson.data()), as_bson.size());
        }
        outFile.close();
    }

    std::shared_ptr<json> loadFile(const std::string& _filename) {
        return FileHandler::loadFile<json>(_filename);
    }
};