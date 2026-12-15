#include "Handlers.h"
#include "Commands.h"
#include <sstream>
#include <iostream>

using namespace std;

bool CreateHandler::handle(const string& cmd, GameFacade& facade) {
    if (cmd.find("создать юнита") == 0) {
        stringstream ss(cmd);
        string w1, w2, type, w3, pos;
        ss >> w1 >> w2 >> type >> w3 >> pos;

        size_t comma = pos.find(',');
        if (comma != string::npos) {
            int x = stoi(pos.substr(0, comma));
            int y = stoi(pos.substr(comma + 1));
            CreateCommand c(type, x, y);
            c.execute(facade);
            return true;
        }
    }
    return Handler::handle(cmd, facade);
}

bool MoveHandler::handle(const string& cmd, GameFacade& facade) {
    if (cmd.find("переместить юнита") == 0) {
        stringstream ss(cmd);
        string w1, w2, idStr, w3, pos;
        ss >> w1 >> w2 >> idStr >> w3 >> pos;

        size_t comma = pos.find(',');
        if (comma != string::npos) {
            int id = stoi(idStr);
            int x = stoi(pos.substr(0, comma));
            int y = stoi(pos.substr(comma + 1));
            MoveCommand c(id, x, y);
            c.execute(facade);
            return true;
        }
    }
    return Handler::handle(cmd, facade);
}

bool AttackHandler::handle(const string& cmd, GameFacade& facade) {
    if (cmd.find("атаковать юнита") == 0) {
        stringstream ss(cmd);
        string w1, w2, atkId, w3, tgtId;
        ss >> w1 >> w2 >> atkId >> w3 >> tgtId;
        AttackCommand c(stoi(atkId), stoi(tgtId));
        c.execute(facade);
        return true;
    }
    return Handler::handle(cmd, facade);
}

bool CollectHandler::handle(const string& cmd, GameFacade& facade) {
    if (cmd.find("собрать юнита") == 0) {
        stringstream ss(cmd);
        string w1, w2, uId, w3, rId;
        ss >> w1 >> w2 >> uId >> w3 >> rId;
        CollectCommand c(stoi(uId), stoi(rId));
        c.execute(facade);
        return true;
    }
    return Handler::handle(cmd, facade);
}

bool HealHandler::handle(const string& cmd, GameFacade& facade) {
    if (cmd.find("лечить юнита") == 0) {
        stringstream ss(cmd);
        string w1, w2, uId, w3, tId;
        ss >> w1 >> w2 >> uId >> w3 >> tId;
        HealCommand c(stoi(uId), stoi(tId));
        c.execute(facade);
        return true;
    }
    return Handler::handle(cmd, facade);
}

bool BuildHandler::handle(const string& cmd, GameFacade& facade) {
    if (cmd.find("построить") == 0) {
        stringstream ss(cmd);
        string w1, type, w2, pos;
        ss >> w1 >> type >> w2 >> pos;
        size_t comma = pos.find(',');
        if (comma != string::npos) {
            int x = stoi(pos.substr(0, comma));
            int y = stoi(pos.substr(comma + 1));
            BuildCommand c(type, x, y);
            c.execute(facade);
            return true;
        }
    }
    return Handler::handle(cmd, facade);
}

bool ResearchHandler::handle(const string& cmd, GameFacade& facade) {
    if (cmd.find("исследовать") == 0) {
        stringstream ss(cmd);
        string w1, tech;
        ss >> w1 >> tech;
        ResearchCommand c(tech);
        c.execute(facade);
        return true;
    }
    return Handler::handle(cmd, facade);
}

bool DistributeHandler::handle(const string& cmd, GameFacade& facade) {
    if (cmd.find("распределить") == 0) {
        stringstream ss(cmd);
        string w1; int amount; string w2, target;
        ss >> w1 >> amount >> w2 >> target;
        DistributeCommand c(amount, target);
        c.execute(facade);
        return true;
    }
    return Handler::handle(cmd, facade);
}

bool ProduceHandler::handle(const string& cmd, GameFacade& facade) {
    if (cmd.find("произвести") == 0) {
        stringstream ss(cmd);
        string w1, type, w2, bId;
        ss >> w1 >> type >> w2 >> bId;
        ProduceCommand c(type, stoi(bId));
        c.execute(facade);
        return true;
    }
    return Handler::handle(cmd, facade);
}

bool StatsHandler::handle(const string& cmd, GameFacade& facade) {
    if (cmd == "статистика") {
        StatsCommand c;
        c.execute(facade);
        return true;
    }
    return Handler::handle(cmd, facade);
}
bool DrawHandler::handle(const string& cmd, GameFacade& facade) {
    if (cmd == "карта") {
        DrawCommand c;
        c.execute(facade);
        return true;
    }
    return Handler::handle(cmd, facade);
}

bool SetLoggerHandler::handle(const string& cmd, GameFacade& facade) {
    if (cmd.rfind("set_logger ", 0) == 0) {
        string arg = cmd.substr(11);
        facade.logger_->setLoggerFromString(arg);
        cout << "Установлен: " << arg << "\n";
        return true;
    }
    return Handler::handle(cmd, facade);
}

bool SetFormatHandler::handle(const string& cmd, GameFacade& facade) {
    if (cmd.rfind("set_format ", 0) == 0) {
        string arg = cmd.substr(11);
        facade.logger_->setFormatterFromString(arg);
        cout << "Установлен: " << arg << "\n";
        return true;
    }
    return Handler::handle(cmd, facade);
}