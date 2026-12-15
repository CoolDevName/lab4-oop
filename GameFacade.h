#pragma once
#pragma once
#include "GameMediator.h"
#include "LoggingProxy.h"
#include "InfantryFactory.h"
#include "ArcherFactory.h"
#include "CavalryFactory.h"
#include <iostream>
using namespace std;

class Handler;

class GameFacade {
public:
    GameMediator mediator;
    InfantryFactory infFactory;
    ArcherFactory arcFactory;
    CavalryFactory cavFactory;
    Handler* firstHandler = nullptr;
    shared_ptr<LoggingProxy> logger_;

    GameFacade(Base& b, TerrainMap& m) : mediator(b, m) {
        logger_ = make_shared<LoggingProxy>();
    }

    void setHandlerChain(Handler* h) { firstHandler = h; }
    void processInput(const string& input);
    void drawMap();

    void createUnit(const string& type, int x, int y);
    void moveUnit(int id, int x, int y);
    void attackUnit(int attackerId, int targetId);
    void collectResource(int unitId, int resId);
    void healUnit(int unitId, int targetId);
    void buildBuilding(const string& type, int x, int y);
    void research(const string& tech);
    void distributeResources(int amount, const string& target);
    void produceUnit(const string& type, int buildingId);
    void getStats();
};