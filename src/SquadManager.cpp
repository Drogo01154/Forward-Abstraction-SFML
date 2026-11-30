#include "Forward_Abstraction/SquadManager.h"
#include "Forward_Abstraction/ControlPointManager.h"

void to_json(json& _j, const TeamData& _data) {
	json& arr = _j["Squads"];
	arr = nlohmann::json::array();
	for (const auto& it : _data.squads) {
		arr.push_back(*it);
	}
	_j["colour"] = _data.colour;
	_j["teamID"] = _data.teamID;
	_j["teamName"] = _data.teamName;
}

void from_json(const json& _j, TeamData& _data) {
	_data.colour = _j["colour"].get<TeamColours>();
	_data.teamID = _j["teamID"].get<uint8_t>();
	_data.teamName = _j["teamName"].get<std::string>();

	const json& arr = _j["Squads"];
	std::vector<std::shared_ptr<SquadData>>& outSquads = _data.squads;
	outSquads.resize(arr.size());
	for (const json& it : arr) {
		std::shared_ptr<SquadData> data = std::make_shared<SquadData>(it.get<SquadData>());
		data->team = &_data;
		outSquads.emplace_back(data);
	}
}

void to_json(json& _j, const TeamState& _data) {
	_j = nlohmann::json::array();
	for (auto& it : _data.squadStates) {
		_j.push_back(*it);
	}
}

void from_json(const json& _j, TeamState& _data) {
	std::vector<std::shared_ptr<SquadState>>& outStates = _data.squadStates;
	outStates.resize(_j.size());
	for (auto& it : _j) {
		outStates.push_back(std::make_shared<SquadState>(it.get<SquadState>()));
	}
}

SquadManager::SquadManager(NavigationManager* _NavigationManager, ControlPointManager* _ControlPointManager) : m_NavigationManager(_NavigationManager), m_ControlPointManager(_ControlPointManager) {

}

void SquadManager::addTeams(const TeamColours* _colours, uint8_t _size) {
	teamsData.clear();
	teamsStates.clear();
	teamsData.reserve(_size);
	teamsStates.reserve(_size);
	for (uint8_t i = 0; i < _size; ++i) {
		std::shared_ptr<TeamData>& newTeam = teamsData.emplace_back(std::make_shared<TeamData>());
		newTeam->colour = _colours[i];
		newTeam->teamID = i;
		newTeam->teamName = getTeamName(newTeam->colour);
		coloursToTeams[static_cast<uint8_t>(newTeam->colour)] = i;
	}
}

SquadData* SquadManager::addSquad(uint8_t _teamID, const glm::vec2& _location, float _attackRadius, float _EngagementRadius, float _TotalHP, float _DamagePerFrame) {
	if (_teamID >= teamsData.size()) return nullptr;
	TeamData* team = teamsData[_teamID].get();
	uint32_t squadID = team->squads.size();
	std::shared_ptr<SquadData>& squad = team->squads.emplace_back(std::make_shared<SquadData>());
	squad->attackRadius = _attackRadius;
	squad->damagePerFrame = _DamagePerFrame;
	squad->engagementRadius = _EngagementRadius;
	squad->maxHP = _TotalHP;
	squad->team = team;
}
SquadData* SquadManager::addSquad(TeamColours _teamColour, const glm::vec2& _location, float _attackRadius, float _EngagementRadius, float _TotalHP, float _DamagePerFrame) {
	if (const uint8_t* id = getTeamIDFromColour(_teamColour)) {
		return addSquad(*id, _location, _attackRadius, _EngagementRadius, _TotalHP, _DamagePerFrame);
	}
	return nullptr;
}

void SquadManager::resetStates(bool _resize) {
	_resize = _resize || teamsStates.size() != teamsData.size();
	if (_resize) {
		teamsStates.clear();
		teamsStates.resize(teamsData.size());
	}

	auto teamDataIt = teamsData.begin();
	for (auto& teamState : teamsStates) {
		if (_resize) teamState = std::make_shared<TeamState>();
		const TeamData* teamData = teamDataIt->get();
		teamState->teamData = teamData;

		const std::vector<std::shared_ptr<SquadData>>& squads = teamData->squads;
		std::vector<std::shared_ptr<SquadState>>& squadStates = teamState->squadStates;

		bool makePtr = false;

		if (_resize || squadStates.size() != teamData->squads.size()) {
			squadStates.resize(squads.size());
			makePtr = true;
		}

		auto squadDataIt = squads.begin();
		for (auto& state : squadStates) {
			if (makePtr) state = std::make_shared<SquadState>();
			const SquadData* squadData = squadDataIt->get();
			state->chosenAction = squadActions::UNASSIGNED;
			state->currentHP = squadData->maxHP;
			state->currentLocation = squadData->location;
			state->dead = false;
			state->doableActions.resize(static_cast<uint8_t>(squadActions::UNASSIGNED), false);
			state->squadData = squadData;
			state->targetSquad = -1;
			state->targetTeam = -1;

			++squadDataIt;
		}
		++teamDataIt;
	}
}

void SquadManager::copyTeamStates(std::vector<std::shared_ptr<TeamState>>& _statesCopy) {
	_statesCopy.resize(teamsStates.size());
	std::transform(_statesCopy.begin(), _statesCopy.end(), teamsStates.begin(), [](std::shared_ptr<TeamState> state) {
		return std::make_shared<TeamState>(*state);
		});

}

void SquadManager::forEachSquadState(const std::function<void(TeamState*)>& _function) {
	for (auto& state : teamsStates) {
		_function(state.get());
	}
}

json SquadManager::to_json() {
	json in;
	in["ColoursToTeams"] = coloursToTeams;

	json& inData = in["TeamsData"];
	inData = nlohmann::json::array();
	for (auto& data : teamsData) {
		inData.push_back(*data);
	}

	json& inStates = in["TeamsStates"];
	inStates = nlohmann::json::array();

	for (auto& state : teamsStates) {
		inStates.push_back(*state);
	}
	return in;
}

void SquadManager::from_json(const json& _json) {
	coloursToTeams.clear();
	teamsData.clear();
	teamsStates.clear();

	coloursToTeams = _json["ColoursToTeams"].get<std::unordered_map<uint8_t, uint8_t>>();

	const json& outData = _json["TeamsData"];

	for (const json& jData : outData) {
		auto newTeam = teamsData.emplace_back(std::make_shared<TeamData>(jData.get<TeamData>()));
	}

	const json& outStates = _json["TeamsStates"];

	auto data = teamsData.begin();

	for (const json& jState : outStates) {
		auto& state = teamsStates.emplace_back(std::make_shared<TeamState>(jState.get<TeamState>()));
		state->updateTeamData(data->get());
		++data;
	}	
}