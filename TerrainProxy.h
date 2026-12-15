#pragma once
#include "Terrain.h"
#include <iostream>
using namespace std;

class TerrainProxy : public Terrain {
private:
    Terrain* realTerrain;
public:
    TerrainProxy(Terrain* terrain) : realTerrain(terrain) {}

    bool isPassable() const override {
        cout << "Проверка проходимости для " << realTerrain->getName();
        bool pass = realTerrain->isPassable();
        cout << (pass ? "Разрешено" : "Запрещено") << "\n";
        return pass;
    }
    double getSpeedMultiplier() const override { return realTerrain->getSpeedMultiplier(); }
    int getDefenseBonus() const override { return realTerrain->getDefenseBonus(); }
    string getName() const override { return realTerrain->getName(); }
};
