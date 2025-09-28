#pragma once
#include "Vehiculo.h"

class Bicicleta : public Vehiculo {
public:
    Bicicleta(int x, int y) : Vehiculo(x, y, 0, 9, 2, ConsoleColor::Cyan) {
        if (x == 0) {
            dx = 1 + rand() % 2;    // aparece a la izquierda → se mueve a la derecha (velocidad 1 o 2)
        }
        else {
            dx = -(1 + rand() % 2); // aparece a la derecha → se mueve a la izquierda (velocidad -1 o -2)
        }
    }



    void dibujar() override {
        Console::ForegroundColor = color;
        if (dx > 0) { // derecha
            Console::SetCursorPosition(x, y);     cout << "//TT\\";
            Console::SetCursorPosition(x, y + 1); cout << "(o)(o)";
        }
        else { // izquierda
            Console::SetCursorPosition(x, y);     cout << "//TT\\";
            Console::SetCursorPosition(x, y + 1); cout << "(o)(o)";
        }
    }

    
};
