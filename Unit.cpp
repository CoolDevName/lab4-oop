#include "Unit.h"
#include <sstream>
#include <iostream>

int Unit::global_id = 0;

Unit::Unit(string name, int x, int y, Health h, Armor a, Attack atk)
    : x_(x), y_(y), health_(h), armor_(a), attack_(atk), name_(std::move(name)), id_(++global_id), isDestroyed_(false) {
}

void Unit::takeDamage(int dmg) {
    if (isDestroyed_) return;
    int actualDamage = armor_.reduceDamage(dmg);
    health_.decrease(actualDamage);

    UnitEvent ev{ "Damaged", id_, actualDamage, chrono::system_clock::now().time_since_epoch().count() };
    notify(ev);

    if (health_.isZero()) {
        isDestroyed_ = true;
        UnitEvent dest{ "Destroyed", id_, 0, chrono::system_clock::now().time_since_epoch().count() };
        notify(dest);
    }
}

void Unit::attackUnit(Unit& target) {
    cout << name_ << " атакует " << target.name() << "!\n";
    target.takeDamage(attack_.getValue());
}

string Unit::info() const {
    ostringstream os;
    os << "[" << type() << "] " << name_
        << " (ID=" << id_ << " x=" << x_ << ", y=" << y_ << ")"
        << " HP=" << health_.getValue()
        << " Armor=" << armor_.getValue()
        << " Atk=" << attack_.getValue();
    return os.str();
}