#pragma once
#include "Strategy.h"
#include "ILogger.h"
#include <memory>
#include <string>

using namespace std;

class Unit;
class Base;

class NeutralObject {
protected:
    IInteractionStrategy* strategy;
public:
    NeutralObject(IInteractionStrategy* s = nullptr) : strategy(s) {}
    virtual ~NeutralObject() = default;
    virtual void interact(Unit& unit, Base& base, shared_ptr<ILogger> logger) = 0;
    virtual string getName() const = 0;
};

class TreasureChest : public NeutralObject {
public:
    void interact(Unit& unit, Base& base, shared_ptr<ILogger> logger) override;
    string getName() const override { return "TreasureChest"; }
};

class Trap : public NeutralObject {
public:
    void interact(Unit& unit, Base& base, shared_ptr<ILogger> logger) override;
    string getName() const override { return "Trap"; }
};

class EnergySource : public NeutralObject {
public:
    void interact(Unit& unit, Base& base, shared_ptr<ILogger> logger) override;
    string getName() const override { return "EnergySource"; }
};

class Altar : public NeutralObject {
public:
    void interact(Unit& unit, Base& base, shared_ptr<ILogger> logger) override;
    string getName() const override { return "Altar"; }
};