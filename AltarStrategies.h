#pragma once
#include "Strategy.h"
#include "Unit.h"
#include <iostream>
using namespace std;

class InfantryBoost : public IInteractionStrategy {
public:
    void apply(Unit& unit) override {
        unit.buffArmor(10);
        cout << "Алтарь дает +10 к броне для " << unit.name() << "\n";
    }
};

class ArcherBoost : public IInteractionStrategy {
public:
    void apply(Unit& unit) override {
        unit.buffAttack(15);
        cout << "Алтарь дает +15 к атаке для " << unit.name() << "\n";
    }
};