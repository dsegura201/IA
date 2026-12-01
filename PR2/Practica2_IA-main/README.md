# Inteligencia Artificial – Práctica 2: agentes con búsqueda

Solución de **David Segura Sánchez** para la Práctica 2 de *Inteligencia Artificial* (Doble Grado en Informática y Matemáticas, Universidad de Granada), sobre el simulador que proporciona el profesorado.

## Qué hay aquí

Dos agentes que se mueven por un mapa con terreno, desniveles y objetos. Cada nivel del simulador pide un comportamiento distinto.

| Agente | Niveles | Qué hace |
|---|---|---|
| **Rescatador** | 0 y 1 | Comportamientos reactivos con los sensores |
| | 2 y 4 | Planificación de caminos con **Dijkstra**, teniendo en cuenta desniveles y zapatillas |
| **Auxiliar** | 0 y 1 | Comportamientos reactivos con los sensores |
| | 3 | Planificación de caminos con **A\*** |

Los niveles que no aparecen en la tabla no están implementados.

## Archivos de mi solución

Están en `Comportamientos_Jugador/`:

- `rescatador.cpp` y `rescatador.hpp`
- `auxiliar.cpp` y `auxiliar.hpp`

## Créditos

El resto del proyecto (simulador, mapas, `CMakeLists.txt`, scripts de instalación, `README_Profesorado.md`, `excursionista` y `vandalo`) es el material que proporciona el profesorado de la asignatura. El repositorio oficial está en [ugr-ccia-IA/practica2](https://github.com/ugr-ccia-IA/practica2).

## Cómo compilar y ejecutar

Sigue la guía de instalación del simulador: [README_Profesorado.md](./README_Profesorado.md).

## Autor

David Segura Sánchez · Doble Grado en Informática y Matemáticas · UGR
