#pragma once
#include "Observer.h"
#include "Unit.h"
#include "UnitFactory.h"
#include <vector>
#include <memory>
#include <string>
#include <iostream>

using namespace std;

class Base : public IObserver {
private:
    int health, maxUnits, defenseLevel, resources;
    int currentUnitsCount;
    vector<unique_ptr<Unit>> units;
    int x_, y_;

public:
    Base(int hp, int maxU, int def, int res, int x = 1, int y = 1)
        : health(hp), maxUnits(maxU), defenseLevel(def), resources(res), currentUnitsCount(0), x_(x), y_(y) {
    }

    int x() const { return x_; }
    int y() const { return y_; }

    void onUnitEvent(const UnitEvent& event) override {
        if (event.type == "Destroyed") {
            currentUnitsCount--;
            cout << "Уведомление: Юнит " << event.unitId << " погиб. Лимит: " << currentUnitsCount << "/" << maxUnits << "\n";
        }
        else if (event.type == "Damaged") {
            cout << "Уведомление: Юнит " << event.unitId << " получил урон " << event.damage << "\n";
        }
    }

    bool createUnit(UnitFactory& factory, const string& type, int x, int y) {
        if (currentUnitsCount >= maxUnits) { cout << " Ошибка: Превышен лимит!\n"; return false; }
        for (const auto& u : units) {
            if (u->x() == x && u->y() == y) { cout << "Ошибка: Клетка (" << x << "," << y << ") занята!\n"; return false; }
        }
        auto unit = factory.createUnit(type, x, y);
        if (unit) {
            unit->subscribe(this);
            currentUnitsCount++;
            cout << "Создан юнит типа " << type << ". Лимит: " << currentUnitsCount << "/" << maxUnits << "\n";
            units.push_back(move(unit));
            return true;
        }
        return false;
    }

    void removeDeadUnits() {
        auto it = remove_if(units.begin(), units.end(), [this](const unique_ptr<Unit>& u) {
            if (!u->isAlive()) { u->unsubscribe(this); return true; }
            return false;
            });
        if (it != units.end()) units.erase(it, units.end());
    }

    Unit* getUnit(size_t index) {
        if (index < units.size()) return units[index].get();
        return nullptr;
    }

    Unit* getUnitAt(int x, int y) {
        for (auto& u : units) {
            if (u->x() == x && u->y() == y) return u.get();
        }
        return nullptr;
    }
    Unit* findUnitById(int id) {
        for (auto& u : units) {
            if (u->getId() == id) {
                return u.get();
            }
        }
        return nullptr;
    }
    int getCurrentUnits() const { return currentUnitsCount; }
    int getResources() const { return resources; }
    bool spendResources(int amount) {
        if (resources >= amount) {
            resources -= amount;
            return true;
        }
        return false;
    }
    void addResources(int amount) { resources += amount; cout << "Получено ресурсов: +" << amount << ". Всего: " << resources << "\n"; }
};