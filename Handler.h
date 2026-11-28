#pragma once
#include <string>
#include <iostream>
#include <sstream>
#include "Command.h"

class Handler {
protected:
    Handler* next = nullptr;
public:
    virtual ~Handler() = default;
    void setNext(Handler* n) { next = n; }
    virtual void handle(const std::string& cmd, GameMediator& mediator) = 0;
};

class CreateHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        std::stringstream ss(cmd);
        std::string w1, w2, typeStr, w3, coords;
        ss >> w1 >> w2 >> typeStr >> w3 >> coords;

        if (w1 == "create" && w2 == "unit") {
            size_t comma = coords.find(',');
            int x = std::stoi(coords.substr(0, comma));
            int y = std::stoi(coords.substr(comma + 1));

            int type = 0;
            if (typeStr == "swordsman") type = 1;
            else if (typeStr == "pikeman") type = 2;
            else if (typeStr == "lightarcher") type = 3;
            else if (typeStr == "heavyarcher") type = 4;
            else if (typeStr == "cataphract") type = 5;
            else if (typeStr == "rider") type = 6;

            int baseColor = mediator.getIsBlueTurn() ? 9 : 12;

            if (type > 0) {
                CreateUnitCommand cmdObj(baseColor, type, x, y);
                cmdObj.execute(mediator);
                mediator.endTurn();
            }
            else {
                std::cout << "Ошибка: неизвестный тип юнита. Введите help.\n";
            }
        }
        else if (next) next->handle(cmd, mediator);
    }
};

class MoveHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        std::stringstream ss(cmd);
        std::string w1, w2, idStr, w3, coords;
        ss >> w1 >> w2 >> idStr >> w3 >> coords;

        if (w1 == "move" && w2 == "unit") {
            int id = std::stoi(idStr);
            size_t comma = coords.find(',');
            int x = std::stoi(coords.substr(0, comma));
            int y = std::stoi(coords.substr(comma + 1));

            MoveUnitCommand cmdObj(id, x, y);
            cmdObj.execute(mediator);
        }
        else if (next) next->handle(cmd, mediator);
    }
};

class AttackHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        std::stringstream ss(cmd);
        std::string w1, w2, idStr, w3, targetStr;
        ss >> w1 >> w2 >> idStr >> w3 >> targetStr;

        if (w1 == "attack" && w2 == "unit") {
            int unitId = std::stoi(idStr);
            int targetId = std::stoi(targetStr);
            AttackCommand cmdObj(unitId, targetId);
            cmdObj.execute(mediator);

            mediator.endTurn();
        }
        else if (next) next->handle(cmd, mediator);
    }
};

class BuildHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        std::stringstream ss(cmd);
        std::string w1, typeStr, w2, coords;

        ss >> w1 >> typeStr >> w2 >> coords;

        if (w1 == "build") {
            if (typeStr != "hospital" && typeStr != "academy") {
                std::cout << "Ошибка: неизвестный тип здания. Доступны: hospital, academy.\n";
                return;
            }

            size_t comma = coords.find(',');
            int x = std::stoi(coords.substr(0, comma));
            int y = std::stoi(coords.substr(comma + 1));

            BuildCommand cmdObj(typeStr, x, y);
            cmdObj.execute(mediator);
        }
        else if (next) next->handle(cmd, mediator);
    }
};

class StatsHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        if (cmd == "stats") {
            StatsCommand c; c.execute(mediator);
        }
        else if (next) next->handle(cmd, mediator);
    }
};

class EndTurnHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        if (cmd == "end") {
            mediator.endTurn();
        }
        else if (next) next->handle(cmd, mediator);
    }
};

class HelpHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        if (cmd == "help") {
            std::cout << "=== СПРАВКА ===\n";
            std::cout << "create unit <type> at <x>,<y>  (types: swordsman, pikeman, lightarcher, heavyarcher, cataphract, rider)\n";
            std::cout << "move unit <id> to <x>,<y>\n";
            std::cout << "attack unit <id> target <id>\n";
            std::cout << "build <type> at <x>,<y>  (types: hospital, academy)\n";
            std::cout << "stats  (информация о юнитах)\n";
            std::cout << "end  (закончить ход)\n";
            std::cout << "help\n";
        }
        else if (next) {
            next->handle(cmd, mediator);
        }
        else {
            std::cout << "Неизвестная команда. Введите help.\n";
        }
    }
};