#pragma once
#include <string>
#include "GameMediator.h"
using namespace std;

class GameFacade;

class Command {
public:
	virtual ~Command() = default;
	virtual void execute(GameFacade& facade) = 0;
};

class CreateCommand : public Command {
	string type;
	int x, y;
public:
	CreateCommand(string t, int x, int y) : type(t), x(x), y(y) {}
	void execute(GameFacade& facade) override;
};

class MoveCommand : public Command {
	int id, x, y;
public:
	MoveCommand(int id, int x, int y) : id(id), x(x), y(y) {}
	void execute(GameFacade& facade) override;
};
class AttackCommand : public Command {
	int attackerId, targetId;
public:
	AttackCommand(int a, int t): attackerId(a), targetId(t) {}
	void execute(GameFacade& facade) override;
};

class CollectCommand : public Command {
	int unitId, resourceId;
public:
	CollectCommand(int u, int r) : unitId(u), resourceId(r) {}
	void execute(GameFacade& facade) override;
};

class BuildCommand : public Command {
	string type; int x, y;
public:
	BuildCommand(string t, int x, int y) : type(t), x(x), y(y) {}
	void execute(GameFacade& facade) override;
};

class HealCommand : public Command {
	int unitId, targetId;
public:
	HealCommand(int u, int t) : unitId(u), targetId(t) {}
	void execute(GameFacade& facade) override;
};
class ResearchCommand : public Command {
	string tech;
public:
	ResearchCommand(string t) : tech(t) {}
	void execute(GameFacade& facade) override;
};

class DistributeCommand : public Command {
	int amount; string target;
public:
	DistributeCommand(int a, string t) : amount(a), target(t) {}
	void execute(GameFacade& facade) override;
};

class ProduceCommand : public Command {
	string type; int buildingId;
public:
	ProduceCommand(string t, int b) : type(t), buildingId(b) {}
	void execute(GameFacade& facade) override;
};
class DrawCommand : public Command {
public:
	void execute(GameFacade& facade) override;
};
class StatsCommand : public Command {
public:
	void execute(GameFacade& facade) override;
};