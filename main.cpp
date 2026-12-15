#include <iostream>
#include "GameFacade.h"
#include "Handlers.h"
#include "ConsoleUtils.h"

using namespace std;

int main() {
    setupConsoleUtf8();
    Base base(1000, 10, 50, 500, 1, 1);
    TerrainMap map(20, 15);

    for (int y = 0; y < 15; ++y) {
        for (int x = 0; x < 20; ++x) {
            if (x == 0 || y == 0 || x == 19 || y == 14) continue;
            int r = (x * 3 + y * 7) % 10;
            if (r < 3) map.setTerrain(x, y, make_unique<Forest>());
            else if (r < 5) map.setTerrain(x, y, make_unique<Swamp>());
            else if (r < 6) map.setTerrain(x, y, make_unique<Mountain>());
        }
    }
    GameFacade facade(base, map);

    CreateHandler createH;
    MoveHandler moveH;
    AttackHandler attackH;
    CollectHandler collectH;
    HealHandler healH;
    BuildHandler buildH;
    ResearchHandler researchH;
    DistributeHandler distributeH;
    ProduceHandler produceH;
    StatsHandler statsH;
    DrawHandler drawH;
    SetLoggerHandler setLogH;
    SetFormatHandler setFmtH;

    createH.setNext(&moveH);
    moveH.setNext(&attackH);
    attackH.setNext(&collectH);
    collectH.setNext(&healH);
    healH.setNext(&buildH);
    buildH.setNext(&researchH);
    researchH.setNext(&distributeH);
    distributeH.setNext(&produceH);
    produceH.setNext(&statsH);
    statsH.setNext(&drawH);
    drawH.setNext(&setLogH);
    setLogH.setNext(&setFmtH);

    facade.setHandlerChain(&createH);

    cout << "Введите 'помощь' для списка команд.\n\n";

    cout << "Проверка сценариев\n";
    cout << "1) Консоль + текст\n";
    facade.processInput("set_logger console");
    facade.processInput("set_format text");
    facade.processInput("создать юнита infantry в 5,5");
    facade.processInput("создать юнита archer в 6,6");
    facade.processInput("атаковать юнита 1 цель 1");

    cout << "\n2) Файл + JSON\n";
    facade.processInput("set_logger file game_log.json");
    facade.processInput("set_format json");
    facade.processInput("построить barracks в 3,3");

    cout << "\n3) Отключение логов\n";
    facade.processInput("set_logger null");
    facade.processInput("создать юнита archer в 7,7");

    cout << "\n4) Переключение форматов на лету\n";
    facade.processInput("set_logger console");
    facade.processInput("set_format csv");
    facade.processInput("лечить юнита 1 цель 2");
    facade.processInput("set_format text");
    facade.processInput("статистика");
    

    string input;

    cout << "\nРучной ввод команд\n";
    while (true) {
        cout << "\n> ";
        getline(cin, input);

        if (input == "выход") break;
        if (input == "помощь") {
            cout << "  создать юнита <type> в <x>,<y>\n";
            cout << "   (Доступны следующие типы юнитов: Мечник(infantry), Лучник(archer), Конница(cavalry))\n";
            cout << "  переместить юнита <id> в <x>,<y>\n";
            cout << "  атаковать юнита <id> цель <id>\n";
            cout << "  собрать юнита <id> из <id>\n";
            cout << "  лечить юнита <id> цель <id>\n";
            cout << "  построить <тип> в <x>,<y>\n";
            cout << "  исследовать <технология>\n";
            cout << "  распределить <кол-во> в <цель>\n";
            cout << "  произвести <тип> в <id>\n";
            cout << "  статистика\n";
            cout << "  карта\n";
            cout << "  set_logger <console|file имя|null>\n";
            cout << "  set_format <text|json|csv>\n";
            cout << "  exit\n";
            continue;
        }

        facade.processInput(input);
    }
    return 0;
}