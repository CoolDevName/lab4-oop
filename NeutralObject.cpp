#include "NeutralObject.h"
#include "Unit.h"
#include "Base.h"
#include "AltarStrategies.h"
#include "LogEvent.h"
#include <iostream>

using namespace std;

void TreasureChest::interact(Unit& unit, Base& base, shared_ptr<ILogger> logger) {
    cout << unit.name() << " открыл сундук.\n";
    base.addResources(100);
    if (logger) logger->log(LogEvent("INFO", "ENV", unit.name() + " открыл сундук (+100)"));
}

void Trap::interact(Unit& unit, Base& base, shared_ptr<ILogger> logger) {
    cout << unit.name() << " наступил на ловушку.\n";
    unit.takeDamage(30);
    if (logger) logger->log(LogEvent("WARNING", "ENV", unit.name() + " наступил на ловушку (-30 HP)"));
}

void EnergySource::interact(Unit& unit, Base& base, shared_ptr<ILogger> logger) {
    cout << unit.name() << " восстановил здоровье.\n";
    unit.heal(20);
    if (logger) logger->log(LogEvent("INFO", "ENV", unit.name() + " восстановил здоровье (+20 HP)"));
}

void Altar::interact(Unit& unit, Base& base, shared_ptr<ILogger> logger) {
    cout << "Алтарь активирован для " << unit.name() << ".\n";
    if (unit.type().find("Infantry") != string::npos) {
        InfantryBoost boost; boost.apply(unit);
    }
    else if (unit.type().find("Archer") != string::npos) {
        ArcherBoost boost; boost.apply(unit);
    }
    if (logger) logger->log(LogEvent("INFO", "ENV", unit.name() + " получил усиление от Алтаря"));
}