#pragma once
#include "Reserva.h"
#include "Explorador.h"
#include "Elementos.h"
#include "PortalImpl.h"
#include <iostream>
#include <string>
#include <limits>

class EcoMision {
private:
    Reserva*   reserva;
    Explorador* explorador;

    void limpiarPantalla() {
        std::cout << "\n\n";
    }

    void pausar() {
        std::cout << "\n  Presiona Enter para continuar...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
    }

    int pedirNumero(int min, int max) {
        int opcion;
        while (true) {
            std::cout << "  Tu eleccion: ";
            std::cin >> opcion;
            if (std::cin.fail() || opcion < min || opcion > max) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "  Escribe un numero entre " << min << " y " << max << ".\n";
            } else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return opcion;
            }
        }
    }

    void configurarReserva() {
        reserva = new Reserva("Reserva Natural");

        Zona* bosque = new Zona("Bosque Humedo",               "Un bosque lleno de vida y animales");
        Zona* rio    = new Zona("Rio Contaminado",             "Un rio con residuos industriales");
        Zona* centro = new Zona("Centro de Recuperacion Animal", "Lugar para curar animales heridos");

        bosque->agregarElemento(new AnimalHerido("Aguila herida"));
        bosque->agregarElemento(new EstacionEnergia("Estacion solar"));
        bosque->agregarElemento(new PortalDeRuta("Portal al Rio", rio));

        rio->agregarElemento(new ResiduoContaminante("Plastico industrial"));
        rio->agregarElemento(new ResiduoContaminante("Derrame de aceite"));
        rio->agregarElemento(new EstacionEnergia("Generador de emergencia"));
        rio->agregarElemento(new PortalDeRuta("Portal al Centro", centro));

        centro->agregarElemento(new AnimalHerido("Venado herido"));
        centro->agregarElemento(new AnimalHerido("Tortuga herida"));
        centro->agregarElemento(new EstacionEnergia("Estacion de carga"));

        reserva->agregarZona("bosque", bosque);
        reserva->agregarZona("rio",    rio);
        reserva->agregarZona("centro", centro);
    }

    // Turno principal del juego: muestra zona, pide accion al jugador
    void turnoJuego() {
        Zona* zona = explorador->getZona();

        limpiarPantalla();
        std::cout << "====================================\n";
        std::cout << "  Zona: " << zona->getNombre() << "\n";
        std::cout << "  " << zona->getDescripcion() << "\n";
        std::cout << "====================================\n";
        explorador->mostrarEstado();

        zona->mostrarElementos();

        int n = zona->cantidadElementos();
        std::cout << "\n  Que quieres hacer?\n";
        for (int i = 0; i < n; i++) {
            std::cout << "  " << (i + 1) << ". Interactuar con elemento " << (i + 1) << "\n";
        }
        std::cout << "  " << (n + 1) << ". Solo mirar (no hacer nada)\n";
        std::cout << "  0. Salir del juego\n";

        int opcion = pedirNumero(0, n + 1);

        if (opcion == 0) {
            std::cout << "\n  Abandonas la mision. Hasta luego!\n";
            explorador->cambiarZona(nullptr); // señal de salida
            return;
        }

        if (opcion == n + 1) {
            std::cout << "  Observas la zona con calma...\n";
            pausar();
            return;
        }

        // Interactuar con el elemento elegido (sobrecarga por indice)
        zona->interactuar(explorador, opcion - 1);

        // Si el portal cambio la zona, avisamos
        if (explorador->getZona() != zona) {
            std::cout << "\n  Ahora estas en: " << explorador->getZona()->getNombre() << "\n";
        }

        pausar();
    }

public:
    EcoMision() {
        reserva    = nullptr;
        explorador = nullptr;
    }

    ~EcoMision() {
        delete reserva;
        delete explorador;
    }

    void iniciar() {
        std::cout << "========================================\n";
        std::cout << "          ECOMISION                     \n";
        std::cout << "  Aventura de conservacion ambiental    \n";
        std::cout << "========================================\n";

        std::cout << "\n  Como se llama tu explorador? ";
        std::string nombre;
        std::getline(std::cin, nombre);
        if (nombre.empty()) nombre = "EcoGuardian";

        configurarReserva();
        explorador = new Explorador(nombre);

        // Ubicar en zona inicial
        Zona* zonaInicial = reserva->buscarZona("bosque");
        explorador->cambiarZona(zonaInicial);

        std::cout << "\n  Bienvenido, " << explorador->getNombre() << "!\n";
        std::cout << "  Empieza en: " << zonaInicial->getNombre() << "\n";
        std::cout << "  Tu mision: recorre la reserva, ayuda a los animales y limpia la contaminacion.\n";
        pausar();

        // LOOP principal del juego
        while (explorador->getZona() != nullptr && explorador->estaVivo()) {
            turnoJuego();
        }

        // Fin del juego
        limpiarPantalla();
        std::cout << "========================================\n";
        std::cout << "             FIN DE LA MISION           \n";
        std::cout << "========================================\n";
        explorador->mostrarEstado();

        if (!explorador->estaVivo()) {
            std::cout << "\n  Te quedaste sin energia. La reserva te necesita mas fuerte!\n";
        } else {
            std::cout << "\n  Gracias por cuidar la naturaleza, " << explorador->getNombre() << "!\n";
        }
    }
};
