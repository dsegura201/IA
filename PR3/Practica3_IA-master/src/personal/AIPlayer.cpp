/*
 * Inteligencia Artificial - Práctica 3: ParCheckers
 * Autor: David Segura Sánchez
 * Doble Grado en Informática y Matemáticas - Universidad de Granada
 *
 * Solución sobre el simulador proporcionado por el profesorado. Los métodos básicos del tutorial (jugador aleatorio, ficha más adelantada y Minimax) son código base de la asignatura.
 */

#include "AIPlayer.h"
#include "../../include/model/Parchis.h"

const float masinf = 9999999999.0, menosinf = -9999999999.0;
const float gana = masinf / 10.f, pierde = menosinf / 10.f;
const int num_pieces = 2;
const int PROFUNDIDAD_MINIMAX = 4;  // Umbral maximo de profundidad para el metodo MiniMax
const int PROFUNDIDAD_ALFABETA = 8; // Umbral maximo de profundidad para la poda Alfa_Beta

const float epsilon = 0.5f; // Epsilon para la poda probabilística

bool AIPlayer::move()
{
   cout << COUT_ORANGE_BOLD << "Realizo un movimiento automatico" << COUT_NOCOLOR << endl;

   color c_piece;
   int id_piece;
   int dice;
   think(c_piece, id_piece, dice);

   cout << COUT_ORANGE_BOLD << "Movimiento elegido: " << str(c_piece) << " " << id_piece << " " << dice << COUT_NOCOLOR << endl;

   actual->movePiece(c_piece, id_piece, dice);
   return true;
}

float ValoracionTest::getHeuristic(const Parchis &estado, int jugador) const
{

   int ganador = estado.getWinner();
   int oponente = (jugador + 1) % 2;

   // Si hay un ganador, devuelvo más/menos infinito, según si he ganado yo o el oponente.
   if (ganador == jugador)
   {
      return gana;
   }
   else if (ganador == oponente)
   {
      return pierde;
   }
   else
   {
      // Colores que juega mi jugador y colores del oponente
      vector<color> my_colors = estado.getPlayerColors(jugador);
      vector<color> op_colors = estado.getPlayerColors(oponente);

      // Recorro todas las fichas de mi jugador
      int puntuacion_jugador = 0;
      // Recorro colores de mi jugador.
      for (int i = 0; i < my_colors.size(); i++)
      {
         color c = my_colors[i];
         // Recorro las fichas de ese color.
         for (int j = 0; j < num_pieces; j++)
         {
            // Valoro positivamente que la ficha esté en casilla segura o meta.
            if (estado.isSafePiece(c, j))
            {
               puntuacion_jugador++;
            }
            else if (estado.getBoard().getPiece(c, j).get_box().type == goal)
            {
               puntuacion_jugador += 5;
            }
         }
      }

      // Recorro todas las fichas del oponente
      int puntuacion_oponente = 0;
      // Recorro colores del oponente.
      for (int i = 0; i < op_colors.size(); i++)
      {
         color c = op_colors[i];
         // Recorro las fichas de ese color.
         for (int j = 0; j < num_pieces; j++)
         {
            if (estado.isSafePiece(c, j))
            {
               // Valoro negativamente que la ficha esté en casilla segura o meta.
               puntuacion_oponente++;
            }
            else if (estado.getBoard().getPiece(c, j).get_box().type == goal)
            {
               puntuacion_oponente += 5;
            }
         }
      }

      // Devuelvo la puntuación de mi jugador menos la puntuación del oponente.
      return puntuacion_jugador - puntuacion_oponente;
   }
}

float valorarJugador(const Parchis &estado, int jugador)
{

   float puntuacion_jugador = 0;

   const float PESO_META = 20.0f;
   const float PESO_CASA = 10.0f;
   const float PESO_SEGURO = 20.0f;
   const float PESO_COMER = 40.0f;
   const float DISTANCIA_TOTAL = 100.0f;
   const float PESO_REBOTE = 100.0f;

   // Colores que juega mi jugador y colores del oponente
   vector<color> colors = estado.getPlayerColors(jugador);

   // Recorrer colores y fichas
   for (color c : colors)
   {
      for (int j = 0; j < num_pieces; j++)
      {
         // Obtener la casilla
         const Box &box = estado.getBoard().getPiece(c, j).get_box();
         box_type type = box.type;

         // Si la ficha está en la meta o en la recta final, valoro positivamente
         if (type == final_queue || type == goal)
         {
            puntuacion_jugador += PESO_META;
         }
         // En otro caso (casa), valoro negativamente
         else if (type == home)
         {
            puntuacion_jugador -= PESO_CASA;
         }

         // Si la ficha está en una casilla segura
         if (estado.isSafePiece(c, j))
         {
            puntuacion_jugador += PESO_SEGURO;
         }
         // Si en este estado se ha comido una ficha QUE NO SEA MIA!!
         else if (estado.isEatingMove() && estado.eatenPiece().first != colors[0] && estado.eatenPiece().first != colors[1])
         {
            puntuacion_jugador += PESO_COMER;
         }

         // Valorar positivamente la distancia a la meta
         puntuacion_jugador += DISTANCIA_TOTAL - estado.distanceToGoal(c, j);
      }
   }

   // Penalizar mucho si rebota
   if (estado.goalBounce())
   {
      puntuacion_jugador -= PESO_REBOTE;
   }

   return puntuacion_jugador;
}

float ValoracionTest2::getHeuristic(const Parchis &estado, int jugador) const
{
   int ganador = estado.getWinner();
   int oponente = (jugador + 1) % 2;

   if (ganador == jugador)
      return gana;
   else if (ganador == oponente)
      return pierde;
   else
   {
      float puntuacion_jugador = valorarJugador(estado, jugador);
      float puntuacion_oponente = valorarJugador(estado, oponente);

      // Devuelvo la puntuación de mi jugador menos la puntuación del oponente.
      return puntuacion_jugador - puntuacion_oponente;
   }
}

void AIPlayer::think(color &c_piece, int &id_piece, int &dice) const
{
   float valor = 0.0;
   float alfa = menosinf, beta = masinf; // Cotas iniciales de la poda AlfaBeta

   ValoracionTest valoracionTest;
   ValoracionTest2 valoracionTest2; // Mi heurística

   switch (id)
   {
   case 0:
      valor = Poda_AlfaBeta(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice,
                            alfa, beta, &valoracionTest);
      break;
   case 1: // esta es la buena
      valor = Poda_AlfaBeta(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice,
                            alfa, beta, &valoracionTest2);
      break;
   case 2:
      valor = Poda_AlfaBeta_Dinamica(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice,
                                     alfa, beta, &valoracionTest);
      break;
   case 3:
      valor = Poda_AlfaBeta_Dinamica(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice,
                                     alfa, beta, &valoracionTest2);
      break;
   case 4:
      valor = Poda_AlfaBeta_Probabilistica(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice,
                                           alfa, beta, &valoracionTest);
      break;
   case 5:
      valor = Poda_AlfaBeta_Probabilistica(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice,
                                           alfa, beta, &valoracionTest2);
      break;
   case 6:
      valor = Poda_AlfaBeta_Dinamica_Ordenada(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice,
                                              alfa, beta, &valoracionTest2);
      break;
   }

   // Mostrar el valor de utilidad y la acción decidida (opcional para depuración)
   cout << "Valor: " << valor
        << " | Acción: " << str(c_piece)
        << " " << id_piece
        << " " << dice << endl;
}

int AIPlayer::calcularProfundidad(const Parchis &estado, int jugador, int profundidad_max) const
{
   // 1. Obtener la ramificación actual
   vector<ParchisSis> hijos = estado.getChildrenList();
   int ramificacion = hijos.size();

   // 2. Contar las fichas que ya están en meta
   int fichas_meta = fichasEnMeta(estado);

   // 3. Ajustar profundidad dinámicamente
   int nueva_profundidad = profundidad_max;

   if (ramificacion <= 8)
      nueva_profundidad += 1;

   if (fichas_meta >= 4)
      nueva_profundidad += 1;

   if (fichas_meta >= 5)
      nueva_profundidad += 2;

   if (ramificacion <= 4)
      nueva_profundidad += 1;

   return nueva_profundidad;
}

float AIPlayer::Poda_AlfaBeta_Dinamica_Ordenada(const Parchis &estado, int jugador, int profundidad, int profundidad_max,
                                                color &c_piece, int &id_piece, int &dice, float alpha, float beta,
                                                Heuristic *heuristica) const
{
   // 1. Límite de nodos
   if (NodeCounter::isLimitReached())
   {
      return heuristica->evaluate(estado, jugador);
   }

   // 2. Profundidad máxima o estado terminal
   if (profundidad == profundidad_max || estado.gameOver())
   {
      return heuristica->evaluate(estado, jugador);
   }

   // 3. Obtener lista de hijos
   vector<ParchisSis> hijos = estado.getChildrenList();

   // 4. En la raíz (profundidad 0): ordenar hijos y ajustar profundidad máxima
   int nueva_profundidad_max = profundidad_max;
   if (profundidad == 0)
   {
      // Ordenar descendente por valor heurístico (mejor primero)
      sort(hijos.begin(), hijos.end(), [&](const ParchisSis &a, const ParchisSis &b)
           { return heuristica->evaluate(*a, jugador) > heuristica->evaluate(*b, jugador); });

      // Calcular nueva profundidad máxima
      nueva_profundidad_max = calcularProfundidad(estado, jugador, profundidad_max);
   }

   // 5. Poda Alfa-Beta clásica con nueva profundidad máxima y ordenación
   if (estado.getCurrentPlayerId() == jugador)
   {
      // Nodo MAX
      float valor = alpha;

      for (auto &hijo : hijos)
      {
         float hijo_valor = Poda_AlfaBeta_Dinamica_Ordenada(*hijo, jugador, profundidad + 1, nueva_profundidad_max,
                                                            c_piece, id_piece, dice, valor, beta, heuristica);

         if (hijo_valor > valor)
         {
            valor = hijo_valor;

            if (profundidad == 0)
            {
               // Guardar mejor jugada en la raíz
               c_piece = hijo.getMovedColor();
               id_piece = hijo.getMovedPieceId();
               dice = hijo.getMovedDiceValue();
            }
         }

         if (valor >= beta)
         {
            return valor; // Poda beta
         }
      }
      return valor;
   }
   else
   {
      // Nodo MIN
      float valor = beta;

      for (auto &hijo : hijos)
      {
         float hijo_valor = Poda_AlfaBeta_Dinamica_Ordenada(*hijo, jugador, profundidad + 1, nueva_profundidad_max,
                                                            c_piece, id_piece, dice, alpha, valor, heuristica);

         if (hijo_valor < valor)
         {
            valor = hijo_valor;

            if (profundidad == 0)
            {
               // Guardar mejor jugada en la raíz
               c_piece = hijo.getMovedColor();
               id_piece = hijo.getMovedPieceId();
               dice = hijo.getMovedDiceValue();
            }
         }

         if (valor <= alpha)
         {
            return valor; // Poda alfa
         }
      }
      return valor;
   }
}

float AIPlayer::Poda_AlfaBeta_Probabilistica(const Parchis &estado, int jugador, int profundidad, int profundidad_max,
                                             color &c_piece, int &id_piece, int &dice, float alpha, float beta,
                                             Heuristic *heuristica) const
{
   // 1. Límite de nodos
   if (NodeCounter::isLimitReached())
   {
      return heuristica->evaluate(estado, jugador);
   }

   // 2. Profundidad máxima o estado terminal
   if (profundidad == profundidad_max || estado.gameOver())
   {
      return heuristica->evaluate(estado, jugador);
   }

   // 3. Obtener hijos
   ParchisBros hijos = estado.getChildren();

   if (jugador == estado.getCurrentPlayerId())
   {
      // Nodo MAX
      float valor = alpha;

      for (ParchisBros::Iterator it = hijos.begin(); it != hijos.end(); ++it)
      {
         // Llamada recursiva
         float hijo_valor = Poda_AlfaBeta_Probabilistica(*it, jugador, profundidad + 1, profundidad_max,
                                                         c_piece, id_piece, dice, valor, beta, heuristica);

         if (hijo_valor > valor)
         {
            valor = hijo_valor;

            if (profundidad == 0)
            {
               // Guardar mejor jugada en la raíz
               c_piece = it.getMovedColor();
               id_piece = it.getMovedPieceId();
               dice = it.getMovedDiceValue();
            }
         }

         // Poda beta tradicional
         if (valor >= beta)
         {
            return valor;
         }

         // Poda probabilística
         if (beta - valor < epsilon)
         {
            return valor;
         }
      }

      return valor;
   }
   else
   {
      // Nodo MIN
      float valor = beta;

      for (ParchisBros::Iterator it = hijos.begin(); it != hijos.end(); ++it)
      {
         // Llamada recursiva
         float hijo_valor = Poda_AlfaBeta_Probabilistica(*it, jugador, profundidad + 1, profundidad_max,
                                                         c_piece, id_piece, dice, alpha, valor, heuristica);

         if (hijo_valor < valor)
         {
            valor = hijo_valor;

            if (profundidad == 0)
            {
               // Guardar mejor jugada en la raíz
               c_piece = it.getMovedColor();
               id_piece = it.getMovedPieceId();
               dice = it.getMovedDiceValue();
            }
         }

         // Poda alfa tradicional
         if (valor <= alpha)
         {
            return valor;
         }

         // Poda probabilística
         if (valor - alpha < epsilon)
         {
            return valor;
         }
      }

      return valor;
   }
}

int AIPlayer::fichasEnMeta(const Parchis &estado) const
{
   int total = 0;

   // Recorre todos los colores de los dos jugadores
   for (color c : Parchis::game_colors)
   {
      total += estado.piecesAtGoal(c);
   }

   return total;
}

float AIPlayer::Poda_AlfaBeta_Dinamica(const Parchis &estado, int jugador, int profundidad, int profundidad_max,
                                       color &c_piece, int &id_piece, int &dice, float alpha, float beta,
                                       Heuristic *heuristica) const
{
   // 1. Límite de nodos
   if (NodeCounter::isLimitReached())
   {
      return heuristica->evaluate(estado, jugador);
   }

   // 2. Profundidad máxima o estado terminal
   if (profundidad == profundidad_max || estado.gameOver())
   {
      return heuristica->evaluate(estado, jugador);
   }

   vector<ParchisSis> hijos = estado.getChildrenList();
   int nueva_profundidad_max = profundidad_max;

   if (profundidad == 0)
   {
      int ramificacion = hijos.size();

      if (ramificacion <= 8)
         nueva_profundidad_max += 1;

      int fichas_meta = fichasEnMeta(estado);

      if (fichas_meta >= 4)
         nueva_profundidad_max += 1;

      if (fichas_meta >= 5)
         nueva_profundidad_max += 1;

      if (ramificacion <= 4)
         nueva_profundidad_max += 1;
   }

   // 5. Poda alfa-beta clásica con la nueva profundidad
   if (jugador == estado.getCurrentPlayerId())
   {
      // Nodo MAX
      float valor = alpha;

      for (auto &hijo : hijos)
      {
         float hijo_valor = Poda_AlfaBeta_Dinamica(*hijo, jugador, profundidad + 1, nueva_profundidad_max,
                                                   c_piece, id_piece, dice, valor, beta, heuristica);

         if (hijo_valor > valor)
         {
            valor = hijo_valor;

            if (profundidad == 0)
            {
               c_piece = hijo.getMovedColor();
               id_piece = hijo.getMovedPieceId();
               dice = hijo.getMovedDiceValue();
            }
         }

         if (valor >= beta)
         {
            return valor;
         }
      }
      return valor;
   }
   else
   {
      // Nodo MIN
      float valor = beta;

      for (auto &hijo : hijos)
      {
         float hijo_valor = Poda_AlfaBeta_Dinamica(*hijo, jugador, profundidad + 1, nueva_profundidad_max,
                                                   c_piece, id_piece, dice, alpha, valor, heuristica);

         if (hijo_valor < valor)
         {
            valor = hijo_valor;

            if (profundidad == 0)
            {
               c_piece = hijo.getMovedColor();
               id_piece = hijo.getMovedPieceId();
               dice = hijo.getMovedDiceValue();
            }
         }

         if (valor <= alpha)
         {
            return valor;
         }
      }
      return valor;
   }
}

float AIPlayer::Poda_AlfaBeta(const Parchis &estado, int jugador, int profundidad, int profundidad_max,
                              color &c_piece, int &id_piece, int &dice, float alpha, float beta,
                              Heuristic *heuristica) const
{
   // 1. Límite de nodos
   if (NodeCounter::isLimitReached())
   {
      return heuristica->evaluate(estado, jugador);
   }

   // 2. Profundidad máxima o estado terminal
   if (profundidad == profundidad_max || estado.gameOver())
   {
      return heuristica->evaluate(estado, jugador);
   }

   // 3. Obtener hijos
   ParchisBros hijos = estado.getChildren();

   if (jugador == estado.getCurrentPlayerId())
   {
      // Nodo MAX
      float valor = alpha;

      for (ParchisBros::Iterator it = hijos.begin(); it != hijos.end(); ++it)
      {
         // Llamada recursiva
         float hijo_valor = Poda_AlfaBeta(*it, jugador, profundidad + 1, profundidad_max,
                                          c_piece, id_piece, dice, valor, beta, heuristica);

         if (hijo_valor > valor)
         {
            valor = hijo_valor;

            if (profundidad == 0)
            {
               // Guardar mejor jugada en la raíz
               c_piece = it.getMovedColor();
               id_piece = it.getMovedPieceId();
               dice = it.getMovedDiceValue();
            }
         }

         // Poda beta
         if (valor >= beta)
         {
            return valor;
         }
      }

      return valor;
   }
   else
   {
      // Nodo MIN
      float valor = beta;

      for (ParchisBros::Iterator it = hijos.begin(); it != hijos.end(); ++it)
      {
         // Llamada recursiva
         float hijo_valor = Poda_AlfaBeta(*it, jugador, profundidad + 1, profundidad_max,
                                          c_piece, id_piece, dice, alpha, valor, heuristica);

         if (hijo_valor < valor)
         {
            valor = hijo_valor;

            if (profundidad == 0)
            {
               // Guardar mejor jugada en la raíz
               c_piece = it.getMovedColor();
               id_piece = it.getMovedPieceId();
               dice = it.getMovedDiceValue();
            }
         }

         // Poda alfa
         if (valor <= alpha)
         {
            return valor;
         }
      }

      return valor;
   }
}

void AIPlayer::thinkAleatorio(color &c_piece, int &id_piece, int &dice) const
{
   // IMPLEMENTACIÓN INICIAL DEL AGENTE
   // Esta implementación realiza un movimiento aleatorio.
   // Se proporciona como ejemplo, pero se debe cambiar por una que realice un movimiento inteligente
   // como lo que se muestran al final de la función.

   // OBJETIVO: Asignar a las variables c_piece, id_piece, dice (pasadas por referencia) los valores,
   // respectivamente, de:
   // - color de ficha a mover
   // - identificador de la ficha que se va a mover
   // - valor del dado con el que se va a mover la ficha.

   // El id de mi jugador actual.
   int player = actual->getCurrentPlayerId();

   // Vector que almacenará los dados que se pueden usar para el movimiento
   vector<int> current_dices;
   // Vector que almacenará los ids de las fichas que se pueden mover para el dado elegido.
   vector<tuple<color, int>> current_pieces;

   // Se obtiene el vector de dados que se pueden usar para el movimiento
   current_dices = actual->getAvailableNormalDices(player);
   // Elijo un dado de forma aleatoria.
   dice = current_dices[rand() % current_dices.size()];

   // Se obtiene el vector de fichas que se pueden mover para el dado elegido
   current_pieces = actual->getAvailablePieces(player, dice);

   // Si tengo fichas para el dado elegido muevo una al azar.
   if (current_pieces.size() > 0)
   {
      int random_id = rand() % current_pieces.size();
      id_piece = get<1>(current_pieces[random_id]); // get<i>(tuple<...>) me devuelve el i-ésimo
      c_piece = get<0>(current_pieces[random_id]);  // elemento de la tupla
   }
   else
   {
      // Si no tengo fichas para el dado elegido, pasa turno (la macro SKIP_TURN me permite no mover).
      id_piece = SKIP_TURN;
      c_piece = actual->getCurrentColor(); // Le tengo que indicar mi color actual al pasar turno.
   }

   // El siguiente código se proporciona como sugerencia para iniciar la implementación del agente.

   float valor;                           // Almacena el valor con el que se etiqueta el estado tras el proceso de busqueda.
   float alpha = menosinf, beta = masinf; // Cotas iniciales de la poda AlfaBeta
   // Llamada a la función para la poda (los parámetros son solo una sugerencia, se pueden modificar).
   ValoracionTest valoracionTest;

   // ----------------------------------------------------------------- //

   // Si quiero poder manejar varios comportamientos, puedo usar la variable id del agente para usar una u otra.
   // switch (id)
   // {
   // case 0:
   //    // Mi implementación base de la poda con ValoracionTest
   //    valor = Poda_AlfaBeta(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice, alpha, beta, &valoracionTest);
   //    break;
   // case 1:
   //    // Mi implementación definitiva con la que gano a todos los ninjas.
   //    valor = Poda_Final2DefinitivaAhoraSi(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice, alpha, beta, &miValoracion3);
   //    break;
   // case 2:
   //    // Las distintas pruebas que he realizado (primera prueba)
   //    valor = Poda_AlfaBeta_Mejorada(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice, alpha, beta, &miValoracion1);
   //    break;
   // case 3:
   //    // Las distintas pruebas que he realizado (segunda prueba)
   //    valor = Poda_AlfaBeta_SegundaMejora(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice, alpha, beta, &miValoracion1);
   //    break;
   //  // ...
   // }
}

void AIPlayer::thinkFichaMasAdelantada(color &c_piece, int &id_piece, int &dice) const
{
   // Elijo el dado haciendo lo mismo que el jugador aleatorio.
   thinkAleatorio(c_piece, id_piece, dice);

   // Tras llamar a esta función, ya tengo en dice el número de dado que quiero usar.
   // Ahora, en vez de mover una ficha al azar, voy a mover (o a aplicar
   // el dado especial a) la que esté más adelantada
   // (equivalentemente, la más cercana a la meta).
   int player = actual->getCurrentPlayerId();
   vector<tuple<color, int>> current_pieces = actual->getAvailablePieces(player, dice);
   int id_ficha_mas_adelantada = -1;
   color col_ficha_mas_adelantada = none;
   int min_distancia_meta = 9999;
   for (int i = 0; i < current_pieces.size(); i++)
   {
      // distanceToGoal(color, id) devuelve la distancia a la meta de la ficha [id] del color que le indique.
      color col = get<0>(current_pieces[i]);
      int id = get<1>(current_pieces[i]);
      int distancia_meta = actual->distanceToGoal(col, id);
      if (distancia_meta < min_distancia_meta)
      {
         min_distancia_meta = distancia_meta;
         id_ficha_mas_adelantada = id;
         col_ficha_mas_adelantada = col;
      }
   }
   // Si no he encontrado ninguna ficha, paso turno.
   if (id_ficha_mas_adelantada == -1)
   {
      id_piece = SKIP_TURN;
      c_piece = actual->getCurrentColor(); // Le tengo que indicar mi color actual al pasar turno.
   }
   // En caso contrario, moveré la ficha más adelantada.
   else
   {
      id_piece = id_ficha_mas_adelantada;
      c_piece = col_ficha_mas_adelantada;
   }
}

void AIPlayer::thinkMejorOpcion(color &c_piece, int &id_piece, int &dice) const
{
   // Vamos a mirar todos los posibles movimientos del jugador actual accediendo a los hijos del estado actual.
   // Cuando ya he recorrido todos los hijos, la función devuelve el estado actual. De esta forma puedo saber
   // cuándo paro de iterar.
   // Para ello, vamos a iterar sobre los hijos con la función de Parchis getChildren().
   // Esta función devuelve un objeto de la clase ParchisBros, que es una estructura iterable
   // sobre la que se pueden recorrer todos los hijos del estado sobre el que se llama.
   ParchisBros hijos = actual->getChildren();
   bool me_quedo_con_esta_accion = false;
   // La clase ParchisBros viene con un iterador muy útil y sencillo de usar.
   // Al hacer begin() accedemos al primer hijo de la rama,
   // y cada vez que hagamos ++it saltaremos al siguiente hijo.
   // Comparando con el iterador end() podemos consultar cuándo hemos terminado de visitar los hijos.
   for (ParchisBros::Iterator it = hijos.begin();
        it != hijos.end() and !me_quedo_con_esta_accion; ++it)
   {
      Parchis siguiente_hijo = *it;
      // Si en el movimiento elegido comiera ficha, llegara a la meta o ganara, me quedo con esa acción.
      // Termino el bucle en este caso.
      if (siguiente_hijo.isEatingMove() or
          siguiente_hijo.isGoalMove() or
          (siguiente_hijo.gameOver() and siguiente_hijo.getWinner() == this->jugador))
      {
         me_quedo_con_esta_accion = true;
         c_piece = it.getMovedColor();
         id_piece = it.getMovedPieceId();
         dice = it.getMovedDiceValue();
      }
   }
   // Si he encontrado una acción que me interesa, la guardo en las variables pasadas por referencia.
   // (Ya lo he hecho antes, cuando les he asignado los valores con el iterador).
   // Si no he encontrado ninguna acción que me interese, voy a mover la ficha más adelantada como en el caso
   // anterior.
   if (!me_quedo_con_esta_accion)
   {
      thinkFichaMasAdelantada(c_piece, id_piece, dice);
   }
}

float AIPlayer::Minimax_Limitado(const Parchis &actual, int jugador, int profundidad, int profundidad_max, color &c_piece, int &id_piece, int &dice, Heuristic *heuristic) const
{
   if (profundidad == profundidad_max || actual.gameOver())
   { // Nodo terminal o profundidad límite: llamo a la función heurística
      // IMPORTANTE: USAMOS EL MÉTODO evaluate AUNQUE HAYAMOS REDEFINIDO LA CLASE HEURISTIC
      return heuristic->evaluate(actual, jugador);
   }
   else if (actual.getCurrentPlayerId() == jugador)
   { // Nodo MAX
      float valor = menosinf;
      // Obtengo los hijos del nodo actual y los recorro
      ParchisBros rama = actual.getChildren();
      for (ParchisBros::Iterator it = rama.begin(); it != rama.end(); ++it)
      {
         Parchis nuevo_hijo = *it;
         // Verificar si hemos alcanzado el límite
         if (NodeCounter::isLimitReached())
         {
            cout << "Límite de nodos alcanzado, devolviendo el mejor nodo parcial" << endl;
            if (profundidad == 0)
            {
               c_piece = it.getMovedColor();
               id_piece = it.getMovedPieceId();
               dice = it.getMovedDiceValue();
            }
            return valor;
         }
         // Búsqueda en profundidad (llamada recursiva)
         float new_val = Minimax_Limitado(nuevo_hijo, jugador, profundidad + 1, profundidad_max, c_piece,
                                          id_piece, dice, heuristic);
         if (new_val > valor)
         {
            // Me voy quedando con el máximo
            valor = new_val;
            if (profundidad == 0)
            {
               // Almaceno el movimiento que me ha llevado al mejor valor (solo en la raíz)
               c_piece = it.getMovedColor();
               id_piece = it.getMovedPieceId();
               dice = it.getMovedDiceValue();
            }
         }
      }
      return valor;
   }
   else
   { // Nodo MIN
      float valor = masinf;
      // Obtengo los hijos del nodo actual y los recorro
      ParchisBros rama = actual.getChildren();
      for (ParchisBros::Iterator it = rama.begin(); it != rama.end(); ++it)
      {
         Parchis nuevo_hijo = *it;
         // Verificar si hemos alcanzado el límite
         if (NodeCounter::isLimitReached())
         {
            cout << "Límite de nodos alcanzado, devolviendo el mejor nodo parcial" << endl;
            return heuristic->evaluate(actual, jugador);
         }
         // Búsqueda en profundidad (llamada recursiva)
         float new_val = Minimax_Limitado(nuevo_hijo, jugador, profundidad + 1, profundidad_max, c_piece,
                                          id_piece, dice, heuristic);
         // Me voy quedando con el mínimo
         if (new_val < valor)
         {
            valor = new_val;
         }
      }
      return valor;
   }
}

float AIPlayer::Minimax(const Parchis &actual, int jugador, int profundidad, int profundidad_max,
                        color &c_piece, int &id_piece, int &dice, Heuristic *heuristic) const
{
   if (profundidad == profundidad_max || actual.gameOver())
   { // Nodo terminal o profundidad límite: llamo a la función heurística
      // IMPORTANTE: USAMOS EL MÉTODO evaluate AUNQUE HAYAMOS REDEFINIDO LA CLASE HEURISTIC
      return heuristic->evaluate(actual, jugador);
   }
   // Comparo mi jugador con el actual de la partida para saber en qué tipo de nodo estoy
   else if (actual.getCurrentPlayerId() == jugador)
   {                          // Nodo MAX
      float valor = menosinf; // Inicialización lo más pequeña posible para ir calculando el máximo
      // Obtengo los hijos del nodo actual y los recorro
      ParchisBros rama = actual.getChildren();
      for (ParchisBros::Iterator it = rama.begin(); it != rama.end(); ++it)
      {
         Parchis nuevo_hijo = *it;
         // Búsqueda en profundidad (llamada recursiva)
         float new_val = Minimax(nuevo_hijo, jugador, profundidad + 1, profundidad_max, c_piece, id_piece, dice,
                                 heuristic);
         if (new_val > valor)
         {
            // Me voy quedando con el máximo
            valor = new_val;
            if (profundidad == 0)
            {
               // Almaceno el movimiento que me ha llevado al mejor valor (solo en la raíz)
               c_piece = it.getMovedColor();
               id_piece = it.getMovedPieceId();
               dice = it.getMovedDiceValue();
            }
         }
      }
      return valor;
   }
   else
   {                        // Nodo MIN
      float valor = masinf; // Inicialización lo más grande posible para ir calculando el mínimo
      // Obtengo los hijos del nodo actual y los recorro
      ParchisBros rama = actual.getChildren();
      for (ParchisBros::Iterator it = rama.begin(); it != rama.end(); ++it)
      {
         Parchis nuevo_hijo = *it;
         // Búsqueda en profundidad (llamada recursiva)
         float new_val = Minimax(nuevo_hijo, jugador, profundidad + 1, profundidad_max, c_piece, id_piece, dice,
                                 heuristic);
         // Me voy quedando con el mínimo
         if (new_val < valor)
         {
            valor = new_val;
         }
      }
      return valor;
   }
}