# Bitácora de uso de IA - EcoMisión

## ¿Para qué usamos IA generativa?
Para consultar dudas puntuales de sintaxis en C++ y verificar que la estructura de clases cumpliera los requisitos del enunciado. No se usó para generar el diseño ni el código completo.

## ¿Qué decisión de diseño revisamos con IA?
Consultamos cómo resolver la dependencia circular entre `PortalDeRuta` y `Zona`: el portal necesita conocer `Zona` para mover al explorador, pero `Zona` ya incluye a `ElementoInteractivo`.

## ¿Qué sugerencia de IA aceptamos y por qué?
Separar la implementación de `PortalDeRuta::interactuar()` en un archivo aparte (`PortalImpl.h`) que se incluye después de que `Zona` está definida. Lo aceptamos porque resuelve el problema sin cambiar el diseño de clases y es un patrón claro de entender.

## ¿Qué sugerencia de IA rechazamos y por qué?
La IA sugirió usar `std::shared_ptr` en vez de punteros crudos. Lo rechazamos porque el curso evalúa la creación y destrucción explícita de objetos, y usar smart pointers sin entenderlos dificultaría la sustentación.

## ¿Qué parte debe poder defender cada integrante?

| Integrante | Parte del proyecto |
|---|---|
| [Nombre 1] | ElementoInteractivo y sus subclases (herencia, sobreescritura, polimorfismo) |
| [Nombre 2] | Zona y Reserva (sobrecarga, unordered_map, agregación) |
| [Nombre 3] | Explorador y EcoMision (asociación, composición, flujo general) |
