# Inteligencia Artificial · UGR

Prácticas de la asignatura de **Inteligencia Artificial** del Doble Grado en Informática y Matemáticas (Universidad de Granada). Cada práctica se resuelve sobre un simulador que proporciona el profesorado; en cada carpeta está mi solución.

| Carpeta | Práctica | Técnicas |
|---|---|---|
| [`PR2`](./PR2) | Agentes con búsqueda en un mapa (Rescatador y Auxiliar) | Comportamientos reactivos, **Dijkstra**, **A\*** |
| [`PR3`](./PR3) | Jugador automático de Parchís (ParCheckers) | **Minimax**, poda **alfa-beta** (clásica, dinámica y probabilística), heurística propia |

## PR2 · Agentes con búsqueda

- **Rescatador:** niveles 0 y 1 reactivos; niveles 2 y 4 con planificación de caminos mediante Dijkstra, teniendo en cuenta desniveles y zapatillas.
- **Auxiliar:** niveles 0 y 1 reactivos; nivel 3 con planificación mediante A\*.
- Mi código está en `PR2/Comportamientos_Jugador/` (`rescatador.*` y `auxiliar.*`).

## PR3 · ParCheckers

- Jugador basado en Minimax con tres variantes de poda alfa-beta y una heurística propia que valora fichas en meta o en casillas seguras, fichas comidas, distancia a la meta y rebotes.
- La heurística gana entre el 85 y el 90 % de las partidas contra la mayoría de rivales.
- Mi código está en `PR3/src/personal/` (`AIPlayer.cpp` y `AIPlayer.h`), y la comparativa completa en `PR3/memoria.pdf`.

## Créditos

Los simuladores, mapas, scripts y el resto de material base pertenecen al profesorado de la asignatura (repositorios oficiales: [practica2](https://github.com/ugr-ccia-IA/practica2) y [practica3](https://github.com/ugr-ccia-IA/practica3)). Para compilar y ejecutar, sigue el `README_Profesorado.md` de cada carpeta.
