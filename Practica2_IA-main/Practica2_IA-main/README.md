# Inteligencia Artificial — Práctica 2: Agente Inteligente (Belkan)

Este repositorio contiene la implementación de la **Práctica 2** de la asignatura **Inteligencia Artificial (IA)**, cursada durante el año académico 2024/2025 en la ETSIIT de la Universidad de Granada (UGR).

El objetivo central de la práctica es el diseño y desarrollo de la lógica de control para un agente autónomo (dentro del simulador *Belkan*). El agente debe ser capaz de explorar de forma eficiente un mapa bidimensional desconocido, interactuar con objetos, gestionar recursos limitados (batería, consumibles) y construir un mapa mental preciso del entorno en tiempo real.

---

## 👥 Datos del Proyecto
*   **Autor:** Arturo Olivares Martos — [GitHub](https://github.com/arturo-olvrs)
*   **Asignatura:** Inteligencia Artificial (IA)
*   **Curso Académico:** 2024/2025
*   **Grupo de Prácticas:** Grupo 2
*   **Profesorado de Referencia:** Nuria Rodríguez Barroso (y el departamento de CCIA)

---

## 📂 Estructura y Recursos del Repositorio

El código y las herramientas de desarrollo están organizados de la siguiente manera:

*   🚀 **`Comportamientos_Jugador/`**: Directorio principal que aloja el código fuente en C++ desarrollado de forma autónoma con la lógica y heurísticas del agente.
*   🧪 **`Tests/`**: Carpeta que contiene conjuntos de pruebas adicionales acompañados de sus respectivos **scripts de automatización** para validar el rendimiento del bot en múltiples escenarios.
*   🗺️ **`belkan_editor_v2.py`**: Script complementario utilizado para la edición y generación automática de nuevos mapas personalizados.
*   📋 **`Autoevaluacion.pdf`**: Documento técnico con la memoria de resultados, análisis de rendimiento y métricas obtenidas por el agente.

---

## 📘 Guías y Documentación de Apoyo
Para facilitar el despliegue y análisis del entorno, se incluyen las siguientes guías internas:
*   [Guía de Instalación del Simulador](./README_Profesorado.md) — Tutorial detallado para compilar y lanzar el entorno gráfico de la práctica.
*   [Tutorial de Depuración (Debugging)](./debug_tutorial/README.md) — Manual práctico para rastrear el estado interno del agente y depurar el código.
*   [Repositorio Oficial del Profesorado](https://github.com/ugr-ccia-IA/practica2) — Enlace de referencia al core original de la asignatura provisto por el DECSAI.

---

## 🛠️ Tecnologías y Conceptos Clave
*   **Lenguaje Base:** C++ de alto rendimiento para el bucle de control del agente.
*   **Herramientas de Scripting:** Python (para automatización de tests y generación de mapas).
*   **Técnicas de IA:** Algoritmos de búsqueda heurística, sistemas de toma de decisiones basados en reglas, optimización de trayectorias (Pathfinding) y representación del conocimiento mediante matrices de memoria (mapeo dinámico).
