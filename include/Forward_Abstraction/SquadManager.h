#include <vector>
#include <SFML/Graphics.hpp>
#include <unordered_map>
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>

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
    float attackRadius = 100.f;
    float engagementRadius = 300.f;
    float maxHP = 500.f;
    float damagePerFrame = 5.f;
    glm::vec2 location = { 0.f, 0.f };
    TeamData* team = nullptr;
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(SquadData, attackRadius, engagementRadius, maxHP, damagePerFrame);
};

enum squadActions : uint8_t {
    UNASSIGNED // Make sure at end
};

//Stores team data : only updated outside of genomes
struct TeamData {
    uint8_t    teamID;
    TeamColours colour;
    std::vector<std::shared_ptr<SquadData>> squads;

    inline json to_json() {
        json j;
        json& arr = j["Squads"];
        arr = nlohmann::json::array();
        for (auto& it : squads) {
            arr.push_back(*it);
        }
        j["colour"] = colour;
        j["teamID"] = teamID;
        return j;
    }
    
    inline void from_json(const json& _j) {

    }
};

//Saves a state of a squad for the current genome
struct SquadState {
    float currentHP = 0.f;
    int8_t   targetTeam = -1;   // IDs/indices, not pointers
    int32_t   targetSquad = -1;
    const SquadData* squadData = nullptr;
    squadActions chosenAction = squadActions::UNASSIGNED;
    std::vector<bool> doableActions;
    glm::vec2 currentLocation;
    bool dead = false;
};

//Tracks state of current teams, which squads still alive
struct TeamState {
    TeamState(const TeamState& _state)
    std::vector<std::shared_ptr<SquadState>> squadStates;
    const TeamData* teamData = nullptr;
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

    json to_json();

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

    NavigationManager* m_NavigationManager = nullptr;
    ControlPointManager* m_ControlPointManager = nullptr;

    std::unordered_map<uint8_t, uint8_t> coloursToTeams;
    std::vector<std::shared_ptr<TeamData>> teamsData;
    std::vector<std::shared_ptr<TeamState>> teamsStates;
};
