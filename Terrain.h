#pragma once
#include <string>
using namespace std;

class Terrain {
public:
    virtual ~Terrain() = default;
    virtual bool isPassable() const = 0;
    virtual double getSpeedMultiplier() const = 0;
    virtual int getDefenseBonus() const = 0;
    virtual string getName() const = 0;
};

class Plain : public Terrain {
public:
    bool isPassable() const override { return true; }
    double getSpeedMultiplier() const override { return 1.0; }
    int getDefenseBonus() const override { return 0; }
    string getName() const override { return "Равнина"; }
};

class Forest : public Terrain {
public:
    bool isPassable() const override { return true; }
    double getSpeedMultiplier() const override { return 0.5; }
    int getDefenseBonus() const override { return 5; }
    string getName() const override { return "Лес"; }
};

class Swamp : public Terrain {
public:
    bool isPassable() const override { return true; }
    double getSpeedMultiplier() const override { return 0.2; }
    int getDefenseBonus() const override { return 0; }
    string getName() const override { return "Болото"; }
};

class Mountain : public Terrain {
public:
    bool isPassable() const override { return false; }
    double getSpeedMultiplier() const override { return 0.0; }
    int getDefenseBonus() const override { return 10; }
    string getName() const override { return "Горы"; }
};