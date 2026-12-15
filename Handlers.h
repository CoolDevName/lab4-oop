#pragma once
#include <string>
#include "GameFacade.h"

using namespace std;

class Handler {
protected:
    Handler* next_ = nullptr;
public:
    virtual ~Handler() = default;
    void setNext(Handler* next) { next_ = next; }
    virtual bool handle(const string& cmd, GameFacade& facade) {
        if (next_) return next_->handle(cmd, facade);
        return false;
    }
};

class CreateHandler : public Handler {
public:
    bool handle(const string& cmd, GameFacade& facade) override;
};

class MoveHandler : public Handler {
public:
    bool handle(const string& cmd, GameFacade& facade) override;
};

class AttackHandler : public Handler {
public:
    bool handle(const string& cmd, GameFacade& facade) override;
};

class CollectHandler : public Handler {
public:
    bool handle(const string& cmd, GameFacade& facade) override;
};

class HealHandler : public Handler {
public:
    bool handle(const string& cmd, GameFacade& facade) override;
};

class BuildHandler : public Handler {
public:
    bool handle(const string& cmd, GameFacade& facade) override;
};

class ResearchHandler : public Handler {
public:
    bool handle(const string& cmd, GameFacade& facade) override;
};

class DistributeHandler : public Handler {
public:
    bool handle(const string& cmd, GameFacade& facade) override;
};

class ProduceHandler : public Handler {
public:
    bool handle(const string& cmd, GameFacade& facade) override;
};

class StatsHandler : public Handler {
public:
    bool handle(const string& cmd, GameFacade& facade) override;
};
class DrawHandler : public Handler { public: bool handle(const string& cmd, GameFacade& facade) override; };
class SetLoggerHandler : public Handler { public: bool handle(const string& cmd, GameFacade& facade) override; };
class SetFormatHandler : public Handler { public: bool handle(const string& cmd, GameFacade& facade) override; };