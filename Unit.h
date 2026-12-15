#pragma once
#include <string>
#include <memory>
#include <vector>
#include <algorithm>
#include <utility>
#include <chrono>
#include "Health.h"
#include "Armor.h"
#include "Attack.h"
#include "Observer.h"

using namespace std;

class Terrain;

class Unit : public IObservable {
protected:
    int x_, y_;
    Health health_;
    Armor armor_;
    Attack attack_;
    string name_;
    int id_;
    bool isDestroyed_;
    vector<IObserver*> observers;

    static int global_id;

    void setPosition(int x, int y) { x_ = x; y_ = y; }

public:
    Unit(string name, int x, int y, Health h, Armor a, Attack atk);
    virtual ~Unit() = default;

    virtual void move(int dx, int dy, int maxW, int maxH, Terrain* terrain) = 0;
    virtual string type() const = 0;
    virtual unique_ptr<Unit> clone() const = 0;

    int x() const { return x_; }
    int y() const { return y_; }
    int getId() const { return id_; }
    const string& name() const { return name_; }
    int getHealth() const { return health_.getValue(); }
    int getArmor() const { return armor_.getValue(); }
    int getAttack() const { return attack_.getValue(); }

    bool isAlive() const { return !health_.isZero(); }
    bool isDestroyed() const { return isDestroyed_; }

    void takeDamage(int dmg);
    void heal(int amount) { health_.increase(amount); }

    void buffArmor(int amount) {
        armor_ = Armor(armor_.getValue() + amount);
    }
    void buffAttack(int amount) {
        attack_ = Attack(attack_.getValue() + amount);
    }

    void attackUnit(Unit& target);

    void subscribe(IObserver* obs) override { observers.push_back(obs); }
    void unsubscribe(IObserver* obs) override {
        observers.erase(remove(observers.begin(), observers.end(), obs), observers.end());
    }
    void notify(const UnitEvent& event) override {
        for (auto* obs : observers) obs->onUnitEvent(event);
    }

    string info() const;
};