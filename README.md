<p align="center">
  <img src="assets/banner.png" alt="Inteligencia Artificial · UGR" width="100%">
</p>

<<<<<<< HEAD
<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++17">
  <img src="https://img.shields.io/badge/Dijkstra-A*-7c3aed?style=for-the-badge" alt="Dijkstra y A*">
  <img src="https://img.shields.io/badge/Minimax-Poda%20α--β-0ea5e9?style=for-the-badge" alt="Minimax y poda alfa-beta">
  <img src="https://img.shields.io/badge/UGR-Inform%C3%A1tica%20y%20Mates-b91c1c?style=for-the-badge" alt="UGR">
</p>
=======
Prácticas de la asignatura de **Inteligencia Artificial** del Doble Grado en Informática y Matemáticas (Universidad de Granada). Cada práctica se resuelve sobre un simulador que proporciona el profesorado.
>>>>>>> 0932eecc0a5d68950c78fab0ec95f7d632ecc160

<p align="center">
  Prácticas de la asignatura de <b>Inteligencia Artificial</b> del Doble Grado en Informática y Matemáticas (Universidad de Granada).<br>
  Cada práctica se resuelve sobre un simulador que proporciona el profesorado; en cada carpeta está <b>mi solución</b>.
</p>

---

## 🗂️ Prácticas

| | Práctica | Qué hace | Técnicas |
|:-:|---|---|---|
| 🗺️ | [**PR2** · Agentes con búsqueda](./PR2) | Dos agentes (rescatador y auxiliar) que se mueven por un mapa con terreno, desniveles y objetos | Comportamiento reactivo · **Dijkstra** · **A\*** |
| ♟️ | [**PR3** · ParCheckers](./PR3) | Jugador automático de Parchís con su propia heurística | **Minimax** · poda **α-β** (clásica, dinámica y probabilística) |

---

## 🗺️ PR2 · Agentes con búsqueda

<table>
<tr>
<td width="55%" valign="top">

Un **rescatador** y un **auxiliar** exploran un mapa donde cada casilla tiene un coste distinto (arena, bosque, agua, sendero…), hay desniveles que penalizan y objetos que cambian las reglas (zapatillas, bikini).

- 🔴 **Rescatador:** comportamiento reactivo y planificación de caminos con **Dijkstra**, teniendo en cuenta desniveles y zapatillas.
- 🟣 **Auxiliar:** comportamiento reactivo y planificación con **A\***.
- 📁 Mi código: [`PR2/Comportamientos_Jugador/`](./PR2/Comportamientos_Jugador) (`rescatador.*` y `auxiliar.*`).

</td>
<td width="45%" align="center">

<img src="assets/pr2_mapa.png" alt="Mapa 30x30 con rescatador, auxiliar y objetivo" width="100%">

<sub>Mapa de 30×30 de una de las pruebas: 🔴 rescatador, 🟣 auxiliar y ⭐ objetivo.</sub>

</td>
</tr>
</table>

---

## ♟️ PR3 · ParCheckers

<table>
<tr>
<td width="50%" align="center">

<img src="assets/alphabeta.png" alt="Poda alfa-beta" width="100%">

</td>
<td width="50%" valign="top">

Jugador de Parchís basado en **Minimax con poda alfa-beta**, con tres variantes que comparé en la memoria:

1. 🌳 **Alfa-beta clásica**
2. ⚡ **Dinámica:** más profundidad cuando hay poca ramificación o muchas fichas en la meta
3. 🎲 **Probabilística:** margen ε = 0,5 que permite podar más ramas

Con una **heurística propia** que valora fichas en meta o en casillas seguras, fichas comidas, distancia a la meta y rebotes.

📁 Mi código: [`PR3/src/personal/`](./PR3/src/personal) · 📄 [`memoria.pdf`](./PR3/memoria.pdf)

</td>
</tr>
</table>

> 🏆 Según la memoria, la heurística propia gana entre el **85 % y el 90 %** de las partidas contra la mayoría de rivales.

---

## 🚀 Cómo compilar y ejecutar

Cada carpeta incluye el `README_Profesorado.md` del simulador con las instrucciones de instalación (CMake, y OpenGL/GLUT en PR2 o SFML en PR3).

<details>
<summary>Ver pasos básicos</summary>

```bash
# PR2 (dentro de la carpeta PR2): instala dependencias, compila y lanza un nivel 2
./install.sh
./practica2 mapas/mapa30.map 1 2 8 13 0 11 18 0 18 12 0   # con interfaz
./practica2SG mapas/mapa30.map 1 2 8 13 0 11 18 0 18 12 0 # sin interfaz

# PR3 (dentro de la carpeta PR3): mi IA (id 1) contra la básica (id 0)
./install.sh
./ParchisGame --p1 AI 1 "Mi IA" --p2 AI 0 "Básica"
```

</details>

---

## 🤝 Créditos

Los simuladores, mapas, scripts y el resto del material base pertenecen al profesorado de la asignatura. Repositorios oficiales: [`practica2`](https://github.com/ugr-ccia-IA/practica2) y [`practica3`](https://github.com/ugr-ccia-IA/practica3).

<p align="center">
  <b>David Segura Sánchez</b> · <a href="https://github.com/dsegura201">@dsegura201</a>
</p>
