#pragma once
#include "ElementoInteractivo.h"
#include "Explorador.h"
#include <iostream>

class AnimalHerido : public ElementoInteractivo {
public:
    AnimalHerido(std::string nombre) : ElementoInteractivo(nombre) {}

    void interactuar(Explorador* explorador) override {
        if (usado) {
            std::cout << "  El " << nombre << " ya fue atendido.\n";
            return;
        }
        std::cout << "  Curas al " << nombre << "... cuesta energia pero vale la pena.\n";
        explorador->perderEnergia(10);
        explorador->ganarPuntaje(20);
        usado = true;
    }
};

class EstacionEnergia : public ElementoInteractivo {
public:
    EstacionEnergia(std::string nombre) : ElementoInteractivo(nombre) {}

    void interactuar(Explorador* explorador) override {
        std::cout << "  Usas la " << nombre << ". Te recarga!\n";
        explorador->ganarEnergia(30);
    }
};

class ResiduoContaminante : public ElementoInteractivo {
public:
    ResiduoContaminante(std::string nombre) : ElementoInteractivo(nombre) {}

    void interactuar(Explorador* explorador) override {
        if (usado) {
            std::cout << "  El " << nombre << " ya fue limpiado.\n";
            return;
        }
        std::cout << "  Limpias el " << nombre << ". Esfuerzo duro pero necesario.\n";
        explorador->perderEnergia(20);
        explorador->ganarPuntaje(30);
        usado = true;
    }
};

class PortalDeRuta : public ElementoInteractivo {
private:
    Zona* destino;
public:
    PortalDeRuta(std::string nombre, Zona* destino)
        : ElementoInteractivo(nombre), destino(destino) {}

    void interactuar(Explorador* explorador) override;
};
