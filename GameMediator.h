#pragma once
#include "Base.h"
#include "TerrainMap.h"
#include "Building.h"
#include <vector>
#include <iostream>

using namespace std;

class GameMediator {
public:
	Base& base;
	TerrainMap& map;
	vector<Building> buildings;

	GameMediator(Base& b, TerrainMap& m): base(b), map(m){}

	bool buildBuilding(string type, int x, int y) {
		if (!base.spendResources(100)) {
			cout << "Ошибка! Недостаточно ресурсов для строительства, нужно 100";
			return false;
		}
		buildings.push_back(Building(type, x, y));
		cout << "Построено здание " << type << " в (" << x << "," << y << ")\n";
		return true;
	}
};