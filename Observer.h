#pragma once
#include <string>
using namespace std;

struct UnitEvent {
    string type;
    int unitId;
    int damage;
    long long timestamp;
};

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void onUnitEvent(const UnitEvent& event) = 0;
};

class IObservable {
public:
    virtual ~IObservable() = default;
    virtual void subscribe(IObserver* obs) = 0;
    virtual void unsubscribe(IObserver* obs) = 0;
    virtual void notify(const UnitEvent& event) = 0;
};