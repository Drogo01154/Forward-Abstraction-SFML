#include "Forward_Abstraction/SquadManager.h"
#include "Forward_Abstraction/ControlPointManager.h"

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
	/*
	std::transform(_statesCopy.begin(), _statesCopy.end(), teamsStates.begin(), [](auto val) {
		std::shared_ptr<teamsState>

		return std::make_uni
		})

	auto newStateIt = _statesCopy.begin();
	for (auto& teamState : teamsStates) {
		*newStateIt = std::make_shared<TeamState>();
		TeamState* newState = newStateIt->get();
		newState->teamData = teamState->teamData;

		
		

		const std::vector<std::shared_ptr<SquadState>>& squadStates = teamState->squadStates;
		std::vector<std::shared_ptr<SquadState>>& newSquadStates = newState->squadStates;

		newSquadStates.resize(squadStates.size());
		auto newSquadIt = newSquadStates.begin();
		for(auto& squadState : squadStates) {
			*newSquadIt = std::make_shared<SquadState>();
			SquadState* newSquadState = newSquadIt->get();
			newSquadState->chosenAction = squadState->chosenAction;
			newSquadState->currentHP = squadState->currentHP;
			newSquadState->currentLocation = squadState->currentLocation;
			newSquadState->dead = squadState->dead;

			newSquadState->doableActions.resize(static_cast<uint8_t>(squadActions::UNASSIGNED), false);
			newSquadState->squadData = squadState->squadData;
			newSquadState->targetSquad = squadState->targetSquad;
			newSquadState->targetTeam = squadState->

			++newSquadIt;
		}
		teamState->
		newStateIt
		newStateIt->get()

		newStateIt++;
	}
	/*
	_resize = _resize || teamsStates.size() != teamsData.size();
	if (_resize) {
		teamsStates.clear();
		teamsStates.resize(teamsData.size());
	}

	auto& teamDataIt = teamsData.begin();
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
	*/
}

json SquadManager::to_json() {
	return json();
}

void SquadManager::from_json(const json& _json) {

}