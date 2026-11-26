#include "Transform.h"
#include <vector>
#include <SFML/Graphics.hpp>

// Data that stays the same across genomes per squad - only set once on squad initialisation
struct SquadData {
    float attackRadius = 100.f;
    float engagementRadius = 300.f;
    float maxHP = 500.f;
    float damagePerFrame = 5.f;
};

enum squadActions : uint8_t {

};

//Stores team data : only updated outside of genomes
struct TeamData {
    uint32_t    teamID;
    TeamColours colour;
    std::vector<SquadData> squads;
};

//Tracks state of current teams, which squads still alive
struct TeamState {
    std::vector<SquadState> squads;
    TeamData* 
};

//Saves a state of a squad for the current genome
struct SquadState {
    float currentHP = 0.f;
    int   targetTeam = -1;   // IDs/indices, not pointers
    int   targetSquad = -1;
    SquadData* squadData = nullptr;
};



class NavigationManager;
class ControlPointManager;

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

class SquadManager {
public:
    SquadManager(NavigationManager* _NavigationManager, ControlPointManager* _ControlPointManager);

    uint32_t addTeam(TeamColours _colour);
    void addSquad(uint32_t _teamID, float _attackRadius = 100.f, float EngagementRadius = 300.f, float TotalHP = 500.f, float DamagePerFrame = 5.f);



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

    bool UsedColours[8]{ false };

    NavigationManager* m_NavigationManager = nullptr;
    ControlPointManager* m_ControlPointManager = nullptr;
};
