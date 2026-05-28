#pragma once
#include <string>
#include <iostream>

class Zona;

class Explorador {
private:
    std::string nombre;
    int energia;
    int puntaje;
    Zona* zonaActual;

public:
    Explorador(std::string nombre) {
        this->nombre     = nombre;
        this->energia    = 100;
        this->puntaje    = 0;
        this->zonaActual = nullptr;
    }

    std::string getNombre() { return nombre; }
    int getEnergia()        { return energia; }
    int getPuntaje()        { return puntaje; }
    Zona* getZona()         { return zonaActual; }

    void perderEnergia(int cantidad) {
        energia -= cantidad;
        if (energia < 0) energia = 0;
        std::cout << "  Perdiste " << cantidad << " de energia. Energia: " << energia << "/100\n";
    }

    void ganarEnergia(int cantidad) {
        energia += cantidad;
        if (energia > 100) energia = 100;
        std::cout << "  Ganaste " << cantidad << " de energia. Energia: " << energia << "/100\n";
    }

    void ganarPuntaje(int puntos) {
        puntaje += puntos;
        std::cout << "  ++" << puntos << " puntos! Total: " << puntaje << "\n";
    }

    void cambiarZona(Zona* nuevaZona) {
        zonaActual = nuevaZona;
    }

    void mostrarEstado() {
        std::cout << "\n[ " << nombre << " ]  Energia: " << energia << "/100  |  Puntaje: " << puntaje << "\n";
    }

    bool estaVivo() {
        return energia > 0;
    }
};
