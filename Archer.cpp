#include "Archer.h"
#include "Terrain.h"
#include <iostream>

using namespace std;

void LightArcher::move(int dx, int dy, int maxW, int maxH, Terrain* terrain) {
    if (terrain && !terrain->isPassable()) {
        cout << "Отказано! Ландшафт " << terrain->getName() << " непроходим.\n";
        return;
    }
    int nx = x() + dx;
    int ny = y() + dy;
    if (nx < 0) nx = 0;
    if (nx >= maxW) nx = maxW - 1;
    if (ny < 0) ny = 0;
    if (ny >= maxH) ny = maxH - 1;
    setPosition(nx, ny);
}

unique_ptr<Unit> LightArcher::clone() const {
    return make_unique<LightArcher>(*this);
}

void HeavyArcher::move(int dx, int dy, int maxW, int maxH, Terrain* terrain) {
    if (terrain && !terrain->isPassable()) {
        cout << "Отказано! Ландшафт " << terrain->getName() << " непроходим.\n";
        return;
    }
    int nx = x() + dx;
    int ny = y() + dy;
    if (nx < 0) nx = 0;
    if (nx >= maxW) nx = maxW - 1;
    if (ny < 0) ny = 0;
    if (ny >= maxH) ny = maxH - 1;
    setPosition(nx, ny);
}

unique_ptr<Unit> HeavyArcher::clone() const {
    return make_unique<HeavyArcher>(*this);
}