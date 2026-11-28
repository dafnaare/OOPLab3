#include <iostream>
#include <limits>
#include <memory>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <string>
#include <sstream>

#include "Color.h"
#include "ConsoleUtils.h" 
#include "Unit.h"
#include "GameField.h"
#include "UnitFactory.h"
#include "Base.h"
#include "NeutralObject.h"
#include "GameFacade.h"

int getIntInput() {
    int value;
    while (!((std::cin >> value) && (value >= 0))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка ввода. Введите неотрицательное целое число: ";
    }
    return value;
}

int inputXY(int maxCoord) {
    int coord = getIntInput();
    while (!(coord >= 0 && coord <= maxCoord)) {
        std::cout << "Ошибка ввода. Введите координату от 0 до " << maxCoord << ": ";
        coord = getIntInput();
    }
    return coord;
}

void updateField(GameField& field) {
    system("cls");
    std::cout << "========================================\n";
    std::cout << "           ТЕКУЩЕЕ ПОЛЕ\n";
    std::cout << "========================================\n";
    field.print();
}

void runDemoScenarios() {
    system("cls");
    std::cout << "========================================\n";
    std::cout << "   ДЕМОНСТРАЦИОННЫЕ СЦЕНАРИИ (ЛАБА 3)\n";
    std::cout << "========================================\n\n";

    std::cout << "--- Инициализация игры ---\n";
    GameField field(8, 8, 20);
    YourArmyFactory myFactory;
    EnemiesFactory enemyFactory;

    Base myBase(0, 7, 9, 10);
    Base enemyBase(7, 0, 12, 10);

    field.placeBase(&myBase, myBase.getX(), myBase.getY());
    field.placeBase(&enemyBase, enemyBase.getX(), enemyBase.getY());

    GameFacade facade(field, myBase, enemyBase, myFactory, enemyFactory);

    int fieldStartY = 12;
    facade.setFieldStartY(fieldStartY);

    std::cout << "Поле создано (8x8). Базы расставлены.\n";
    std::cout << "Нажмите Enter, чтобы увидеть поле и начать сценарии...\n";
    std::cin.get();

    auto showCommand = [&](const std::string& cmd, const std::string& description) {
        system("cls");
        std::cout << "========================================\n";
        std::cout << "   ДЕМОНСТРАЦИОННЫЕ СЦЕНАРИИ (ЛАБА 3)\n";
        std::cout << "========================================\n";
        std::cout << description << "\n\n";

        gotoxy(0, fieldStartY);
        field.print();

        int commandY = fieldStartY + field.getHeight() + 2;
        gotoxy(0, commandY);
        std::cout << "> " << cmd << "\n";

        gotoxy(0, commandY + 1);
        facade.processInput(cmd);

        gotoxy(0, commandY + 5);
        std::cout << "Нажмите Enter для продолжения...";
        std::cin.get();
        };

    showCommand("create unit swordsman at 1,6", "СЦЕНАРИЙ 1: Создание юнита (Мечник)");
    showCommand("create unit archer at 1,5", "СЦЕНАРИЙ 1: Создание юнита (Лучник)");

    field.placeObject(std::make_unique<Chest>(), 3, 6);

    showCommand("move unit 1 to 2,6", "СЦЕНАРИЙ 2: Перемещение мечника (ID 1)");
    showCommand("move unit 1 to 3,6", "СЦЕНАРИЙ 2: Перемещение на сундук (Ресурсы!)");

    showCommand("create unit swordsman at 4,6", "СЦЕНАРИЙ 3: Создание врага (Красный мечник)");
    showCommand("attack unit 1 target 2", "СЦЕНАРИЙ 3: Атака врага (ID 2)");

    showCommand("fly away", "ОШИБКА 1: Неизвестная команда");
    showCommand("create unit dragon at 1,1", "ОШИБКА 2: Неверный тип юнита");
    showCommand("move unit 1 to 3,6", "ОШИБКА 3: Повторное наступление на пустую клетку");
    showCommand("build academy at 2,2", "ОШИБКА 4: Нехватка ресурсов");
    showCommand("create unit swordsman at 1,6", "ОШИБКА 5: Занятая клетка");

    system("cls");
    std::cout << "=== ПРОВЕРКА ПАТТЕРНОВ ===\n";
    std::cout << "1. Фасад: Мы вводим текстовые команды, которые идут в GameFacade::processInput.\n";
    std::cout << "2. Цепочка: Команды проходят через CreateHandler, MoveHandler и т.д.\n";
    std::cout << "3. Команда: Каждое действие инкапсулировано в объект (CreateUnitCommand и т.д.).\n";
    std::cout << "4. Посредник: GameMediator связывает поле, базы и юнитов.\n\n";

    std::cout << "Демонстрация завершена. Нажмите Enter для выхода в меню...\n";
    std::cin.get();
}


void playGame(GameField& field, YourArmyFactory& myFactory, EnemiesFactory& enemyFactory, Base& myBase, Base& enemyBase) {
    GameFacade facade(field, myBase, enemyBase, myFactory, enemyFactory);

    int fieldStartY = 6;
    int inputY = 0;

    drawGameHeader(myBase, enemyBase, fieldStartY, inputY, field.getHeight());
    drawFullField(field, fieldStartY);

    int outputY = inputY + 2;

    facade.setFieldStartY(fieldStartY);

    std::string input;
    while (true) {
        gotoxy(0, inputY);
        std::cout << "                                                                                ";
        gotoxy(0, inputY);

        if (facade.getIsBlueTurn()) {
            setColor(9, 0);
            std::cout << "[СИНИЕ] >> ";
        }
        else {
            setColor(12, 0);
            std::cout << "[КРАСНЫЕ] >> ";
        }
        setColor(7, 0);

        std::getline(std::cin, input);

        if (input == "exit") break;
        if (input.empty()) continue;

        clearOutputArea(outputY, 10);
        gotoxy(0, outputY);

        facade.processInput(input);

        gotoxy(0, inputY);
    }
}


void gameLoop(GameField& field, YourArmyFactory& myFactory, EnemiesFactory& enemyFactory) {
    int choice = 0;

    std::unique_ptr<Base> myBase = std::make_unique<Base>(0, field.getHeight() - 1, 9, field.getMaxUnits());
    std::unique_ptr<Base> enemyBase = std::make_unique<Base>(field.getWidth() - 1, 0, 12, field.getMaxUnits());

    field.placeBase(myBase.get(), myBase->getX(), myBase->getY());
    field.placeBase(enemyBase.get(), enemyBase->getX(), enemyBase->getY());

    while (choice != 10) {
        updateField(field);

        std::cout << "\n========================================\n";
        std::cout << "           ЧТО ХОТИТЕ СДЕЛАТЬ?\n";
        std::cout << "========================================\n";
        std::cout << "1. Добавить своего юнита (синий)\n";
        std::cout << "2. Добавить врага (красный)\n";
        std::cout << "3. Переместить юнита (вручную)\n";
        std::cout << "4. Удалить юнита\n";
        std::cout << "5. Показать подробную информацию обо всех юнитах\n";
        std::cout << "6. Скопировать поле (Демонстрация глубокого копирования)\n";
        std::cout << "7. Запустить сценарии использования\n";
        std::cout << "8. Добавить нейтральные объекты на поле\n";
        std::cout << "9. Начать игру (командный режим)\n";
        std::cout << "10. Выход\n";
        std::cout << "Выберите действие: ";

        choice = getIntInput();

        switch (choice) {
        case 1:
        case 2: {
            int type, x, y;
            std::cout << "\nВыберите тип юнита:\n";
            std::cout << "1. Мечник (S)\n2. Копейщик (P)\n3. Легкий лучник (L)\n4. Тяжелый лучник (H)\n5. Катафракт (C)\n6. Легкий наездник (R)\n";
            std::cout << "Ваш выбор: ";
            type = getIntInput();

            if (type < 1 || type > 6) {
                std::cout << "Неверный тип юнита!\n";
            }
            else {
                std::cout << "Введите координату X: "; x = inputXY(field.getWidth() - 1);
                std::cout << "Введите координату Y: "; y = inputXY(field.getHeight() - 1);

                Base* targetBase = (choice == 1) ? myBase.get() : enemyBase.get();
                const ArmyFactory& factory = (choice == 1) ? static_cast<const ArmyFactory&>(myFactory) : static_cast<const ArmyFactory&>(enemyFactory);

                try {
                    auto unit = targetBase->createUnit(factory, type);
                    if (unit) field.addUnit(std::move(unit), x, y);
                }
                catch (const std::exception& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
            }
            field.removeDeadUnits();
            system("pause");
            break;
        }
        case 3: {
            int fx, fy, tx, ty;
            std::cout << "\nОткуда переместить? X и Y: ";
            fx = inputXY(field.getWidth() - 1); fy = inputXY(field.getHeight() - 1);
            std::cout << "Куда переместить? X и Y: ";
            tx = inputXY(field.getWidth() - 1); ty = inputXY(field.getHeight() - 1);
            try {
                field.gameMoveUnit(fx, fy, tx, ty);
                std::cout << "Юнит перемещен!\n";
            }
            catch (const std::exception& e) {
                std::cout << "Ошибка: " << e.what() << "\n";
            }
            field.removeDeadUnits();
            system("pause");
            break;
        }
        case 4: {
            int x, y;
            std::cout << "\nВведите координаты юнита для удаления X и Y: ";
            x = inputXY(field.getWidth() - 1); y = inputXY(field.getHeight() - 1);
            field.removeUnit(x, y);
            std::cout << "Юнит удален.\n";
            system("pause");
            break;
        }
        case 5: {
            std::cout << "\n--- Юниты на поле ---\n";
            for (auto it = field.begin(); it != field.end(); ++it) {
                std::cout << "Клетка (" << it->x << "," << it->y << "): ";
                it->unit->printInfo();
                std::cout << "\n";
            }
            system("pause");
            break;
        }
        case 6: {
            std::cout << "\nСоздаем копию поля...\n";
            GameField copyField = field;
            field.removeUnit(0, 0);
            std::cout << "\n=== ОРИГИНАЛ ===\n"; field.print();
            std::cout << "\n=== КОПИЯ ===\n"; copyField.print();
            system("pause");
            break;
        }
        case 7: {
            runDemoScenarios();
            break;
        }
        case 8: {
            int chests, traps, altars, springs;
            int maxPerType = (field.getWidth() * field.getHeight()) / 4 - 1;

            std::cout << "\nМаксимум объектов каждого типа: " << maxPerType << "\n";
            std::cout << "Сколько сундуков создать? "; chests = getIntInput();
            std::cout << "Сколько ловушек создать? "; traps = getIntInput();
            std::cout << "Сколько алтарей создать? "; altars = getIntInput();
            std::cout << "Сколько источников создать? "; springs = getIntInput();

            if (chests > maxPerType || traps > maxPerType || altars > maxPerType || springs > maxPerType) {
                std::cout << "Ошибка: Превышено максимальное количество объектов!\n";
                system("pause");
                break;
            }

            auto placeRandom = [&](std::unique_ptr<NeutralObject> obj) {
                int attempts = 0;
                while (attempts < 1000) {
                    int rx = rand() % field.getWidth();
                    int ry = rand() % field.getHeight();
                    try { field.placeObject(std::move(obj), rx, ry); return true; }
                    catch (...) {}
                    attempts++;
                }
                return false;
                };

            for (int i = 0; i < chests; ++i) placeRandom(std::make_unique<Chest>());
            for (int i = 0; i < traps; ++i) placeRandom(std::make_unique<Trap>());
            for (int i = 0; i < altars; ++i) placeRandom(std::make_unique<Altar>());
            for (int i = 0; i < springs; ++i) placeRandom(std::make_unique<Spring>());

            std::cout << "Объекты успешно добавлены на поле!\n";
            system("pause");
            break;
        }
        case 9: {
            playGame(field, myFactory, enemyFactory, *myBase, *enemyBase);
            break;
        }
        case 10:
            std::cout << "Выход из программы...\n";
            break;
        default:
            std::cout << "Неверный выбор. Попробуйте снова.\n";
            system("pause");
            break;
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));

    system("cls");
    std::cout << "========================================\n";
    std::cout << "      ДОБРО ПОЖАЛОВАТЬ В ИГРУ\n";
    std::cout << "========================================\n";

    int w, h, maxU;
    std::cout << "Введите ширину поля: "; w = getIntInput();
    std::cout << "Введите высоту поля: "; h = getIntInput();
    std::cout << "Введите максимальное количество юнитов: "; maxU = getIntInput();

    while (!(w > 0 && h > 0 && maxU >= 0 && maxU <= (w * h))) {
        setColor(12, 0);
        std::cout << "Ошибка ввода (возможно, одна из характеристик <= 0 или максимум юнитов больше, чем мест на поле)\n";
        setColor(7, 0);
        std::cout << "Введите ширину поля: "; w = getIntInput();
        std::cout << "Введите высоту поля: "; h = getIntInput();
        std::cout << "Введите максимальное количество юнитов: "; maxU = getIntInput();
    }

    GameField field(w, h, maxU);
    YourArmyFactory myFactory;
    EnemiesFactory enemyFactory;

    gameLoop(field, myFactory, enemyFactory);

    return 0;
}