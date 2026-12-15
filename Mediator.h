#pragma once
#include "Base.h"
#include "TerrainMailding.h"
#include "Building.h"
#include <vector>

class GameMediator {
public:
	Base& base;
	TerrainMap& map;
	vector<Building> buildings;

	GameMediator(Base& b, TerrainMap& m) : base(b), map(m) {}

	bool buildBuilding(string type, int x, int y) {
		if (!base.spendResources(100)) {
			return false;
		}
		buildings.push_back(Building(type, x, y));
		return true;
	}
};