#pragma once
#define NOMINMAX
#include <windows.h>
#include <iostream>
#include "Color.h"
#include "GameField.h"
#include "Base.h"


inline void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

inline void clearLine(int y) {
    gotoxy(0, y);
    std::cout << "                                                                                                        ";
    gotoxy(0, y);
}


inline void drawCell(GameField& field, int x, int y, int fieldStartY) {
    int consoleX = x * 3;
    int consoleY = fieldStartY + y;

    char symbol = '.';
    int color = 7;
    field.getCellCharAndColor(x, y, symbol, color);

    gotoxy(consoleX, consoleY);
    setColor(color, 0);
    std::cout << " " << symbol << " ";
    setColor(7, 0);
}

inline void drawFullField(GameField& field, int fieldStartY) {
    gotoxy(0, fieldStartY);
    field.print();
}

inline void drawGameHeader(Base& myBase, Base& enemyBase, int& fieldStartY, int& inputY, int fieldHeight) {
    system("cls");

    std::cout << "B - база, S/P/L/H/C/R - юниты, ";
    setColor(14, 0);
    std::cout << "$";
    setColor(7, 0);
    std::cout << " - сундук, ";
    setColor(12, 0);
    std::cout << "#";
    setColor(7, 0);
    std::cout << " - ловушка, ";
    setColor(13, 0);
    std::cout << (char)30;
    setColor(7, 0);
    std::cout << " - алтарь, ";
    setColor(11, 0);
    std::cout << (char)31;
    setColor(7, 0);
    std::cout << " - источник\n";
    myBase.printInfo();
    enemyBase.printInfo();
    std::cout << "(координаты начинаются с 0)\n";
    std::cout << "(введите 'help' для списка команд, 'exit' для выхода)\n";

    fieldStartY = 6;
    inputY = fieldStartY + fieldHeight + 1;
}

inline void drawBases(Base& myBase, Base& enemyBase) {
    clearLine(1);
    clearLine(2);
    gotoxy(0, 1);
    myBase.printInfo();
    enemyBase.printInfo();
}

inline void clearOutputArea(int outputY, int lines = 10) {
    for (int i = 0; i < lines; ++i) {
        clearLine(outputY + i);
    }
}
