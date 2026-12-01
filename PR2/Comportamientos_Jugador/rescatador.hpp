/*
 * Inteligencia Artificial - Práctica 2: agentes con búsqueda
 * Autor: David Segura Sánchez
 * Doble Grado en Informática y Matemáticas - Universidad de Granada
 *
 * Solución sobre el simulador y el código base proporcionados por el profesorado.
 */

#ifndef COMPORTAMIENTORESCATADOR_H
#define COMPORTAMIENTORESCATADOR_H

#include <chrono>
#include <time.h>
#include <thread>
#include <list>
#include <set>
#include <map>
#include <queue>
#include <algorithm>
#include <iostream>

#include "comportamientos/comportamiento.hpp"

using namespace std;

struct EstadoR
{
  int f;
  int c;
  int brujula;
  bool zapatillas;
  bool operator==(const EstadoR &st) const
  {
    return f == st.f && c == st.c && brujula == st.brujula and zapatillas == st.zapatillas;
  }
  bool operator<(const EstadoR &other) const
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

struct NodoR
{
  EstadoR estado;         // el estado del mundo en este nodo
  list<Action> secuencia; // acciones realizadas hasta este estado
  int coste;              // coste acumulado hasta este nodo

  bool operator==(const NodoR &n) const
  {
    return estado == n.estado;
  }

  // Comparar por menor coste
  bool operator<(const NodoR &n) const
  {
    return coste > n.coste;
  }
};

class ComportamientoRescatador : public Comportamiento
{

public:
  ComportamientoRescatador(unsigned int size = 0) : Comportamiento(size)
  {
    last_action = IDLE;
    tiene_zapatillas = false;
    giro45Izq = 0;

    visitados = vector<vector<int>>(size, vector<int>(size, 0));
  }

  ComportamientoRescatador(std::vector<std::vector<unsigned char>> mapaR, std::vector<std::vector<unsigned char>> mapaC) : Comportamiento(mapaR, mapaC)
  {
    // Inicializar Variables de Estado Niveles 2,3
    hayPlan = false;
    tiene_zapatillas = false;
    giro45Izq = 0;
    last_action = IDLE;
  }
  ComportamientoRescatador(const ComportamientoRescatador &comport) : Comportamiento(comport) {}
  ~ComportamientoRescatador() {}

  Action think(Sensores sensores);

  int interact(Action accion, int valor);

  int ElegirDireccionMenosVisitada(Sensores sensores);

  int VeoCasillaInteresanteR(char i, char c, char d, char cc, bool zap, Sensores Sensores, bool puedo_correr);
  int VeoCasillaInteresanteRN1(char i, char c, char d, char cc, bool zap, Sensores Sensores, bool puedo_correr);
  int ElegirDireccionMenosVisitadaRN1(Sensores sensores);

  bool PuedoCorrer(int difAlturaFinal, bool tiene_zapatillas, char terrenoIntermedio, char terrenoFinal, char ocupIntermedio, char ocupFinal);
  bool PuedoCorrerRN1(int difAlturaFinal, bool tiene_zapatillas, char terrenoIntermedio, char terrenoFinal, char ocupIntermedio, char ocupFinal);

  char ViablePorAlturaR(char casilla, int dif, bool zap);
  void SituarSensorEnMapaR(vector<vector<unsigned char>> &m, vector<vector<unsigned char>> &a, Sensores sensores);

  void PintaPlan(const list<Action> &plan, bool zap);
  void VisualizaPlan(const EstadoR &st, const list<Action> &plan);
  bool PuedoCorrerDesdeEstado(const EstadoR &st,
                              const vector<vector<unsigned char>> &terreno,
                              const vector<vector<unsigned char>> &altura);

  EstadoR applyR(Action accion, const EstadoR &st,
                 const vector<vector<unsigned char>> &terreno,
                 const vector<vector<unsigned char>> &altura);

  EstadoR applyR4(Action accion, const EstadoR &st,
                 const vector<vector<unsigned char>> &terreno,
                 const vector<vector<unsigned char>> &altura);

  list<Action> DijkstraRescatador(const EstadoR &inicio, const EstadoR &final,
                                  const vector<vector<unsigned char>> &terreno,
                                  const vector<vector<unsigned char>> &altura);

  list<Action> DijkstraRescatadorN4(const EstadoR &inicio, const EstadoR &final,
                                    const vector<vector<unsigned char>> &terreno,
                                    const vector<vector<unsigned char>> &altura);

  Action ComportamientoRescatadorNivel_0(Sensores sensores);
  Action ComportamientoRescatadorNivel_1(Sensores sensores);
  Action ComportamientoRescatadorNivel_2(Sensores sensores);
  Action ComportamientoRescatadorNivel_3(Sensores sensores);
  Action ComportamientoRescatadorNivel_4(Sensores sensores);

  int ElegirDireccionMenosVisitadaNivel1(Sensores sensores);
  char ViablePorAlturaNivel1(char casilla, int dif, bool zap);

private:
  // Variables de Estado
  Action last_action;
  bool tiene_zapatillas;
  int giro45Izq;

  list<Action> plan;
  bool hayPlan;

  vector<vector<int>> visitados;
 
  // Función para marcar una celda como visitada
  void marcarVisitado(int fila, int columna)
  {
    visitados[fila][columna]++;
  }

  // Función para comprobar si una celda ha sido visitada
  bool esVisitado(int fila, int columna)
  {
    return visitados[fila][columna];
  }
};

#endif
