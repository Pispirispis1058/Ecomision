# EcoMisión

Proyecto Final - Programación Orientada a Objetos 2026-1  
Pontificia Universidad Javeriana Cali

## Integrantes
- [Nombre 1]
- [Nombre 2]
- [Nombre 3]

## Descripción
EcoMisión es un prototipo en consola donde un explorador recorre una reserva natural, interactúa con elementos del entorno y acumula puntaje ambiental.

## Cómo compilar y ejecutar

**Con CLion:**
1. Abrir CLion → `File > Open` → seleccionar la carpeta `EcoMision`
2. CLion detecta el `CMakeLists.txt` automáticamente
3. Presionar el botón Run (▶) o `Shift+F10`

**Con terminal:**
```bash
mkdir build && cd build
cmake ..
cmake --build .
./EcoMision
```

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

## Conceptos de POO aplicados
- **Clase abstracta:** `ElementoInteractivo` con método virtual puro
- **Herencia:** 4 subclases derivadas de `ElementoInteractivo`
- **Sobreescritura:** cada subclase implementa `interactuar()` diferente
- **Polimorfismo:** `Zona` llama `interactuar()` sin saber el tipo concreto
- **Sobrecarga:** `Zona::interactuar(explorador, int)` y `Zona::interactuar(explorador, string)`
- **Composición:** `EcoMision` crea y destruye `Reserva` y `Explorador`
- **Agregación:** `Zona` contiene `ElementoInteractivo*`; `Reserva` contiene `Zona*`
- **Asociación:** `Explorador` conoce su `Zona*` actual
- **`unordered_map`:** `Reserva` busca zonas por código string
