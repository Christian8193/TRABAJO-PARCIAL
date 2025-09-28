#include "pch.h"
#include "Trafico.h"

using namespace System;

int main() {
    // Crear el juego dinámicamente
    Trafico* trafico = new Trafico();

    // Ejecutar el bucle principal
    trafico->simularTrafico();

    // Liberar memoria al terminar
    delete trafico;
	system("pause>0");
    return 0;
}
