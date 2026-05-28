# Diseño del Sistema - EcoMisión

## Versión inicial (antes de programar)

```mermaid
classDiagram
    class EcoMision {
        +iniciar()
    }
    class Reserva {
        +agregarZona()
        +buscarZona()
    }
    class Zona {
        +nombre
        +agregarElemento()
        +interactuar()
    }
    class Explorador {
        +nombre
        +energia
        +puntaje
    }
    class ElementoInteractivo {
        <<abstract>>
        +interactuar()*
    }
    class AnimalHerido
    class EstacionEnergia
    class ResiduoContaminante

    EcoMision --> Reserva
    EcoMision --> Explorador
    Reserva --> Zona
    Zona --> ElementoInteractivo
    ElementoInteractivo <|-- AnimalHerido
    ElementoInteractivo <|-- EstacionEnergia
    ElementoInteractivo <|-- ResiduoContaminante
```

---

## Versión ajustada (durante la programación)

Se agregó `PortalDeRuta` y se definió la sobrecarga en `Zona`.

```mermaid
classDiagram
    class EcoMision {
        -Reserva* reserva
        -Explorador* explorador
        +iniciar()
        +ejecutarDemostracion()
    }
    class Reserva {
        -string nombre
        -unordered_map zonas
        +agregarZona(string, Zona*)
        +buscarZona(string) Zona*
        +mostrarZonas()
    }
    class Zona {
        -string nombre
        -vector elementos
        +agregarElemento(ElementoInteractivo*)
        +mostrarElementos()
        +interactuar(Explorador*, int)
        +interactuar(Explorador*, string)
    }
    class Explorador {
        -string nombre
        -int energia
        -int puntaje
        -Zona* zonaActual
        +perderEnergia(int)
        +ganarEnergia(int)
        +ganarPuntaje(int)
        +cambiarZona(Zona*)
    }
    class ElementoInteractivo {
        <<abstract>>
        #string nombre
        #bool usado
        +interactuar(Explorador*)*
    }
    class AnimalHerido {
        +interactuar(Explorador*)
    }
    class EstacionEnergia {
        +interactuar(Explorador*)
    }
    class ResiduoContaminante {
        +interactuar(Explorador*)
    }
    class PortalDeRuta {
        -Zona* destino
        +interactuar(Explorador*)
    }

    EcoMision *-- Reserva
    EcoMision *-- Explorador
    Reserva o-- Zona
    Zona o-- ElementoInteractivo
    Explorador --> Zona
    PortalDeRuta --> Zona
    ElementoInteractivo <|-- AnimalHerido
    ElementoInteractivo <|-- EstacionEnergia
    ElementoInteractivo <|-- ResiduoContaminante
    ElementoInteractivo <|-- PortalDeRuta
```

---

## Versión final (después de terminar)

```mermaid
classDiagram
    class EcoMision {
        -Reserva* reserva
        -Explorador* explorador
        +iniciar()
        +ejecutarDemostracion()
    }
    class Reserva {
        -string nombre
        -unordered_map~string,Zona*~ zonas
        +agregarZona(string, Zona*)
        +buscarZona(string) Zona*
        +mostrarZonas()
    }
    class Zona {
        -string nombre
        -vector~ElementoInteractivo*~ elementos
        +agregarElemento(ElementoInteractivo*)
        +mostrarElementos()
        +interactuar(Explorador*, int) «sobrecarga»
        +interactuar(Explorador*, string) «sobrecarga»
    }
    class Explorador {
        -string nombre
        -int energia
        -int puntaje
        -Zona* zonaActual
        +perderEnergia(int)
        +ganarEnergia(int)
        +ganarPuntaje(int)
        +cambiarZona(Zona*)
        +mostrarEstado()
    }
    class ElementoInteractivo {
        <<abstract>>
        #string nombre
        #bool usado
        +interactuar(Explorador*)* «virtual puro»
        +getNombre() string
        +estaUsado() bool
    }
    class AnimalHerido {
        +interactuar(Explorador*) «override»
    }
    class EstacionEnergia {
        +interactuar(Explorador*) «override»
    }
    class ResiduoContaminante {
        +interactuar(Explorador*) «override»
    }
    class PortalDeRuta {
        -Zona* destino
        +interactuar(Explorador*) «override»
    }

    EcoMision "1" *-- "1" Reserva : composicion
    EcoMision "1" *-- "1" Explorador : composicion
    Reserva "1" o-- "many" Zona : agregacion
    Zona "1" o-- "many" ElementoInteractivo : agregacion
    Explorador --> Zona : asociacion
    PortalDeRuta --> Zona : asociacion
    ElementoInteractivo <|-- AnimalHerido
    ElementoInteractivo <|-- EstacionEnergia
    ElementoInteractivo <|-- ResiduoContaminante
    ElementoInteractivo <|-- PortalDeRuta
```

---

## Matriz de decisión

| Decisión | Alternativas | Decisión final | Justificación | Riesgo si se modela mal |
|---|---|---|---|---|
| Cómo guardar zonas en Reserva | vector, map, unordered_map | unordered_map | La reserva busca zonas por código string | Se complica la búsqueda o se mezcla con lógica de índices |
| Dónde aplicar herencia | Solo elementos, también zonas | Solo en ElementoInteractivo | Los elementos son los que cambian de comportamiento | Herencia innecesaria complica el código sin beneficio |
| Cómo mostrar polimorfismo | Switch, funciones libres, puntero base | Vector de ElementoInteractivo* en Zona | Zona llama interactuar() sin saber el tipo concreto | Sin polimorfismo, agregar un elemento nuevo rompe Zona |
| Dónde poner la sobrecarga | En Explorador, en EcoMision, en Zona | En Zona::interactuar() | Es natural querer seleccionar un elemento por número o por nombre | Sobrecarga en clase incorrecta no tiene sentido semántico |
