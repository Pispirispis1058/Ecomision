#pragma once
#include "ElementoInteractivo.h"
#include "Explorador.h"
#include <string>
#include <vector>
#include <iostream>

class Zona {
private:
    std::string nombre;
    std::string descripcion;
    std::vector<ElementoInteractivo*> elementos;

public:
    Zona(std::string nombre, std::string descripcion) {
        this->nombre      = nombre;
        this->descripcion = descripcion;
    }

    ~Zona() {
        for (int i = 0; i < (int)elementos.size(); i++)
            delete elementos[i];
    }

    std::string getNombre()      { return nombre; }
    std::string getDescripcion() { return descripcion; }

    void agregarElemento(ElementoInteractivo* e) {
        elementos.push_back(e);
    }

    void mostrarElementos() {
        std::cout << "\nElementos disponibles en " << nombre << ":\n";
        for (int i = 0; i < (int)elementos.size(); i++) {
            std::string estado = elementos[i]->estaUsado() ? "  [ya usado]" : "";
            std::cout << "  " << (i + 1) << ". " << elementos[i]->getNombre() << estado << "\n";
        }
    }

    int cantidadElementos() { return (int)elementos.size(); }

    // SOBRECARGA 1: por indice
    void interactuar(Explorador* explorador, int indice) {
        if (indice < 0 || indice >= (int)elementos.size()) {
            std::cout << "  Opcion invalida.\n";
            return;
        }
        elementos[indice]->interactuar(explorador); // polimorfismo
    }

    // SOBRECARGA 2: por nombre
    void interactuar(Explorador* explorador, std::string nombreElemento) {
        for (int i = 0; i < (int)elementos.size(); i++) {
            if (elementos[i]->getNombre() == nombreElemento) {
                elementos[i]->interactuar(explorador); // polimorfismo
                return;
            }
        }
        std::cout << "  Elemento no encontrado.\n";
    }
};
