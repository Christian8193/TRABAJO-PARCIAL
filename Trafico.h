#pragma once
#include <iostream>
#include <vector>
#include <conio.h>
#include <ctime>

#include "Persona.h"
#include "Camion.h"
#include "Bicicleta.h"

using namespace std;
using namespace System;
using namespace System::Drawing;

class Trafico {
private: 
    static const int ANCHO = 80;
    static const int ALTO = 25;

    static const int CAMION_W = 14;
    static const int BICICLETA_W = 9;

    Persona* persona;
    vector<Vehiculo*> vehiculos;
    int intentos;
    bool terminado;

    void dibujarLineaInicio() {
        Vehiculo::dibujarLineaInicio(ALTO);
    }

    void dibujarLineaFinal() {
        Vehiculo::dibujarLineaFinal(ALTO, ANCHO);
    }

public:
    Trafico() {
        srand((unsigned)time(NULL));
        intentos = 3;
        terminado = false;
        persona = new Persona(1, 1);
    }

    ~Trafico() {
        delete persona;
        for (Vehiculo* v : vehiculos) delete v;
    }

    // -------------------------------
    // Generar un vehículo aleatorio
    // -------------------------------
    void generarVehiculo() {
        int tipo = rand() % 2;              // 0 = Camion, 1 = Bicicleta
        int fila = 5 + rand() % (ALTO - 10); // posición vertical aleatoria (fila)
        int lado = rand() % 2;              // 0 = izquierda, 1 = derecha


        if (tipo == 0) {
            int xIni = (lado == 0 ? 0 : ANCHO - CAMION_W);
            vehiculos.push_back(new Camion(xIni, fila));
        }
        else {
            int xIni = (lado == 0 ? 0 : ANCHO - BICICLETA_W);
            vehiculos.push_back(new Bicicleta(xIni, fila));
        }
    }

    // -------------------------------
    // Mover persona
    // -------------------------------
    void moverPersona() {
        if (_kbhit()) {
            char tecla = _getch();
            persona->mover(tecla);
            if (tecla == 27) terminado = true; // ESC
        }
    }

    // -------------------------------
    // Mover y dibujar vehículos
    // -------------------------------
    void moverVehiculos() {
        for (Vehiculo* v : vehiculos) v->mover();
    }

    void dibujarVehiculos() {
        for (Vehiculo* v : vehiculos)
            if (v->isActivo()) v->dibujar();
    }

    void eliminarVehiculos() {
        vehiculos.erase(
            remove_if(vehiculos.begin(), vehiculos.end(),
                [](Vehiculo* v) { return !v->isActivo(); }),
            vehiculos.end());
    }

    // -------------------------------
    // Detectar accidente de tráfico
    // -------------------------------
    void detectarAccidente() {
        for (Vehiculo* v : vehiculos) {
            if (!v->isActivo()) continue;
            if (v->getRectangle().IntersectsWith(persona->getRectangle())) {
                intentos--;
                persona->setX(1);
                persona->setY(1);

                if (intentos <= 0) {
                    terminado = true;
                    Console::SetCursorPosition(ANCHO / 2 - 5, ALTO / 2);
                    cout << "GAME OVER";
                }
                break;
            }
        }
    }

    // -------------------------------
    // Detectar cruce exitoso
    // -------------------------------
    void cruzarPista() {
        if (persona->getY() >= ALTO - 1) {
            terminado = true;
            Console::SetCursorPosition(ANCHO / 2 - 5, ALTO / 2);
            cout << "¡GANASTE!";
        }
    }


    // -------------------------------
    // Mostrar información
    // -------------------------------
    void mostrarInformacion() {
        system("cls");
        Console::SetCursorPosition(ANCHO - 1, ALTO - 1);
        cout << "[META]";
        persona->dibujar();
        Console::SetCursorPosition(ANCHO, 0);
        cout << "Vidas: " << intentos;
    }

    // -------------------------------
    // Método principal: simular tráfico
    // -------------------------------
    void simularTrafico() {
        int cicloAparicionVehiculo = 0;

        while (!terminado) {
            cicloAparicionVehiculo++;

            if (cicloAparicionVehiculo % 12 == 0 && (rand() % 3 != 0)) {
                generarVehiculo();
            }

            moverPersona();       // mover al jugador según teclado
            mostrarInformacion(); // mostrar vidas y meta
            dibujarLineaInicio(); // dibujar línea de inicio  
			dibujarLineaFinal();  // dibujar línea de final
            moverVehiculos();     // desplazar vehículos
            dibujarVehiculos();   // dibujar vehículos en pantalla
            detectarAccidente();  // verificar choques
            cruzarPista();        // verificar si llegó a la meta
            eliminarVehiculos();  // limpiar los que salieron de la pantalla

            _sleep(90); // control de velocidad del juego
        }
    }

};
