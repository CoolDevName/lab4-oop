#include "GameFacade.h"
#include "Handlers.h"
#include "PlayerOutput.h"
#include <iostream>

using namespace std;

void GameFacade::processInput(const string& input) {
    logger_->log(LogEvent("INFO", "USER", input));

    if (firstHandler) {
        try {
            if (!firstHandler->handle(input, *this)) {
                cout << "Ошибка! Неизвестная команда.\n";
            }
        }
        catch (const exception& e) {
            cout << "Ошибка!" << e.what() << "\n";
        }
    }

    if (input != "карта") drawMap();
}

void GameFacade::drawMap() {
    mediator.map.draw(mediator.base, mediator.buildings);
}

void GameFacade::createUnit(const string& type, int x, int y) {
    bool ok = false;
    if (type == "infantry") ok = mediator.base.createUnit(infFactory, "swordsman", x, y);
    else if (type == "archer") ok = mediator.base.createUnit(arcFactory, "light", x, y);
    else if (type == "cavalry") ok = mediator.base.createUnit(cavFactory, "cataphract", x, y);
    else cout << "Ошибка! Неизвестный тип юнита: " << type << "\n";

    if (ok) logger_->log(LogEvent("INFO", "BASE", "Создан юнит типа " + type + " в (" + to_string(x) + "," + to_string(y) + ")"));
}

void GameFacade::moveUnit(int id, int x, int y) {
    Unit* u = mediator.base.findUnitById(id);
    if (!u) { cout << "Ошибка! Юнит не найден.\n"; return; }
    Terrain* t = mediator.map.getTerrain(x, y);
    int oldX = u->x(), oldY = u->y();
    u->move(x - oldX, y - oldY, mediator.map.getWidth(), mediator.map.getHeight(), t);
    if (u->x() != oldX || u->y() != oldY) {
        logger_->log(LogEvent("INFO", "UNIT", u->name() + " (ID=" + to_string(id) + ") перемещен в (" + to_string(u->x()) + "," + to_string(u->y()) + ")"));
    }
}

void GameFacade::attackUnit(int attackerId, int targetId) {
    Unit* a = mediator.base.findUnitById(attackerId);
    Unit* t = mediator.base.findUnitById(targetId);
    if (!a || !t) { cout << "Ошибка! Юнит не найден.\n"; return; }
    int dmg = a->getAttack();
    logger_->log(LogEvent("INFO", "COMBAT", a->name() + " атакует " + t->name() + ", урон " + to_string(dmg)));
    a->attackUnit(*t);
    if (!t->isAlive()) {
        logger_->log(LogEvent("ALERT", "COMBAT", "Юнит " + t->name() + " уничтожен!"));
    }
}

void GameFacade::collectResource(int unitId, int resId) {
    Unit* u = mediator.base.findUnitById(unitId);
    if (!u) return;
    mediator.base.addResources(50);
    logger_->log(LogEvent("INFO", "UNIT", u->name() + " собрал ресурсы, +50"));
}

void GameFacade::healUnit(int unitId, int targetId) {
    Unit* u = mediator.base.findUnitById(unitId);
    Unit* t = mediator.base.findUnitById(targetId);
    if (!u || !t) return;
    t->heal(20);
    logger_->log(LogEvent("INFO", "UNIT", u->name() + " вылечил " + t->name()));
}

void GameFacade::buildBuilding(const string& type, int x, int y) {
    if (mediator.buildBuilding(type, x, y)) {
        logger_->log(LogEvent("INFO", "BASE", "Построено здание " + type + " в (" + to_string(x) + "," + to_string(y) + ")"));
    }
}

void GameFacade::research(const string& tech) {
    if (mediator.base.spendResources(100)) {
        logger_->log(LogEvent("INFO", "BASE", "Исследование " + tech + " завершено"));
    }
}

void GameFacade::distributeResources(int amount, const string& target) {
    if (mediator.base.spendResources(amount)) {
        logger_->log(LogEvent("INFO", "BASE", "Ресурсы (" + to_string(amount) + ") переданы в " + target));
    }
}

void GameFacade::produceUnit(const string& type, int buildingId) {
    logger_->log(LogEvent("INFO", "BASE", "Производство " + type + " в здании " + to_string(buildingId)));
    createUnit(type, 1, 1);
}

void GameFacade::getStats() {;
    cout << "  Юнитов: " << mediator.base.getCurrentUnits() << "\n";
    cout << "  Ресурсов: " << mediator.base.getResources() << "\n";
    cout << "  Зданий: " << mediator.buildings.size() << "\n";
    for (int i = 0; i < mediator.base.getCurrentUnits(); ++i) {
        if (Unit* u = mediator.base.getUnit(i)) {
            cout << "  " << *u << "\n";
        }
    }
}