#pragma once
#include "Elementos.h"
#include "Zona.h"

inline void PortalDeRuta::interactuar(Explorador* explorador) {
    std::cout << "  Entras al portal... te teletransportas a " << destino->getNombre() << "!\n";
    explorador->cambiarZona(destino);
}
