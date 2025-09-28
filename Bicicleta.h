#pragma once
#include "Vehiculo.h"

class Bicicleta : public Vehiculo {
public:
    Bicicleta(int x, int y) : Vehiculo(x, y, 0, 9, 2, ConsoleColor::Cyan) {
        if (x == 0) {
            dx = 1 + rand() % 2;    
        }
        else {
            dx = -(1 + rand() % 2); 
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
