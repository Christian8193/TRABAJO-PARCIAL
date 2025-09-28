#pragma once
#include <iostream>
using namespace std;
using namespace System;
using namespace System::Drawing;

class Persona {
private:
    int x, y;
    int ancho, alto;
    ConsoleColor color;

public:
    Persona(int px, int py) {
        x = px;
        y = py;
        ancho = 5;
        alto = 3;
        color = ConsoleColor::Green;
    }

    void dibujar() {   // 🔹 renombrado de mostrar() → dibujar()
        Console::ForegroundColor = color;
        Console::SetCursorPosition(x, y);     Console::Write("(0 0)");
        Console::SetCursorPosition(x, y + 1); Console::Write(" /|\\");
        Console::SetCursorPosition(x, y + 2); Console::Write(" / \\");
    }

    void borrar() {
        Console::ForegroundColor = ConsoleColor::Black;         
        Console::SetCursorPosition(x, y);     Console::Write("     ");
        Console::SetCursorPosition(x, y + 1); Console::Write("     ");
        Console::SetCursorPosition(x, y + 2); Console::Write("     ");
    }

    void mover(char tecla) {
        borrar();
        if (tecla == 'w' && y > 0) y--;
        else if (tecla == 's' && y < 24) y++;
        else if (tecla == 'a' && x > 0) x--;
        else if (tecla == 'd' && x < 78) x++;
    }

    // Getters
    int getX() { return x; }
    int getY() { return y; }

    // Setters
    void setX(int px) { x = px; }
    void setY(int py) { y = py; }

    Rectangle getRectangle() {
        return Rectangle(x, y, ancho, alto);
    }
};
