#pragma once
#include <iostream>
using namespace std;
using namespace System;
using namespace System::Drawing;

class Vehiculo {
protected:
    int x, y;           // posición
    int dx;             // velocidad + dirección (ej: -2 o +2)
    int ancho, alto;    // dimensiones para hitbox
    bool activo;
    ConsoleColor color;

public:

    Vehiculo(int x, int y, int dx, int w, int h, ConsoleColor c) {
        this->x = (x<10)?10:x;
        this->y = y;
        this->dx = dx;     // puede ser negativo (izq) o positivo (der)
        this->ancho = w;
        this->alto = h;
        this->color = c;
        this->activo = true;
    }

    virtual ~Vehiculo() {}
    void mover() {
        if (!activo) return;
        borrar();
        x += dx;

        // Si se sale del rango visible
        if (x < 10 || x + ancho >= 80) {
            activo = false;
            return;
        }
    }

    void borrar()  {
        for (int i = 0; i < alto; i++) {
            Console::SetCursorPosition(x, y + i);
            cout << string(ancho, ' ');
        }
    }

    virtual void dibujar() = 0;  // cada hijo se dibuja distinto
    
    
    bool isActivo() { return activo; }

    Rectangle getRectangle() {
        return Rectangle(x, y, ancho, alto);
    }

    static void dibujarLineaInicio(int altoConsola) {
        for (int i = 0; i < altoConsola; i++) {
            Console::SetCursorPosition(10, i);
            cout << "|";
        }
    }

    static void dibujarLineaFinal(int altoConsola, int anchoConsola) {
        for (int i = 0; i < altoConsola; i++) {
            Console::SetCursorPosition(anchoConsola - 1, i);
            cout << "|";
        }
    }
};
