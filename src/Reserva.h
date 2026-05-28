#pragma once
#include "Zona.h"
#include <unordered_map>
#include <string>
#include <iostream>

class Reserva {
private:
    std::string nombre;
    std::unordered_map<std::string, Zona*> zonas;

public:
    Reserva(std::string nombre) {
        this->nombre = nombre;
    }

    ~Reserva() {
        for (auto& par : zonas)
            delete par.second;
    }

    void agregarZona(std::string codigo, Zona* zona) {
        zonas[codigo] = zona;
    }

    Zona* buscarZona(std::string codigo) {
        if (zonas.count(codigo))
            return zonas[codigo];
        return nullptr;
    }

    void mostrarZonas() {
        std::cout << "\nZonas de " << nombre << ":\n";
        for (auto& par : zonas)
            std::cout << "  [" << par.first << "] " << par.second->getNombre() << "\n";
    }
};
