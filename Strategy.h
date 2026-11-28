#pragma once
#include <string>
#include "Unit.h"

class InteractionStrategy {
public:
    virtual ~InteractionStrategy() = default;
    virtual void apply(Unit& unit) = 0;
};

class AltarStrategy : public InteractionStrategy {
public:
    void apply(Unit& unit) override {
        std::string type = unit.getType();

        if (type == "Infantry") {
            std::cout << "Алтарь даёт +5 к атаке (Пехота).\n";
            unit.addAttack(5);
        }
        else if (type == "Archer") {
            std::cout << "Алтарь лечит на 20 HP (Лучник).\n";
            unit.heal(20);
        }
        else if (type == "Cavalry") {
            std::cout << "Алтарь даёт +5 к броне (Конница).\n";
            unit.addArmor(5);
        }
        else {
            std::cout << "Алтарь даёт +2 к атаке (Неизвестный тип).\n";
            unit.addAttack(2);
        }
    }
};