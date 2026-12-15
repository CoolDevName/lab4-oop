#include "Infantry.h"
#include "Terrain.h"
#include <iostream>

void Swordsman::move(int dx, int dy, int maxW, int maxH, Terrain* terrain) {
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

unique_ptr<Unit> Swordsman::clone() const {
    return make_unique<Swordsman>(*this);
}

void Spearman::move(int dx, int dy, int maxW, int maxH, Terrain* terrain) {
    if (terrain && !terrain->isPassable()) return;
    int nx = x() + dx;
    int ny = y() + dy;
    if (nx < 0) nx = 0;
    if (nx >= maxW) nx = maxW - 1;
    if (ny < 0) ny = 0;
    if (ny >= maxH) ny = maxH - 1;
    setPosition(nx, ny);
}

unique_ptr<Unit> Spearman::clone() const {
    return make_unique<Spearman>(*this);
}