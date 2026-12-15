#include "Cavalry.h"
#include "Terrain.h"
#include <iostream>

using namespace std;

void Cataphract::move(int dx, int dy, int maxW, int maxH, Terrain* terrain) {
    if (terrain && !terrain->isPassable()) {
        cout << "Отказано! Ландшафт " << terrain->getName() << " непроходим.\n";
        return;
    }
    int nx = x() + 2 * dx;
    int ny = y() + 2 * dy;
    if (nx < 0) nx = 0;
    if (nx >= maxW) nx = maxW - 1;
    if (ny < 0) ny = 0;
    if (ny >= maxH) ny = maxH - 1;
    setPosition(nx, ny);
}

unique_ptr<Unit> Cataphract::clone() const {
    return make_unique<Cataphract>(*this);
}

void HorseArcher::move(int dx, int dy, int maxW, int maxH, Terrain* terrain) {
    if (terrain && !terrain->isPassable()) {
        cout << "Отказано! Ландшафт " << terrain->getName() << " непроходим.\n";
        return;
    }
    int nx = x() + 2 * dx;
    int ny = y() + 2 * dy;
    if (nx < 0) nx = 0;
    if (nx >= maxW) nx = maxW - 1;
    if (ny < 0) ny = 0;
    if (ny >= maxH) ny = maxH - 1;
    setPosition(nx, ny);
}

unique_ptr<Unit> HorseArcher::clone() const {
    return make_unique<HorseArcher>(*this);
}