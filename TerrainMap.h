#pragma once
#include "Terrain.h"
#include "TerrainProxy.h"
#include "NeutralObject.h"
#include "Building.h"
#include "Base.h"
#include "Unit.h"
#include <vector>
#include <map>
#include <iostream>
#include <memory>

using namespace std;

class TerrainMap {
private:
    int width, height;
    vector<vector<unique_ptr<Terrain>>> grid;
    map<pair<int, int>, unique_ptr<NeutralObject>> neutralObjects;

public:
    TerrainMap(int w, int h) : width(w), height(h) {
        grid.resize(height);
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                grid[y].push_back(make_unique<Plain>());
            }
        }
    }

    int getWidth() const { return width; }
    int getHeight() const { return height; }

    void setTerrain(int x, int y, unique_ptr<Terrain> terrain) {
        grid[y][x] = move(terrain);
    }

    Terrain* getTerrain(int x, int y) {
        return new TerrainProxy(grid[y][x].get());
    }

    void addNeutralObject(int x, int y, unique_ptr<NeutralObject> obj) {
        neutralObjects[{x, y}] = move(obj);
    }

    NeutralObject* getNeutralObjectAt(int x, int y) {
        auto it = neutralObjects.find({ x, y });
        return (it != neutralObjects.end()) ? it->second.get() : nullptr;
    }

    void draw(Base& base, const vector<Building>& buildings) {
        cout << "\nИгровое поле\n";
        cout << "X";
        for (int x = 0; x < width; ++x) cout << " X";
        cout << " X\n";

        for (int y = 0; y < height; ++y) {
            cout << "X";
            for (int x = 0; x < width; ++x) {
                char sym = ' ';

                if (x == base.x() && y == base.y()) {
                    sym = 'B';
                }
                else if (Unit* u = base.getUnitAt(x, y)) {
                    if (!u->isAlive()) {
                        sym = 'X';
                    }
                    else {
                        string t = u->type();
                        if (t == "Infantry/Swordsman") sym = 'S';
                        else if (t == "Infantry/Spearman") sym = 'P';
                        else if (t == "Archer/Light") sym = 'L';
                        else if (t == "Archer/Heavy") sym = 'H';
                        else if (t == "Cavalry/Cataphract") sym = 'C';
                        else if (t == "Cavalry/HorseArcher") sym = 'A';
                    }
                }
                else {
                    bool isBuilding = false;
                    for (const auto& b : buildings) {
                        if (b.x == x && b.y == y) {
                            sym = '#';
                            isBuilding = true;
                            break;
                        }
                    }
                    if (isBuilding) {
                        cout << " " << sym;
                        continue;
                    }
                    if (auto* obj = getNeutralObjectAt(x, y)) {
                        if (dynamic_cast<TreasureChest*>(obj)) sym = 'T';
                        else if (dynamic_cast<Trap*>(obj)) sym = 'R';
                        else if (dynamic_cast<EnergySource*>(obj)) sym = 'E';
                        else if (dynamic_cast<Altar*>(obj)) sym = 'A';
                    }
                    else {
                        Terrain* t = getTerrain(x, y);
                        string tName = t->getName();
                        if (tName == "Лес") sym = '*';
                        else if (tName == "Болото") sym = '~';
                        else if (tName == "Горы") sym = '^';
                        else if (tName == "Равнина") sym = '.';
                    }
                }
                cout << " " << sym;
            }
            cout << " X\n";
        }

        cout << "X";
        for (int x = 0; x < width; ++x) cout << " X";
        cout << " X\n\n";
        cout << "Легенда:B-База, #-Здание, .-Равнины, ~-Болото, *-Лес, ^-Горы, S-Мечник, P-Копейщик, L-Лучник, H-Тяж.Лучник, C-Катафракт, A-Конный лучник, X-Мертвый юнит, T-Сундук, R-Ловушка.\n\n";
    }
};