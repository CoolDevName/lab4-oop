#include "Commands.h"
#include "GameFacade.h"
#include <iostream>

using namespace std;

void CreateCommand::execute(GameFacade& facade) { facade.createUnit(type, x, y); }
void MoveCommand::execute(GameFacade& facade) { facade.moveUnit(id, x, y); }
void AttackCommand::execute(GameFacade& facade) { facade.attackUnit(attackerId, targetId); }
void CollectCommand::execute(GameFacade& facade) { facade.collectResource(unitId, resourceId); }
void HealCommand::execute(GameFacade& facade) { facade.healUnit(unitId, targetId); }
void BuildCommand::execute(GameFacade& facade) { facade.buildBuilding(type, x, y); }
void ResearchCommand::execute(GameFacade& facade) { facade.research(tech); }
void DistributeCommand::execute(GameFacade& facade) { facade.distributeResources(amount, target); }
void ProduceCommand::execute(GameFacade& facade) { facade.produceUnit(type, buildingId); }
void DrawCommand::execute(GameFacade& facade) { facade.drawMap(); }
void StatsCommand::execute(GameFacade& facade) { facade.getStats(); }