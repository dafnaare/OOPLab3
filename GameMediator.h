#pragma once
#include "GameField.h"
#include "Base.h"
#include "UnitFactory.h"
#include "ConsoleUtils.h"
#include "BuildingFactory.h"

class GameMediator {
private:
    GameField& field;
    Base& myBase;
    Base& enemyBase;
    YourArmyFactory& myFactory;
    EnemiesFactory& enemyFactory;

    int fieldStartY = 6;

    bool isBlueTurn = true;

public:
    GameMediator(GameField& f, Base& mb, Base& eb, YourArmyFactory& mf, EnemiesFactory& ef)
        : field(f), myBase(mb), enemyBase(eb), myFactory(mf), enemyFactory(ef) {
    }

    bool getIsBlueTurn() const { return isBlueTurn; }

    void setFieldStartY(int y) { fieldStartY = y; }

    void endTurn() {
        isBlueTurn = !isBlueTurn;
    }

    void createUnit(int baseColor, int type, int x, int y) {
        Base& targetBase = (baseColor == 9) ? myBase : enemyBase;
        const ArmyFactory& factory = (baseColor == 9) ? static_cast<const ArmyFactory&>(myFactory) : static_cast<const ArmyFactory&>(enemyFactory);

        auto unit = targetBase.createUnit(factory, type);
        if (unit) {
            try {
                field.addUnit(std::move(unit), x, y);
                std::cout << "Юнит создан и размещён на (" << x << "," << y << ")\n";

                drawCell(field, x, y, fieldStartY);
                drawBases(myBase, enemyBase);
            }
            catch (const std::exception& e) {
                std::cout << "Ошибка размещения: " << e.what() << "\n";
            }
        }
    }

    void moveUnit(int unitId, int x, int y) {
        Unit* u = field.findUnitById(unitId);
        if (!u) { std::cout << "Юнит с ID " << unitId << " не найден.\n"; return; }

        int fx, fy;
        field.getUnitCoordinates(u, fx, fy);

        try {
            field.gameMoveUnit(fx, fy, x, y);
            std::cout << "Юнит перемещён.\n";

            drawCell(field, fx, fy, fieldStartY);
            drawCell(field, x, y, fieldStartY);
            drawBases(myBase, enemyBase);

            Unit* uAfterMove = field.findUnitById(unitId);
            if (!uAfterMove) {
                endTurn();
                return;
            }

            if (uAfterMove->getMovementPoints() <= 0) {
                uAfterMove->resetMovement();
                endTurn();
            }
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка перемещения: " << e.what() << "\n";
        }
    }

    void attackUnit(int attackerId, int targetId) {
        Unit* attacker = field.findUnitById(attackerId);
        Unit* target = field.findUnitById(targetId);

        if (!attacker || !target) {
            std::cout << "Ошибка: один из юнитов не найден.\n";
            return;
        }

        if (attacker->getColor() == target->getColor()) {
            std::cout << "Ошибка: нельзя атаковать своих!\n";
            return;
        }

        int ax, ay, tx, ty;
        field.getUnitCoordinates(attacker, ax, ay);
        field.getUnitCoordinates(target, tx, ty);
        int dist = std::abs(ax - tx) + std::abs(ay - ty);

        if (dist > attacker->getAttackRange()) {
            std::cout << "Ошибка: цель слишком далеко (дистанция " << dist
                << ", а дальность атаки " << attacker->getAttackRange() << ").\n";
            return;
        }

        int damage = attacker->getAttack();
        std::cout << "[" << attacker->getName() << "] атакует [" << target->getName()
            << "] на " << damage << " урона!\n";

        target->takeDamage(damage);

        if (target->getHealth() == 0) {
            std::cout << "Юнит [" << target->getName() << "] погиб!\n";
            if (target->getOwnerBase()) {
                target->getOwnerBase()->onUnitDeath(target);
            }
            field.removeDeadUnits();

            drawCell(field, tx, ty, fieldStartY);
            drawBases(myBase, enemyBase);
        }
    }

    void build(const std::string& type, int x, int y) {
        int color = isBlueTurn ? 9 : 12;
        Base& base = (color == 9) ? myBase : enemyBase;

        auto newBuilding = BuildingFactory::createBuilding(type, color, x, y);
        if (!newBuilding) {
            std::cout << "Ошибка: неизвестный тип здания. Доступны: hospital, academy.\n";
            return;
        }

        int cost = newBuilding->getCost();
        if (base.getResources() < cost) {
            std::cout << "Ошибка: недостаточно ресурсов! Нужно " << cost
                << ", а у вас " << base.getResources() << ".\n";
            return;
        }

        try {
            field.placeBuilding(std::move(newBuilding), x, y);

            base.spendResources(cost);

            std::cout << "Построено здание: " << type << " на (" << x << "," << y << ").\n";
            std::cout << "Осталось ресурсов: " << base.getResources() << "\n";

            drawCell(field, x, y, fieldStartY);
            drawBases(myBase, enemyBase);
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка строительства: " << e.what() << "\n";
        }
    }

    void printStats() {
        std::cout << "\n--- Юниты на поле ---\n";
        for (auto it = field.begin(); it != field.end(); ++it) {
            std::cout << "Клетка (" << it->x << "," << it->y << "): ";
            it->unit->printInfo();
            std::cout << "\n";
        }
        std::cout << "\n--- Здания на поле ---\n";
        int buildingCount = 0;
        for (int y = 0; y < field.getHeight(); ++y) {
            for (int x = 0; x < field.getWidth(); ++x) {
                if (field.hasBuilding(x, y)) {
                    field.printBuildingInfo(x, y);
                    buildingCount++;
                }
            }
        }
        if (buildingCount == 0) std::cout << "Нет зданий.\n";
    }
};