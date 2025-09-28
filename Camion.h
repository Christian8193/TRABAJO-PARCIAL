#pragma once
#include "Vehiculo.h"

class Camion : public Vehiculo {
public:
    Camion(int x, int y) : Vehiculo(x, y, 0, 9, 3, ConsoleColor::Red) {
        if (x == 0) {
            dx = 1 + rand() % 2;
        }
        else {
            dx = -(1 + rand() % 2); 
        }
    }



    void dibujar() override {
        Console::ForegroundColor = color;

        if (dx > 0) {            
            Console::SetCursorPosition(x, y);     cout << "/TTTTTT\\";
            Console::SetCursorPosition(x, y + 1); cout << "V O  O V ";
            Console::SetCursorPosition(x, y + 2); cout << " V____V  ";
        }
        else {
            Console::SetCursorPosition(x, y);     cout << "/TTTTTT\\";
            Console::SetCursorPosition(x, y + 1); cout << "V O  O V ";
            Console::SetCursorPosition(x, y + 2); cout << " V____V  ";
        }
    }


   
};
