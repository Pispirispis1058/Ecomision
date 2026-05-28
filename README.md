# EcoMisión

Proyecto Final - Programación Orientada a Objetos 2026-1  
Pontificia Universidad Javeriana Cali

## Integrante

Juan Andrés Molano Muñoz

## Descripción
EcoMisión es un prototipo en consola donde un explorador recorre una reserva natural, interactúa con elementos del entorno y acumula puntaje ambiental.

## Cómo compilar y ejecutar

**Con CLion:**
1. Abrir CLion → `File > Open` → seleccionar la carpeta `EcoMision`
2. CLion detecta el `CMakeLists.txt` automáticamente
3. Darle run

## Archivos principales

| Archivo | Qué hace |
|---|---|
| `main.cpp` | Punto de entrada, crea EcoMision y llama iniciar() |
| `EcoMision.h` | Coordina todo: crea la reserva, el explorador y la demostración |
| `Reserva.h` | Guarda zonas en un `unordered_map` por código |
| `Zona.h` | Tiene los elementos; `interactuar()` está sobrecargado |
| `Explorador.h` | Estado del explorador (energía, puntaje, zona actual) |
| `ElementoInteractivo.h` | Clase abstracta base |
| `Elementos.h` | 4 subclases: AnimalHerido, EstacionEnergia, ResiduoContaminante, PortalDeRuta |
| `PortalImpl.h` | Implementación del portal (separada para evitar error de compilación) |

<img width="511" height="192" alt="image" src="https://github.com/user-attachments/assets/2d622ba0-55e2-4978-9d6f-e8d579d1eafa" />
