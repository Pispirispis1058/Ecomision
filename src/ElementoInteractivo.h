#pragma once
#include <string>

class Explorador;

class ElementoInteractivo {
protected:
    std::string nombre;
    bool usado;

public:
    ElementoInteractivo(std::string nombre) {
        this->nombre = nombre;
        this->usado  = false;
    }

    virtual ~ElementoInteractivo() {}

    virtual void interactuar(Explorador* explorador) = 0;

    std::string getNombre() { return nombre; }
    bool estaUsado()        { return usado; }
};
