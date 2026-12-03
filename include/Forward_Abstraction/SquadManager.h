#pragma once

#include <vector>
#include <SFML/Graphics.hpp>
#include <unordered_map>
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <functional>

using json = nlohmann::json;

enum class TeamColours : uint8_t {
    RED,
    BLUE,
    GREEN,
    YELLOW,
    ORANGE,
    PURPLE,
    CYAN,
    MAGENTA
};

struct TeamData;

// Data that stays the same across genomes per squad - only set once on squad initialisation
struct SquadData {
	SquadData(const glm::vec2& _location = {0.f, 0.f}, TeamData* _team = nullptr, float _attackRadius = 100.f, float _engagementRadius = 300.f, float _maxHP = 500.f, float _damagePerFrame = 5.f)
		: location(_location), team(_team), attackRadius(_attackRadius), engagementRadius(_engagementRadius), maxHP(_maxHP), damagePerFrame(_damagePerFrame) {}
    float attackRadius;
    float engagementRadius;
    float maxHP;
    float damagePerFrame;
	bool sizeDecreaseWithHealth = true;
    glm::vec2 location = { 0.f, 0.f };
    TeamData* team = nullptr;
	std::string squadName;
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(SquadData, attackRadius, engagementRadius, maxHP, damagePerFrame, sizeDecreaseWithHealth, squadName);
};

enum squadActions : uint8_t {
    UNASSIGNED // Make sure at end
};

//Stores team data : only updated outside of genomes
struct TeamData {
    uint8_t    teamID;
    TeamColours colour;
    std::vector<std::shared_ptr<SquadData>> squads;
    std::shared_ptr<std::vector<const char*>> charVec = nullptr;
	std::string teamName;
};

//Saves a state of a squad for the current genome
struct SquadState {
	SquadState(const glm::vec2& _currentLocation = {0.f, 0.f}, const SquadData* squadData = nullptr, float _currentHP = 0.f, float maxSizeRadius = 10.f, int8_t _targetTeam = -1, int32_t _targetSquad = -1) 
        
    : currentHP(_currentHP), targetTeam(_targetTeam), targetSquad(_targetSquad), squadData(squadData), currentLocation(_currentLocation)        {
        chosenAction = squadActions::UNASSIGNED;
        doableActions.resize(static_cast<uint32_t>(squadActions::UNASSIGNED), false);
		dead = false;
        targetSquad = -1;
        targetTeam = -1;
    }
    float currentHP = 0.f;
    float MaxSizeRadius = 0.f;
    int8_t   targetTeam = -1;   // IDs/indices, not pointers
    int32_t   targetSquad = -1;
    const SquadData* squadData;
    squadActions chosenAction;
    std::vector<bool> doableActions;
    glm::vec2 currentLocation;
    bool dead;
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(SquadState, currentHP, targetTeam, targetSquad, MaxSizeRadius, chosenAction, doableActions, currentLocation, dead);
};

//Tracks state of current teams, which squads still alive
struct TeamState {
    //TeamState(const TeamState& _state);
    std::vector<std::shared_ptr<SquadState>> squadStates;
    const TeamData* teamData = nullptr;

    TeamState() = default;

    TeamState(const TeamState& _teamState) {
        teamData = _teamState.teamData;
        const std::vector<std::shared_ptr<SquadState>>& inStates = _teamState.squadStates;

        squadStates.resize(inStates.size());
        std::transform(inStates.begin(), inStates.begin(), squadStates.begin(), [](std::shared_ptr<SquadState> state) {
            return std::make_shared<SquadState>(SquadState(*state));
        });
    }

	inline void updateTeamData(const TeamData* _teamData) {
		teamData = _teamData;
		auto squadIt = teamData->squads.begin();
		for (auto& it : squadStates) {
			it->squadData = squadIt->get();
			++squadIt;
		}
	}
};

class NavigationManager;
class ControlPointManager;

class SquadManager {
public:
    SquadManager(NavigationManager* _NavigationManager, ControlPointManager* _ControlPointManager);

    void addTeams(const TeamColours* colours, uint8_t _size);
    SquadData* addSquad(uint8_t _teamID, const glm::vec2& _location, float _attackRadius = 100.f, float EngagementRadius = 300.f, float TotalHP = 500.f, float DamagePerFrame = 5.f);
    SquadData* addSquad(TeamColours _teamColour, const glm::vec2& _location, float _attackRadius = 100.f, float EngagementRadius = 300.f, float TotalHP = 500.f, float DamagePerFrame = 5.f);
    void resetStates(bool _resize = false);
    void copyTeamStates(std::vector<std::shared_ptr<TeamState>>& _states);

	SquadData* getSquadData(uint8_t _teamID, uint32_t _squadID) {
		if (_teamID >= teamsData.size()) return nullptr;
		std::shared_ptr<TeamData> team = teamsData[_teamID];
		if (_squadID >= team->squads.size()) return nullptr;
		return team->squads[_squadID].get();
	}

	SquadState* getSquadState(uint8_t _teamID, uint32_t _squadID) {
		if (_teamID >= teamsStates.size()) return nullptr;
		std::shared_ptr<TeamState> team = teamsStates[_teamID];
		if (_squadID >= team->squadStates.size()) return nullptr;
		return team->squadStates[_squadID].get();
	}

	std::vector<const char*>* getTeamCharVec() {
		if (!charVec) {
			charVec = std::make_shared<std::vector<const char*>>();
			charVec->reserve(teamsData.size());
			for (auto& it : teamsData) {
				charVec->push_back(it->teamName.c_str());
			}
		}
		return charVec.get();
	}

	std::vector<const char*>* getSquadCharVec(uint8_t _teamID) {
		if (_teamID >= teamsData.size()) return nullptr;
		std::shared_ptr<TeamData> team = teamsData[_teamID];
		if (!team->charVec) {
			team->charVec = std::make_shared<std::vector<const char*>>();
			team->charVec->reserve(team->squads.size());
			for (auto& it : team->squads) {
				team->charVec->push_back(it->squadName.c_str());
			}
		}
		return team->charVec.get();
	}

    inline const uint8_t* getTeamIDFromColour(TeamColours _colour) {
        auto it = coloursToTeams.find(static_cast<uint8_t>(_colour));
        return (it != coloursToTeams.end())
            ? &it->second
            : nullptr;
    }

    inline static const sf::Color& getColour(TeamColours _colour) {
        return TeamColors[static_cast<uint8_t>(_colour)];
    }
    inline const sf::Color* getTeamsColour(uint8_t _team) {
        if (_team >= teamsData.size()) return nullptr;
    }

	inline static const std::string& getTeamName(TeamColours _colour) {
		return std::string(TeamColorNames[static_cast<uint8_t>(_colour)]);
	}

    json to_json();

    void forEachSquadState(const std::function<void(TeamState*)>&);

    void from_json(const json& _json);

protected:
    static constexpr std::array<sf::Color, 8> TeamColors = {
        sf::Color(230,  25,  75),  // Red
        sf::Color(60, 130, 245),  // Blue
        sf::Color(60, 180,  75),  // Green
        sf::Color(255, 225,  25),  // Yellow
        sf::Color(245, 130,  48),  // Orange
        sf::Color(145,  30, 180),  // Purple
        sf::Color(70, 240, 240),  // Cyan
        sf::Color(240,  50, 230),  // Magenta
    };

    static constexpr std::array<std::string_view, 8> TeamColorNames = {
        "Red",
        "Blue",
        "Green",
        "Yellow",
        "Orange",
        "Purple",
        "Cyan",
        "Magenta"
    };

    NavigationManager* m_NavigationManager = nullptr;
    ControlPointManager* m_ControlPointManager = nullptr;

    std::unordered_map<uint8_t, uint8_t> coloursToTeams;
    std::vector<std::shared_ptr<TeamData>> teamsData;
    std::vector<std::shared_ptr<TeamState>> teamsStates;

    struct teamNameData {
        std::string teamName;
		std::vector<std::string> squadNames;
		std::vector<const char*>* squadnamePtrs;
    };

    std::shared_ptr<std::vector<const char*>> charVec = nullptr;
};
