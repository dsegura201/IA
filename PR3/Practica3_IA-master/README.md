# Inteligencia Artificial – Práctica 3: ParCheckers

Solución de **David Segura Sánchez** para la Práctica 3 de *Inteligencia Artificial* (Doble Grado en Informática y Matemáticas, Universidad de Granada), sobre el simulador que proporciona el profesorado.

## Qué hay aquí

Un jugador automático de Parchís (ParCheckers) basado en **Minimax con poda alfa-beta**. Se implementaron y compararon tres variantes:

- **Alfa-beta clásica.**
- **Alfa-beta dinámica**, que aumenta la profundidad de búsqueda cuando hay poca ramificación o muchas fichas en la meta.
- **Alfa-beta probabilística**, con un margen de incertidumbre ε = 0,5 que permite podar más ramas.

También incluye una **heurística propia** que valora las fichas en la meta o en casillas seguras, las fichas comidas, la distancia a la meta y los rebotes.

## Resultados

La heurística propia gana entre el 85 y el 90 % de las partidas contra la mayoría de rivales, pero pierde contra uno de los jugadores de referencia (los "ninjas"), con todas las variantes de poda. La comparativa completa está en [`memoria.pdf`](./memoria.pdf).

## Archivos de mi solución

- `src/personal/AIPlayer.cpp` y `src/personal/AIPlayer.h`: el jugador, las podas y las heurísticas.
- `memoria.pdf`: la memoria de la práctica.

## Créditos

Los métodos básicos del tutorial (jugador aleatorio, ficha más adelantada, Minimax) y el resto del proyecto (simulador, datos, `CMakeLists.txt`, `README_Profesorado.md`) son material que proporciona el profesorado de la asignatura. El repositorio oficial está en [ugr-ccia-IA/practica3](https://github.com/ugr-ccia-IA/practica3).

## Cómo compilar y ejecutar

Sigue la guía de instalación del simulador: [README_Profesorado.md](./README_Profesorado.md).

## Autor

David Segura Sánchez · Doble Grado en Informática y Matemáticas · UGR
