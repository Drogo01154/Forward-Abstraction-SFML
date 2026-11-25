#include "Transform.h"
#include <vector>
#include <SFML/Graphics.hpp>

struct SquadData {
	float AttackRadius;
	float EngagementRadius;
	float TotalHP;
	float MaxTotalHp = 100.f;
	float DamagePerFrame = 10;

    SquadData* TargetSquad;
};

class NavigationManager;
class ControlPointManager;


using SquadDataSet = std::vector<std::vector<std::shared_ptr<SquadData>>>;

enum class Teams : uint8_t {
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
