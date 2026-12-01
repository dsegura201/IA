/*
 * Inteligencia Artificial - Práctica 2: agentes con búsqueda
 * Autor: David Segura Sánchez
 * Doble Grado en Informática y Matemáticas - Universidad de Granada
 *
 * Solución sobre el simulador y el código base proporcionados por el profesorado.
 */

#ifndef COMPORTAMIENTOAUXILIAR_H
#define COMPORTAMIENTOAUXILIAR_H

#include <chrono>
#include <time.h>
#include <thread>
#include <list>
#include <set>
#include <queue>
#include <algorithm>
#include <map>

#include "comportamientos/comportamiento.hpp"
#include "iostream"

using namespace std;

struct EstadoA
{
  int f;
  int c;
  int brujula;
  bool zapatillas;
  bool operator==(const EstadoA &st) const
  {
    return f == st.f && c == st.c && brujula == st.brujula and zapatillas == st.zapatillas;
  }

  bool operator<(const EstadoA &other) const
  {
    if (f != other.f)
      return f < other.f;
    if (c != other.c)
      return c < other.c;
    if (brujula != other.brujula)
      return brujula < other.brujula;
    return zapatillas < other.zapatillas;
  }
};

struct NodoA
{
  EstadoA estado;
  list<Action> secuencia;
  int coste; // g(n): coste acumulado
  int f;     // f(n) = g(n) + h(n)

  bool operator==(const NodoA &node) const
  {
    return estado == node.estado;
  }

  // Para priority_queue ordenado por menor f
  bool operator<(const NodoA &node) const
  {
    return f > node.f;
  }
};

class ComportamientoAuxiliar : public Comportamiento
{

public:
  ComportamientoAuxiliar(unsigned int size = 0) : Comportamiento(size)
  {
    last_action = IDLE;
    tiene_zapatillas = false;
    giro45Izq = 0;

    visitados = vector<vector<int>>(size, vector<int>(size, 0));
  }
  ComportamientoAuxiliar(std::vector<std::vector<unsigned char>> mapaR, std::vector<std::vector<unsigned char>> mapaC) : Comportamiento(mapaR, mapaC)
  {
    // Inicializar Variables de Estado Niveles 2,3
    hayPlan = false;
    tiene_zapatillas = false;
    last_action = IDLE;
    giro45Izq = 0;
  }
  ComportamientoAuxiliar(const ComportamientoAuxiliar &comport) : Comportamiento(comport) {}
  ~ComportamientoAuxiliar() {}

  Action think(Sensores sensores);

  int interact(Action accion, int valor);

  char ViablePorAlturaA(char casilla, int dif);
  void SituarSensorEnMapaA(vector<vector<unsigned char>> &m, vector<vector<unsigned char>> &a,
                           Sensores sensores);

  int Heuristica(const EstadoA &origen, const EstadoA &destino);

  Action ComportamientoAuxiliarNivel_0(Sensores sensores);
  Action ComportamientoAuxiliarNivel_1(Sensores sensores);
  Action ComportamientoAuxiliarNivel_2(Sensores sensores);
  Action ComportamientoAuxiliarNivel_3(Sensores sensores);
  Action ComportamientoAuxiliarNivel_4(Sensores sensores); 

  int ElegirDireccionMenosVisitada(Sensores sensores);

  int ElegirDireccionMenosVisitadaNivel1(Sensores sensores);
  char ViablePorAlturaNivel1(char casilla, int dif, bool zap);

  void VisualizaPlan(const EstadoA &st, const list<Action> &plan);

  list<Action> AEstrellaAuxiliar(const EstadoA &inicio, const EstadoA &final,
                                 const vector<vector<unsigned char>> &terreno,
                                 const vector<vector<unsigned char>> &altura);

private:
  // Variables de Estado
  Action last_action;
  bool tiene_zapatillas;
  int giro45Izq;

  vector<vector<int>> visitados;

  // Variables de Estado para el nivel E
  list<Action> plan;
  bool hayPlan;

  // Marca la casilla como visitada
  void marcarVisitado(int fila, int columna)
  {
    visitados[fila][columna]++;
  }

  // Devuelve el número de veces que se ha visitado la casilla
  bool esVisitado(int fila, int columna)
  {
    return visitados[fila][columna];
  }
};

#endif