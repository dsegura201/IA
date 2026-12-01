#ifndef __AI_PLAYER_H__
#define __AI_PLAYER_H__

# include "../../include/model/Attributes.h"
# include "../../include/model/Player.h"
# include "../../include/model/Heuristic.h"

class AIPlayer : public Player{
protected:
   //Id identificativo del jugador
   const int id;

public:
   /**
    * @brief Constructor de un objeto AIPlayer
    *
    * @param name Nombre del jugador
    */
   inline AIPlayer(const string& name): Player(name), id(1){
   };

   /**
    * @brief Constructor de un objeto AIPlayer
    *
    * @param name Nombre  del jugador
    * @param id Id del jugador
    */
   inline AIPlayer(const string& name, const int id): Player(name), id(id){
   };

   /**
    * @brief Función que percibe el el parchís y al jugador actual.
    * Asigna el tablero en actual y el id del jugador.
    *
    * @param p Instancia Parchis que se quiere percibir
    */
   inline virtual void perceive(Parchis& p){ Player::perceive(p); }

   /**
    * @brief Función abstracta que define el movimiento devuelto por el jugador.
    * Llama a la función movePiece con el valor asignado a los parámetros pasados
    * por referencia.
    *
    * @return true
    * @return false
    */
   virtual bool move();

   /**
    * @brief Función que se encarga de decidir el mejor movimiento posible a
    * partir del estado actual del tablero. Asigna a las variables pasadas por
    * referencia el valor de color de ficha, id de ficha y dado del mejor movimiento.
    *
    * @param c_piece Color de la ficha
    * @param id_piece Id de la ficha
    * @param dice Número de dado
    */
   virtual void think(color& c_piece, int& id_piece, int& dice) const;

   /**
    * @brief Método que determina si el player es inteligente (decide el mejor movimiento)
    * o no. True para AIPlayer.
    *
    * @return true
    * @return false
    */
   inline virtual bool canThink() const{ return true; }







   // ---- Versiones del THINK ---- //
   /**
    * @brief Implementación del método think que realiza un movimiento aleatorio.
    *
    * @param c_piece Color de la ficha
    * @param id_piece Id de la ficha
    * @param dice Número de dado
    */
   void thinkAleatorio(color& c_piece, int& id_piece, int& dice) const;


   /**
    * @brief Implementación del método think.
    * Elige la ficha más adelantada para mover.
    *
    * @param c_piece Color de la ficha
    * @param id_piece Id de la ficha
    * @param dice Número de dado
    */
   void thinkFichaMasAdelantada(color &c_piece, int &id_piece, int &dice) const;

   /**
    * @brief Implementación del método think que decide la mejor opción de movimiento.
    * 
    * Elige un movimiento si:
    * - se ha comido alguna ficha.
    * - se ha llegado a meta.
    * - se ha ganado el juego.
    * 
    *
    * @param c_piece Color de la ficha
    * @param id_piece Id de la ficha
    * @param dice Número de dado
    */
   void thinkMejorOpcion(color &c_piece, int &id_piece, int &dice) const;


   /**
    * @brief Implementación del método think que decide el mejor movimiento posible
    * a partir del estado actual del tablero.
    *
    * Utiliza el algoritmo Minimax para decidir el mejor movimiento.
    *
    * @param actual Estado actual del juego
    * @param jugador Id del jugador actual
    * @param profundidad Profundidad actual del árbol de búsqueda
    * @param profundidad_max Profundidad máxima del árbol de búsqueda
    * @param c_piece Color de la ficha
    * @param id_piece Id de la ficha
    * @param dice Número de dado
    * @param heuristic Heurística a utilizar para la valoración de los estados
    * 
    * @return float Valoración del estado actual
    */
   float Minimax(const Parchis &actual, int jugador, int profundidad, int profundidad_max,
                  color &c_piece, int &id_piece, int &dice, Heuristic *heuristic) const;


   /**
    * @brief Implementación del método think que decide el mejor movimiento posible
    * a partir del estado actual del tablero.
    *
    * Utiliza el algoritmo Minimax para decidir el mejor movimiento.
    * 
    * Esta versión del algoritmo LIMITA el número de nodos visitados
    *
    * @param actual Estado actual del juego
    * @param jugador Id del jugador actual
    * @param profundidad Profundidad actual del árbol de búsqueda
    * @param profundidad_max Profundidad máxima del árbol de búsqueda
    * @param c_piece Color de la ficha
    * @param id_piece Id de la ficha
    * @param dice Número de dado
    * @param heuristic Heurística a utilizar para la valoración de los estados
    * 
    * @return float Valoración del estado actual
    */
   float MinimaxLimitado(const Parchis &actual, int jugador, int profundidad, int profundidad_max,
      color &c_piece, int &id_piece, int &dice, Heuristic *heuristic) const;


   /**
    * @brief Implementación del método think que decide el mejor movimiento posible
    * a partir del estado actual del tablero.
    * 
    * Utiliza el algoritmo Poda Alfa-Beta para decidir el mejor movimiento.
    * 
    * @param actual Estado actual del juego
    * @param jugador Id del jugador actual
    * @param profundidad Profundidad actual del árbol de búsqueda
    * @param profundidad_max Profundidad máxima del árbol de búsqueda
    * @param c_piece Color de la ficha
    * @param id_piece Id de la ficha
    * @param dice Número de dado
    * @param heuristic Heurística a utilizar para la valoración de los estados
    * @param alpha Cota inferior para la poda
    * @param beta Cota superior para la poda
    */
   float Poda_AlfaBeta(const Parchis &actual, int jugador, int profundidad, int profundidad_max, 
      color &c_piece, int &id_piece, int &dice, Heuristic *heuristic,
      float alpha, float beta) const;

   /**
    * @brief Implementación del método think que decide el mejor movimiento posible
    * a partir del estado actual del tablero.
    * 
    * Utiliza el algoritmo Poda de Ordenación para decidir el mejor movimiento.
    * @param actual Estado actual del juego
    * @param jugador Id del jugador actual
    * @param profundidad Profundidad actual del árbol de búsqueda
    * @param profundidad_max Profundidad máxima del árbol de búsqueda
    * @param c_piece Color de la ficha
    * @param id_piece Id de la ficha
    * @param dice Número de dado
    * @param heuristic Heurística a utilizar para la valoración de los estados
    * @param alpha Cota inferior para la poda
    * @param beta Cota superior para la poda
    * 
    * @return float Valoración del estado actual
    */
   float Poda_Ordenacion(const Parchis &actual, int jugador, int profundidad, int profundidad_max, 
         color &c_piece, int &id_piece, int &dice, Heuristic *heuristic,
         float alpha, float beta) const;


   /**
    * @brief Método que calcula la profundidad máxima del árbol de búsqueda
    * 
    * Calcula la profundidad máxima del árbol de búsqueda a partir del estado actual del juego.
    * @param actual Estado actual del juego
    * @param jugador Id del jugador actual
    * @param profundidad Profundidad actual del árbol de búsqueda
    * @param profundidad_max Profundidad máxima del árbol de búsqueda
    * 
    * 
    * @return int Profundidad máxima del árbol de búsqueda
    */
   int calcularProfundidadMaxima(const Parchis &actual, int jugador, int profundidad, int profundidad_max) const;

   /**
    * @brief Implementación del método think que decide el mejor movimiento posible
    * a partir del estado actual del tablero.
    * 
    * Utiliza el algoritmo Poda Dinámica para decidir el mejor movimiento.
    * @param actual Estado actual del juego
    * @param jugador Id del jugador actual
    * @param profundidad Profundidad actual del árbol de búsqueda
    * @param profundidad_max Profundidad máxima del árbol de búsqueda
    * @param c_piece Color de la ficha
    * @param id_piece Id de la ficha
    * @param dice Número de dado
    * @param heuristic Heurística a utilizar para la valoración de los estados
    * @param alpha Cota inferior para la poda
    * @param beta Cota superior para la poda
    */
   float Poda_Dinamica(const Parchis &actual, int jugador, int profundidad, int profundidad_max, 
      color &c_piece, int &id_piece, int &dice, Heuristic *heuristic,
      float alpha, float beta) const;

   /**
    * @brief Implementación del método think que decide el mejor movimiento posible
    * a partir del estado actual del tablero.
    * 
    * Utiliza el algoritmo Poda Dinámica y Ordenación para decidir el mejor movimiento.
    * @param actual Estado actual del juego
    * @param jugador Id del jugador actual
    * @param profundidad Profundidad actual del árbol de búsqueda
    * @param profundidad_max Profundidad máxima del árbol de búsqueda
    * @param c_piece Color de la ficha
    * @param id_piece Id de la ficha
    * @param dice Número de dado
    * @param heuristic Heurística a utilizar para la valoración de los estados
    * @param alpha Cota inferior para la poda
    * @param beta Cota superior para la poda
    */
   float Poda_Ordenacion_Dinamica(const Parchis &actual, int jugador, int profundidad, int profundidad_max, 
      color &c_piece, int &id_piece, int &dice, Heuristic *heuristic,
      float alpha, float beta) const;


   /**
    * @brief Implementación del método think que decide el mejor movimiento posible
    * a partir del estado actual del tablero.
    * 
    * Utiliza el algoritmo Descenso Iterativo para decidir el mejor movimiento.
    * 
    * @param actual Estado actual del juego
    * @param jugador Id del jugador actual
    * @param c_piece Color de la ficha
    * @param id_piece Id de la ficha
    * @param dice Número de dado
    * @param heuristic Heurística a utilizar para la valoración de los estados
    */
   float DescensoIterativo(const Parchis &actual, int jugador,
      color &c_piece, int &id_piece, int &dice, Heuristic *heuristic) const;
   
};


class ValoracionTest: public Heuristic{
   protected:
      virtual float getHeuristic(const Parchis &estado, int jugador) const;
};


class Heuristica1: public Heuristic{
   protected:
      virtual float getHeuristic(const Parchis &estado, int jugador) const;
};

class Heuristica2: public Heuristic{
   protected:
      virtual float getHeuristic(const Parchis &estado, int jugador) const;
};





#endif
