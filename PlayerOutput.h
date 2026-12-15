#pragma once
#include <ostream>
#include "Unit.h"
#include "Base.h"
#include "NeutralObject.h"

inline ostream& operator<<(ostream& os, const Unit& unit) {
    os << "[" << unit.type() << "] " << unit.name() << " (ID=" << unit.getId()
        << " x=" << unit.x() << ", y=" << unit.y() << ")"
        << " HP=" << unit.getHealth() << " Armor=" << unit.getArmor()
        << " Atk=" << unit.getAttack();
    return os;
}

inline ostream& operator<<(ostream& os, const Base& base) {
    os << "Base [Юнитов: " << base.getCurrentUnits()
        << ", Ресурсов: " << base.getResources() << "]";
    return os;
}

inline ostream& operator<<(ostream& os, const NeutralObject& obj) {
    os << "NeutralObject[" << obj.getName() << "]";
    return os;
}