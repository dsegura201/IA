# include "AIPlayer.h"
# include "../../include/model/Parchis.h"

const float masinf = 9999999999.0, menosinf = -9999999999.0;
const float gana = masinf / 10.f, pierde = menosinf / 10.f;
const int num_pieces = 2;
const int num_colors_per_player = 2; // Cada jugador tiene 2 colores (ej. 0: yellow & red, 1: blue & green)
const int num_jugadores = 2;
const int PROFUNDIDAD_MINIMAX = 5;  // Umbral maximo de profundidad para el metodo MiniMax
const int PROFUNDIDAD_ALFABETA = 8; // Umbral maximo de profundidad para la poda Alfa_Beta

bool AIPlayer::move(){
   cout << COUT_ORANGE_BOLD << "Realizo un movimiento automatico" << COUT_NOCOLOR << endl;

   color c_piece;
   int id_piece;
   int dice;
   think(c_piece, id_piece, dice);

   cout << COUT_ORANGE_BOLD << "Movimiento elegido: " << str(c_piece) << " " << id_piece << " " << dice << COUT_NOCOLOR << endl;

   actual->movePiece(c_piece, id_piece, dice);
   return true;
}

void AIPlayer::think(color& c_piece, int& id_piece, int& dice) const{
   
   // OBJETIVO: Asignar a las variables c_piece, id_piece, dice (pasadas por referencia) los valores,
   // respectivamente, de:
   // - color de ficha a mover
   // - identificador de la ficha que se va a mover
   // - valor del dado con el que se va a mover la ficha.


   float valor = NAN;                        // Valoración del movimiento que se va a realizar
   float alpha = menosinf, beta = masinf;    // Cotas iniciales de la poda AlfaBeta
   ValoracionTest valoracionTest;
   Heuristica1 heuristica1;
   Heuristica2 heuristica2;

   switch (id)
   {
      case 0:
         valor = Poda_AlfaBeta(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice, &valoracionTest, alpha, beta);
         break;
      case 1:
         // Definitiva 
         valor = DescensoIterativo(*actual, jugador, c_piece, id_piece, dice, &heuristica1);
         break;
      case 2:
         thinkAleatorio(c_piece, id_piece, dice);
         break;
      case 3:
         thinkFichaMasAdelantada(c_piece, id_piece, dice);
         break;
      case 4:
         thinkMejorOpcion(c_piece, id_piece, dice);
         break;
      case 5:
         valor = Minimax(*actual, jugador, 0, PROFUNDIDAD_MINIMAX, c_piece, id_piece, dice, &heuristica1);
         break;
      case 6:
         valor = MinimaxLimitado(*actual, jugador, 0, PROFUNDIDAD_MINIMAX, c_piece, id_piece, dice, &heuristica1);
         break;
      case 7:
         valor = Poda_AlfaBeta(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice, &valoracionTest, alpha, beta);
         break;
      case 8:
         valor = Poda_AlfaBeta(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice, &heuristica1, alpha, beta);
         break;
      case 9:
         valor = Poda_AlfaBeta(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice, &heuristica2, alpha, beta);
         break;
      case 10:
         valor = Poda_Dinamica(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice, &heuristica1, alpha, beta);
         break;
      case 11:
         valor = Poda_Dinamica(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice, &heuristica2, alpha, beta);
         break;
      case 12:
         valor = Poda_Ordenacion(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice, &heuristica1, alpha, beta);
         break;
      case 13:
         valor = Poda_Ordenacion(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice, &heuristica2, alpha, beta);
         break;
      case 14:
         valor = Poda_Ordenacion_Dinamica(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice, &valoracionTest, alpha, beta);
         break;
      case 15:
         valor = Poda_Ordenacion_Dinamica(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice, &heuristica1, alpha, beta);
         break;
      case 16:
         valor = Poda_Ordenacion_Dinamica(*actual, jugador, 0, PROFUNDIDAD_ALFABETA, c_piece, id_piece, dice, &heuristica2, alpha, beta);
         break;
      case 17:
         valor = DescensoIterativo(*actual, jugador, c_piece, id_piece, dice, &valoracionTest);
         break;
      case 18:
         valor = DescensoIterativo(*actual, jugador, c_piece, id_piece, dice, &heuristica1);
         break;
      case 19:
         valor = DescensoIterativo(*actual, jugador, c_piece, id_piece, dice, &heuristica2);
         break;
   }

   cout << "Valor MiniMax: " << valor << " Accion: " << str(c_piece) << " " << id_piece << " " << dice << endl;
}



void AIPlayer::thinkAleatorio(color& c_piece, int& id_piece, int& dice) const{
   // Implementación del método think que realiza un movimiento aleatorio.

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
   if (current_pieces.size() > 0){
      int random_id = rand() % current_pieces.size();
      id_piece = get<1>(current_pieces[random_id]); // get<i>(tuple<...>) me devuelve el i-ésimo
      c_piece = get<0>(current_pieces[random_id]); // elemento de la tupla
   }
   else{
      // Si no tengo fichas para el dado elegido, pasa turno (la macro SKIP_TURN me permite no mover).
      id_piece = SKIP_TURN;
      c_piece = actual->getCurrentColor(); // Le tengo que indicar mi color actual al pasar turno.
   }
}

void AIPlayer::thinkFichaMasAdelantada(color &c_piece, int &id_piece, int &dice) const
{
   // Elijo el dado haciendo lo mismo que el jugador aleatorio.
   thinkAleatorio(c_piece, id_piece, dice);

   // Tras llamar a esta función, ya tengo en dice el número de dado que quiero usar.
   // Ahora, en vez de mover una ficha al azar, voy a mover la que esté más adelantada
   int player = actual->getCurrentPlayerId();

   vector<tuple<color, int>> current_pieces = actual->getAvailablePieces(player, dice);
   
   int id_ficha_mas_adelantada = -1;
   color col_ficha_mas_adelantada = none;
   int min_distancia_meta = 9999;
   for (int i = 0; i < current_pieces.size(); i++){
      // distanceToGoal(color, id) devuelve la distancia a la meta de la ficha [id] del color que le indique.
      color col = get<0>(current_pieces[i]);
      int id = get<1>(current_pieces[i]);
      int distancia_meta = actual->distanceToGoal(col, id);
      
      if (distancia_meta < min_distancia_meta){
         min_distancia_meta = distancia_meta;
         id_ficha_mas_adelantada = id;
         col_ficha_mas_adelantada = col;
      }
   }

   // Si no he encontrado ninguna ficha, paso turno.
   if (id_ficha_mas_adelantada == -1){
      id_piece = SKIP_TURN;
      c_piece = actual->getCurrentColor(); // Le tengo que indicar mi color actual al pasar turno.
   }
   // En caso contrario, moveré la ficha más adelantada.
   else{
      id_piece = id_ficha_mas_adelantada;
      c_piece = col_ficha_mas_adelantada;
   }
}

void AIPlayer::thinkMejorOpcion(color &c_piece, int &id_piece, int &dice) const
{
   // Vamos a mirar todos los posibles movimientos del jugador actual accediendo a los hijos del estado actual.
   // Cuando ya he recorrido todos los hijos, la función devuelve el estado actual. De esta forma puedo saber cuándo paro de iterar.
   // Para ello, vamos a iterar sobre los hijos con la función de Parchis getChildren().
   // Esta función devuelve un objeto de la clase ParchisBros, que es una estructura iterable
   // sobre la que se pueden recorrer todos los hijos del estado sobre el que se llama.
   ParchisBros hijos = actual->getChildren();
   bool me_quedo_con_esta_accion = false;
   
   // La clase ParchisBros viene con un iterador muy útil y sencillo de usar.
   // Al hacer begin() accedemos al primer hijo de la rama,
   // y cada vez que hagamos ++it saltaremos al siguiente hijo.
   // Comparando con el iterador end() podemos consultar cuándo hemos terminado de visitar los hijos.
   for ( ParchisBros::Iterator it = hijos.begin();
         it != hijos.end() and !me_quedo_con_esta_accion;
         ++it)
   {
      Parchis siguiente_hijo = *it;
      // Si en el movimiento elegido comiera ficha, llegara a la meta o ganara, me quedo con esa acción.
      // Termino el bucle en este caso.
      if (  siguiente_hijo.isEatingMove() or
            siguiente_hijo.isGoalMove() or
            (siguiente_hijo.gameOver() and siguiente_hijo.getWinner() == this->jugador))
      {
         me_quedo_con_esta_accion = true;
         c_piece  = it.getMovedColor();
         id_piece = it.getMovedPieceId();
         dice     = it.getMovedDiceValue();
      }
   }
   // Si he encontrado una acción que me interesa, la guardo en las variables pasadas por referencia.
   // (Ya lo he hecho antes, cuando les he asignado los valores con el iterador).
   // Si no he encontrado ninguna acción que me interese, voy a mover la ficha más adelantada como en el caso anterior.
   if(!me_quedo_con_esta_accion)
      thinkFichaMasAdelantada(c_piece, id_piece, dice);
}

float AIPlayer::Minimax(const Parchis &actual, int jugador, int profundidad, int profundidad_max,
                        color &c_piece, int &id_piece, int &dice, Heuristic *heuristic) const{

   if (profundidad == profundidad_max || actual.gameOver())
   {     // Nodo terminal o profundidad límite: llamo a la función heurística
         // IMPORTANTE: USAMOS EL MÉTODO evaluate AUNQUE HAYAMOS REDEFINIDO LA CLASE HEURISTIC
         return heuristic->evaluate(actual, jugador);
   }
   // Comparo mi jugador con el actual de la partida para saber en qué tipo de nodo estoy
   else if (actual.getCurrentPlayerId() == jugador)
   { // Nodo MAX
      float valor = menosinf; // Inicialización lo más pequeña posible para ir calculando el máximo
      // Obtengo los hijos del nodo actual y los recorro
      ParchisBros rama = actual.getChildren();
      for (ParchisBros::Iterator it = rama.begin(); it != rama.end(); ++it)
      {
         Parchis nuevo_hijo = *it;
         // Búsqueda en profundidad (llamada recursiva)
         float new_val = Minimax(nuevo_hijo, jugador, profundidad + 1, profundidad_max,
                                       c_piece, id_piece, dice, heuristic);
         if (new_val > valor){
            // Me voy quedando con el máximo
            valor = new_val;
            if (profundidad == 0){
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
      float valor = masinf; // Inicialización lo más grande posible para ir calculando el mínimo
      // Obtengo los hijos del nodo actual y los recorro
      ParchisBros rama = actual.getChildren();
      for (ParchisBros::Iterator it = rama.begin(); it != rama.end(); ++it)
      {
         Parchis nuevo_hijo = *it;
         // Búsqueda en profundidad (llamada recursiva)
         float new_val = Minimax(nuevo_hijo, jugador, profundidad + 1, profundidad_max,
                                 c_piece, id_piece, dice, heuristic);
         // Me voy quedando con el mínimo
         if (new_val < valor)
            valor = new_val;
            // No es necesario comprobar profundidad == 0 aquí, siempre será un nodo MAX.
      }
      return valor;
   }
}


float AIPlayer::MinimaxLimitado(const Parchis &actual, int jugador, int profundidad, int profundidad_max,
                        color &c_piece, int &id_piece, int &dice, Heuristic *heuristic) const{

   if (profundidad == profundidad_max || actual.gameOver())
   {     // Nodo terminal o profundidad límite: llamo a la función heurística
         // IMPORTANTE: USAMOS EL MÉTODO evaluate AUNQUE HAYAMOS REDEFINIDO LA CLASE HEURISTIC
         return heuristic->evaluate(actual, jugador);
   }
   // Comparo mi jugador con el actual de la partida para saber en qué tipo de nodo estoy
   else if (actual.getCurrentPlayerId() == jugador)
   { // Nodo MAX
      float valor = menosinf; // Inicialización lo más pequeña posible para ir calculando el máximo
      // Obtengo los hijos del nodo actual y los recorro
      ParchisBros rama = actual.getChildren();
      for (ParchisBros::Iterator it = rama.begin(); it != rama.end(); ++it)
      {
         Parchis nuevo_hijo = *it;

         if (NodeCounter::isLimitReached()){
            cout << "Límite de nodos alcanzado, devolviendo el mejor nodo parcial" << endl;
            // Los valores de c_piece, id_piece y dice se habrán asignado ya al detectar el mejor nodo parcial.
            // Posiblemente no sea el mejor nodo, pero es el mejor que he encontrado hasta ahora.

            // Esto supone un riesgo: puede ser que no se haya encontrado un hijo. Es decir, que no haya llegado a explorar la primera rama.
            if (profundidad == 0 && it == ++rama.begin()){
               cout << "No se ha encontrado ningún hijo, devolviendo un nodo parcial." << endl;
               // Si no he encontrado ningún hijo, devuelvo la heurística del estado actual.
               c_piece  = rama.begin().getMovedColor();
               id_piece = rama.begin().getMovedPieceId();
               dice     = rama.begin().getMovedDiceValue();

               return heuristic->evaluate(*rama.begin(), jugador);
            }

            return valor;
         }

         // Búsqueda en profundidad (llamada recursiva)
         float new_val = MinimaxLimitado(nuevo_hijo, jugador, profundidad + 1, profundidad_max,
                                       c_piece, id_piece, dice, heuristic);
         if (new_val > valor){
            // Me voy quedando con el máximo
            valor = new_val;
            if (profundidad == 0){
               // Almaceno el movimiento que me ha llevado al mejor valor (solo en la raíz)
               c_piece  = it.getMovedColor();
               id_piece = it.getMovedPieceId();
               dice     = it.getMovedDiceValue();
            }
         }
      }
      return valor;
   }
   else
   { // Nodo MIN
      float valor = masinf; // Inicialización lo más grande posible para ir calculando el mínimo
      // Obtengo los hijos del nodo actual y los recorro
      ParchisBros rama = actual.getChildren();
      for (ParchisBros::Iterator it = rama.begin(); it != rama.end(); ++it)
      {
         Parchis nuevo_hijo = *it;

         if (NodeCounter::isLimitReached()){
            cout << "Límite de nodos alcanzado. Evaluamos la heurística en el nodo actual." << endl;
            // Los valores de c_piece, id_piece y dice no son necesarios, solo se usan para el nodo MAX.
            // No se puede devolver el menor nodo parcial, puesto que no se ha recorrido el árbol completo. Podríamos estar ignorando una opción que nos haga perder.
            return heuristic->evaluate(actual, jugador);
         }

         // Búsqueda en profundidad (llamada recursiva)
         float new_val = MinimaxLimitado(nuevo_hijo, jugador, profundidad + 1, profundidad_max,
                                 c_piece, id_piece, dice, heuristic);
         // Me voy quedando con el mínimo
         if (new_val < valor)
            valor = new_val;
            // No es necesario comprobar profundidad == 0 aquí para decidir el movimiento.
            // El movimiento se decide en el nodo MAX
      }
      return valor;
   }
}


float AIPlayer::Poda_AlfaBeta(const Parchis &actual, int jugador, int profundidad, int profundidad_max, 
   color &c_piece, int &id_piece, int &dice, Heuristic *heuristic,
   float alpha, float beta) const{

   
   if (profundidad == profundidad_max || actual.gameOver())
   {     // Nodo terminal o profundidad límite: llamo a la función heurística
         // IMPORTANTE: USAMOS EL MÉTODO evaluate AUNQUE HAYAMOS REDEFINIDO LA CLASE HEURISTIC
         return heuristic->evaluate(actual, jugador);
   }
   // Comparo mi jugador con el actual de la partida para saber en qué tipo de nodo estoy
   else if (actual.getCurrentPlayerId() == jugador)
   {  // Nodo MAX
      ParchisBros rama = actual.getChildren();
      for (ParchisBros::Iterator it = rama.begin(); it != rama.end() && alpha<beta; ++it)
      {
         Parchis nuevo_hijo = *it;

         if (NodeCounter::isLimitReached()){
            cout << "Límite de nodos alcanzado, devolviendo el mejor nodo parcial" << endl;
            // Los valores de c_piece, id_piece y dice se habrán asignado ya al detectar el mejor nodo parcial.
            // Posiblemente no sea el mejor nodo, pero es el mejor que he encontrado hasta ahora.

            // Esto supone un riesgo: puede ser que no se haya encontrado un hijo. Es decir, que no haya llegado a explorar la primera rama.
            if (profundidad == 0 && it == ++rama.begin()){

               cout << "No se ha encontrado ningún hijo, devolviendo un nodo parcial." << endl;
               // Si no he encontrado ningún hijo, devuelvo la heurística del estado actual.
               c_piece  = rama.begin().getMovedColor();
               id_piece = rama.begin().getMovedPieceId();
               dice     = rama.begin().getMovedDiceValue();

               return heuristic->evaluate(*rama.begin(), jugador);
            }

            return alpha;
         }

         // Búsqueda en profundidad (llamada recursiva)
         float new_val = Poda_AlfaBeta(nuevo_hijo, jugador, profundidad + 1, profundidad_max,
                                 c_piece, id_piece, dice, heuristic,
                                 alpha, beta);
         if (new_val > alpha){
            // Me voy quedando con el máximo
            alpha = new_val;
            if (profundidad == 0){
               // Almaceno el movimiento que me ha llevado al mejor valor (solo en la raíz)
               c_piece  = it.getMovedColor();
               id_piece = it.getMovedPieceId();
               dice     = it.getMovedDiceValue();
            }
         }
      }
      return alpha;
   }
   else
   { // Nodo MIN
      // Obtengo los hijos del nodo actual y los recorro
      ParchisBros rama = actual.getChildren();
      for (ParchisBros::Iterator it = rama.begin(); it != rama.end() && alpha<beta; ++it)
      {
         Parchis nuevo_hijo = *it;

         if (NodeCounter::isLimitReached()){
            cout << "Límite de nodos alcanzado. Evaluamos la heurística en el nodo actual." << endl;
            // Los valores de c_piece, id_piece y dice no son necesarios, solo se usan para el nodo MAX.
            // No se puede devolver el menor nodo parcial, puesto que no se ha recorrido el árbol completo. Podríamos estar ignorando una opción que nos haga perder.
            return heuristic->evaluate(actual, jugador);
         }

         // Búsqueda en profundidad (llamada recursiva)
         float new_val = Poda_AlfaBeta(nuevo_hijo, jugador, profundidad + 1, profundidad_max,
                                 c_piece, id_piece, dice, heuristic,
                                 alpha, beta);
         // Me voy quedando con el mínimo
         if (new_val < beta)
            beta = new_val;
            // No es necesario comprobar profundidad == 0 aquí para decidir el movimiento.
            // El movimiento se decide en el nodo MAX
      }
      return beta;
   }
}

int AIPlayer::calcularProfundidadMaxima(const Parchis &actual, int jugador, int profundidad, int profundidad_max) const{


   const int NUM_OPCIONES_MAX = num_pieces * num_colors_per_player * 6;

   // Calculamos ahora el número de hijos del nodo actual.
   int num_hijos = 0;
   const vector<int> dices = actual.getAvailableNormalDices(jugador);
   for (auto it = dices.begin(); it != dices.end(); ++it)
   {
      // Para cada dado, obtengo las fichas que se pueden mover
      vector<tuple<color, int>> available_pieces = actual.getAvailablePieces(actual.getCurrentPlayerId(), *it);
      // Y sumo el número de fichas que se pueden mover
      num_hijos += available_pieces.size();
   }
   
   if (num_hijos <= NUM_OPCIONES_MAX/3.0)
      profundidad_max += 1;
   else if (num_hijos <= NUM_OPCIONES_MAX/2.0)
      profundidad_max += 0;
   else
      profundidad_max += -1;

   // Solo tiene en cuenta el número de hijos del nodo actual, no el número de nodos explorados.
   // Calculo el número de fichas que quedan restantes en el tablero
   int num_pieces_goal = 0;
   for (int i = 0; i < num_jugadores; i++){
      vector<color> player_colors = actual.getPlayerColors(i);
      for (color c : player_colors)
         num_pieces_goal += actual.piecesAtGoal(c); // Resto las fichas que ya están en meta
   }

   if (num_pieces_goal >= 4)
      // Si quedan pocas fichas, puedo profundizar un poco menos
      profundidad_max += num_pieces_goal + 1;

   cout << "Número de hijos del nodo actual: " << num_hijos << endl;
   cout << "Número de fichas en meta: " << num_pieces_goal << endl;
   cout << "Profundidad máxima calculada: " << profundidad_max << endl;
   return profundidad_max;
}


float AIPlayer::Poda_Dinamica(const Parchis &actual, int jugador, int profundidad, int profundidad_max,
   color &c_piece, int &id_piece, int &dice, Heuristic *heuristic,
   float alpha, float beta) const{

   
   if (profundidad == profundidad_max || actual.gameOver())
   {     // Nodo terminal o profundidad límite: llamo a la función heurística
         // IMPORTANTE: USAMOS EL MÉTODO evaluate AUNQUE HAYAMOS REDEFINIDO LA CLASE HEURISTIC
         return heuristic->evaluate(actual, jugador);
   }
   // Comparo mi jugador con el actual de la partida para saber en qué tipo de nodo estoy
   else if (actual.getCurrentPlayerId() == jugador)
   {  // Nodo MAX
      if (profundidad == 0)
         profundidad_max = calcularProfundidadMaxima(actual, jugador, profundidad, profundidad_max);
      
      ParchisBros rama = actual.getChildren();
      for (ParchisBros::Iterator it = rama.begin(); it != rama.end() && alpha<beta; ++it)
      {
         Parchis nuevo_hijo = *it;

         if (NodeCounter::isLimitReached()){
            cout << "Límite de nodos alcanzado, devolviendo el mejor nodo parcial" << endl;
            // Los valores de c_piece, id_piece y dice se habrán asignado ya al detectar el mejor nodo parcial.
            // Posiblemente no sea el mejor nodo, pero es el mejor que he encontrado hasta ahora.

            // Esto supone un riesgo: puede ser que no se haya encontrado un hijo. Es decir, que no haya llegado a explorar la primera rama.
            if (profundidad == 0 && it == ++rama.begin()){

               cout << "No se ha encontrado ningún hijo, devolviendo un nodo parcial." << endl;
               // Si no he encontrado ningún hijo, devuelvo la heurística del estado actual.
               c_piece  = rama.begin().getMovedColor();
               id_piece = rama.begin().getMovedPieceId();
               dice     = rama.begin().getMovedDiceValue();

               return heuristic->evaluate(*rama.begin(), jugador);
            }

            return alpha;
         }

         // Búsqueda en profundidad (llamada recursiva)
         float new_val = Poda_Dinamica(nuevo_hijo, jugador, profundidad + 1, profundidad_max,
                                 c_piece, id_piece, dice, heuristic,
                                 alpha, beta);
         if (new_val > alpha){
            // Me voy quedando con el máximo
            alpha = new_val;
            if (profundidad == 0){
               // Almaceno el movimiento que me ha llevado al mejor valor (solo en la raíz)
               c_piece  = it.getMovedColor();
               id_piece = it.getMovedPieceId();
               dice     = it.getMovedDiceValue();
            }
         }
      }
      return alpha;
   }
   else
   { // Nodo MIN
      // Obtengo los hijos del nodo actual y los recorro
      // Uso ParchisBros porque es más eficiente que ParchisSis
      ParchisBros rama = actual.getChildren();
      for (ParchisBros::Iterator it = rama.begin(); it != rama.end() && alpha<beta; ++it)
      {
         Parchis nuevo_hijo = *it;

         if (NodeCounter::isLimitReached()){
            cout << "Límite de nodos alcanzado. Evaluamos la heurística en el nodo actual." << endl;
            // Los valores de c_piece, id_piece y dice no son necesarios, solo se usan para el nodo MAX.
            // No se puede devolver el menor nodo parcial, puesto que no se ha recorrido el árbol completo. Podríamos estar ignorando una opción que nos haga perder.
            return heuristic->evaluate(actual, jugador);
         }

         // Búsqueda en profundidad (llamada recursiva)
         float new_val = Poda_Dinamica(nuevo_hijo, jugador, profundidad + 1, profundidad_max,
                                 c_piece, id_piece, dice, heuristic,
                                 alpha, beta);
         // Me voy quedando con el mínimo
         if (new_val < beta)
            beta = new_val;
            // No es necesario comprobar profundidad == 0 aquí para decidir el movimiento.
            // El movimiento se decide en el nodo MAX
      }
      return beta;
   }
}



float AIPlayer::Poda_Ordenacion(const Parchis &actual, int jugador, int profundidad, int profundidad_max,
   color &c_piece, int &id_piece, int &dice, Heuristic *heuristic,
   float alpha, float beta) const{

   
   if (profundidad == profundidad_max || actual.gameOver())
   {     // Nodo terminal o profundidad límite: llamo a la función heurística
         // IMPORTANTE: USAMOS EL MÉTODO evaluate AUNQUE HAYAMOS REDEFINIDO LA CLASE HEURISTIC
         return heuristic->evaluate(actual, jugador);
   }

   else if (profundidad == 0)
   {
      // Nodo MAX
      vector<ParchisSis> hijos = actual.getChildrenList();
      // Ordeno los hijos de forma en función de la heurística. Mayor valor primero
      sort(hijos.begin(), hijos.end(), [heuristic, jugador](const ParchisSis& a, const ParchisSis& b) {
         return heuristic->evaluate(*a, jugador) > heuristic->evaluate(*b, jugador);
      });
         
      
      for (int i = 0; i < hijos.size() && alpha < beta; i++)
      {
         ParchisSis hijo_i = hijos.at(i);
         Parchis nuevo_hijo = *hijo_i;

         if (NodeCounter::isLimitReached()){
            cout << "Límite de nodos alcanzado, devolviendo el mejor nodo parcial" << endl;
            // Los valores de c_piece, id_piece y dice se habrán asignado ya al detectar el mejor nodo parcial.
            // Posiblemente no sea el mejor nodo, pero es el mejor que he encontrado hasta ahora.

            // Esto supone un riesgo: puede ser que no se haya encontrado un hijo. Es decir, que no haya llegado a explorar la primera rama.
            if (i==1){

               cout << "No se ha encontrado ningún hijo, devolviendo un nodo parcial." << endl;
               // Si no he encontrado ningún hijo, devuelvo la heurística del estado actual.
               c_piece  = hijos.at(0).getMovedColor();
               id_piece = hijos.at(0).getMovedPieceId();
               dice     = hijos.at(0).getMovedDiceValue();

               return heuristic->evaluate(*hijos.at(0), jugador);
            }

            return alpha;
         }

         // Búsqueda en profundidad (llamada recursiva)
         float new_val = Poda_Ordenacion(nuevo_hijo, jugador, profundidad + 1, profundidad_max,
                                 c_piece, id_piece, dice, heuristic,
                                 alpha, beta);
         if (new_val > alpha){
            // Me voy quedando con el máximo
            alpha = new_val;
            c_piece  = hijo_i.getMovedColor();
            id_piece = hijo_i.getMovedPieceId();
            dice     = hijo_i.getMovedDiceValue();
         }
      }
      return alpha;
   }
   
   

   else if (actual.getCurrentPlayerId() == jugador)
   {  // Nodo MAX
      ParchisBros rama = actual.getChildren();
      for (ParchisBros::Iterator it = rama.begin(); it != rama.end() && alpha<beta; ++it)
      {
         Parchis nuevo_hijo = *it;

         if (NodeCounter::isLimitReached()){
            cout << "Límite de nodos alcanzado, devolviendo el mejor nodo parcial" << endl;
            // Los valores de c_piece, id_piece y dice se habrán asignado ya al detectar el mejor nodo parcial.
            // Posiblemente no sea el mejor nodo, pero es el mejor que he encontrado hasta ahora.
            return alpha;
         }

         // Búsqueda en profundidad (llamada recursiva)
         float new_val = Poda_Ordenacion(nuevo_hijo, jugador, profundidad + 1, profundidad_max,
                                 c_piece, id_piece, dice, heuristic,
                                 alpha, beta);
         if (new_val > alpha){
            // Me voy quedando con el máximo
            alpha = new_val;
         }
      }
      return alpha;
   }
   else
   { // Nodo MIN
      // Obtengo los hijos del nodo actual y los recorro
      ParchisBros rama = actual.getChildren();
      for (ParchisBros::Iterator it = rama.begin(); it != rama.end() && alpha<beta; ++it)
      {
         Parchis nuevo_hijo = *it;

         if (NodeCounter::isLimitReached()){
            cout << "Límite de nodos alcanzado. Evaluamos la heurística en el nodo actual." << endl;
            // Los valores de c_piece, id_piece y dice no son necesarios, solo se usan para el nodo MAX.
            // No se puede devolver el menor nodo parcial, puesto que no se ha recorrido el árbol completo. Podríamos estar ignorando una opción que nos haga perder.
            return heuristic->evaluate(actual, jugador);
         }

         // Búsqueda en profundidad (llamada recursiva)
         float new_val = Poda_Ordenacion(nuevo_hijo, jugador, profundidad + 1, profundidad_max,
                                 c_piece, id_piece, dice, heuristic,
                                 alpha, beta);
         // Me voy quedando con el mínimo
         if (new_val < beta)
            beta = new_val;
      }
      return beta;
   }
}


float AIPlayer::Poda_Ordenacion_Dinamica(const Parchis &actual, int jugador, int profundidad, int profundidad_max,
   color &c_piece, int &id_piece, int &dice, Heuristic *heuristic,
   float alpha, float beta) const{

   
   if (profundidad == profundidad_max || actual.gameOver())
   {     // Nodo terminal o profundidad límite: llamo a la función heurística
         // IMPORTANTE: USAMOS EL MÉTODO evaluate AUNQUE HAYAMOS REDEFINIDO LA CLASE HEURISTIC
         return heuristic->evaluate(actual, jugador);
   }

   else if (profundidad == 0)
   {
      // Nodo MAX
      vector<ParchisSis> hijos = actual.getChildrenList();

      // Ordeno los hijos de forma en función de la heurística. Mayor valor primero
      sort(hijos.begin(), hijos.end(), [heuristic, jugador](const ParchisSis& a, const ParchisSis& b) {
         return heuristic->evaluate(*a, jugador) > heuristic->evaluate(*b, jugador);
      });
      profundidad_max = calcularProfundidadMaxima(actual, jugador, profundidad, profundidad_max);
         
      
      for (int i = 0; i < hijos.size() && alpha < beta && !NodeCounter::isLimitReached(); i++)
      {
         ParchisSis hijo_i = hijos.at(i);
         Parchis nuevo_hijo = *hijo_i;

         // Búsqueda en profundidad (llamada recursiva)
         float new_val = Poda_Ordenacion_Dinamica(nuevo_hijo, jugador, profundidad + 1, profundidad_max,
                                 c_piece, id_piece, dice, heuristic,
                                 alpha, beta);
         if (new_val > alpha){
            // Me voy quedando con el máximo
            alpha = new_val;
            c_piece  = hijo_i.getMovedColor();
            id_piece = hijo_i.getMovedPieceId();
            dice     = hijo_i.getMovedDiceValue();
         }
      }


      // Comprobamos aquí por si hemos alcanzado el límite de nodos en la última opción.
      if (NodeCounter::isLimitReached()){
         cout << "Límite de nodos alcanzado, devolviendo el mejor nodo parcial" << endl;
         // Los valores de c_piece, id_piece y dice se habrán asignado ya al detectar el mejor nodo parcial.
         // Posiblemente no sea el mejor nodo, pero es el mejor que he encontrado hasta ahora.

         // Esto supone un riesgo: puede ser que no se haya encontrado un hijo. Es decir, que no haya llegado a explorar la primera rama.
         if (alpha == menosinf){

            cout << "No se ha encontrado ningún hijo, devolviendo un nodo parcial." << endl;
            // Si no he encontrado ningún hijo, devuelvo la heurística del estado actual.
            c_piece  = hijos.at(0).getMovedColor();
            id_piece = hijos.at(0).getMovedPieceId();
            dice     = hijos.at(0).getMovedDiceValue();

            return heuristic->evaluate(*hijos.at(0), jugador);
         }

         return alpha;
      }



      return alpha;
   }
   
   

   else if (actual.getCurrentPlayerId() == jugador)
   {  // Nodo MAX
      ParchisBros rama = actual.getChildren();
      for (ParchisBros::Iterator it = rama.begin(); it != rama.end() && alpha<beta; ++it)
      {
         Parchis nuevo_hijo = *it;

         if (NodeCounter::isLimitReached()){
            cout << "Límite de nodos alcanzado, devolviendo el mejor nodo parcial" << endl;
            // Los valores de c_piece, id_piece y dice se habrán asignado ya al detectar el mejor nodo parcial.
            // Posiblemente no sea el mejor nodo, pero es el mejor que he encontrado hasta ahora.
            return alpha;
         }

         // Búsqueda en profundidad (llamada recursiva)
         float new_val = Poda_Ordenacion_Dinamica(nuevo_hijo, jugador, profundidad + 1, profundidad_max,
                                 c_piece, id_piece, dice, heuristic,
                                 alpha, beta);
         if (new_val > alpha){
            // Me voy quedando con el máximo
            alpha = new_val;
         }
      }
      return alpha;
   }
   else
   { // Nodo MIN
      // Obtengo los hijos del nodo actual y los recorro
      ParchisBros rama = actual.getChildren();
      for (ParchisBros::Iterator it = rama.begin(); it != rama.end() && alpha<beta; ++it)
      {
         Parchis nuevo_hijo = *it;

         if (NodeCounter::isLimitReached()){
            cout << "Límite de nodos alcanzado. Evaluamos la heurística en el nodo actual." << endl;
            // Los valores de c_piece, id_piece y dice no son necesarios, solo se usan para el nodo MAX.
            // No se puede devolver el menor nodo parcial, puesto que no se ha recorrido el árbol completo. Podríamos estar ignorando una opción que nos haga perder.
            return heuristic->evaluate(actual, jugador);
         }

         // Búsqueda en profundidad (llamada recursiva)
         float new_val = Poda_Ordenacion_Dinamica(nuevo_hijo, jugador, profundidad + 1, profundidad_max,
                                 c_piece, id_piece, dice, heuristic,
                                 alpha, beta);
         // Me voy quedando con el mínimo
         if (new_val < beta)
            beta = new_val;
      }
      return beta;
   }
}


float AIPlayer::DescensoIterativo(const Parchis &actual, int jugador,
   color &c_piece, int &id_piece, int &dice, Heuristic *heuristic) const{

   int profundidad_max = 0;

   float mejor_valor = menosinf;
   color mejor_color = none;
   int mejor_pieza = 0;
   int mejor_dado = SKIP_TURN;

   
   vector<ParchisSis> hijos = actual.getChildrenList();
   // Ordeno los hijos de forma en función de la heurística. Mayor valor primero
   sort(hijos.begin(), hijos.end(), [heuristic, jugador](const ParchisSis& a, const ParchisSis& b) {
      return heuristic->evaluate(*a, jugador) > heuristic->evaluate(*b, jugador);
   });


   while (!NodeCounter::isLimitReached() && !actual.gameOver() && mejor_valor < gana)
   {
      ++profundidad_max;

      // Ordeno los hijos en función del mejor movimiento encontrado.
      auto it = find_if(hijos.begin(), hijos.end(),
         [mejor_color, mejor_pieza, mejor_dado](const ParchisSis& hijo) {
            return hijo.getMovedColor() == mejor_color &&
                   hijo.getMovedPieceId() == mejor_pieza &&
                   hijo.getMovedDiceValue() == mejor_dado;
         });
      if (it != hijos.end())
         rotate(hijos.begin(), it, ++it);

      // Mejores valores para esta profundidad
      float mejor_valor_profundidad = menosinf;
      color mejor_color_profundidad = none;
      int mejor_pieza_profundidad = 0;
      int mejor_dado_profundidad = SKIP_TURN;


      // En este punto, ya tenemos los hijos en función de lo calculado en la iteración anterior
      for (auto it = hijos.begin(); it != hijos.end() && !NodeCounter::isLimitReached(); ++it)
      {
         // Llamamos a la función de valoración para este hijo
         float new_val = Poda_AlfaBeta(*(*it), jugador, 1, profundidad_max,
            mejor_color_profundidad, mejor_pieza_profundidad, mejor_dado_profundidad, heuristic,
            menosinf, masinf);
         
         if (new_val > mejor_valor_profundidad)
         {
            // Me voy quedando con el máximo
            mejor_valor_profundidad = new_val;
            mejor_color_profundidad = it->getMovedColor();
            mejor_pieza_profundidad = it->getMovedPieceId();
            mejor_dado_profundidad = it->getMovedDiceValue();
         }
      }

      if (!NodeCounter::isLimitReached()){
         // En esta profundidad no se ha alcanzado, por lo que actualizamos y exploramos el siguiente nivel
         mejor_valor = mejor_valor_profundidad;
         mejor_color = mejor_color_profundidad;
         mejor_pieza = mejor_pieza_profundidad;
         mejor_dado = mejor_dado_profundidad;
      }
   }


   // Al final, devolvemos el mejor valor encontrado
   c_piece = mejor_color;
   dice = mejor_dado;
   id_piece = mejor_pieza;

   cout << "Profundidad máxima alcanzada: " << profundidad_max << endl;

   return mejor_valor;
}



float ValoracionTest::getHeuristic(const Parchis& estado, int jugador) const{
   // Heurística de prueba proporcionada para validar el funcionamiento del algoritmo de búsqueda.


   int ganador = estado.getWinner();
   int oponente = (jugador + 1) % 2;

   // Si hay un ganador, devuelvo más/menos infinito, según si he ganado yo o el oponente.
   if (ganador == jugador){
      return gana;
   }
   else if (ganador == oponente){
      return pierde;
   }
   else{
      // Colores que juega mi jugador y colores del oponente
      vector<color> my_colors = estado.getPlayerColors(jugador);
      vector<color> op_colors = estado.getPlayerColors(oponente);

      // Recorro todas las fichas de mi jugador
      int puntuacion_jugador = 0;
      // Recorro colores de mi jugador.
      for (int i = 0; i < my_colors.size(); i++){
         color c = my_colors[i];
         // Recorro las fichas de ese color.
         for (int j = 0; j < num_pieces; j++){
            // Valoro positivamente que la ficha esté en casilla segura o meta.
            if (estado.isSafePiece(c, j)){
               puntuacion_jugador++;
            }
            else if (estado.getBoard().getPiece(c, j).get_box().type == goal){
               puntuacion_jugador += 5;
            }
         }
      }

      // Recorro todas las fichas del oponente
      int puntuacion_oponente = 0;
      // Recorro colores del oponente.
      for (int i = 0; i < op_colors.size(); i++){
         color c = op_colors[i];
         // Recorro las fichas de ese color.
         for (int j = 0; j < num_pieces; j++){
            if (estado.isSafePiece(c, j)){
               // Valoro negativamente que la ficha esté en casilla segura o meta.
               puntuacion_oponente++;
            }
            else if (estado.getBoard().getPiece(c, j).get_box().type == goal){
               puntuacion_oponente += 5;
            }
         }
      }

      // Devuelvo la puntuación de mi jugador menos la puntuación del oponente.
      return puntuacion_jugador - puntuacion_oponente;
   }
}




float Heuristica1::getHeuristic(const Parchis& estado, int jugador) const{
   // Heurística de prueba proporcionada para validar el funcionamiento del algoritmo de búsqueda.


   const int MAX_DIST = estado.distanceToGoal(yellow, Box(0, home, yellow));

   int ganador = estado.getWinner();
   int oponente = (jugador + 1) % 2;

   // Si hay un ganador, devuelvo más/menos infinito, según si he ganado yo o el oponente.
   if (ganador == jugador) return gana;
   else if (ganador == oponente) return pierde;
   
   else{
      
      vector<float> puntuacion(num_jugadores, 0.0);
      for (int i = 0; i < num_jugadores; i++){
         vector<color> player_colors = estado.getPlayerColors(i);
         vector<int> player_dices = estado.getAvailableNormalDices(i);
         
         for (color c : player_colors){
            // Recorro las fichas de ese color.
            for (int j = 0; j < num_pieces; j++){
               const Piece& ficha = estado.getBoard().getPiece(c, j);
               Box pos = ficha.get_box();
               int dist = estado.distanceToGoal(c, j);

               // --- Seguridad y posición ---
               if (estado.isSafePiece(c, j) || (c == estado.isWall(pos)))
                  puntuacion[i] += 2;  // Ficha segura
               if (c == estado.isWall(pos))
                     puntuacion[i] += 2;  // Ficha en muro propio
               if (pos.type == final_queue)
                     puntuacion[i] += 2;  // Ya casi gana
               if (pos.type == goal)
                     puntuacion[i] += 5;  // Ya ganó esa ficha
               if (pos.type == home)
                     puntuacion[i] -= 4;  // Aún en casa
               
               // --- Avance relativo ---
               float avance_relativo = ((MAX_DIST - dist) / (float)MAX_DIST);
               puntuacion[i] += ((MAX_DIST - dist) / (float)MAX_DIST) * 15;

               // Penalización por rebote
               if (estado.goalBounce() && find(player_colors.begin(), player_colors.end(), get<0>(estado.getLastAction())) != player_colors.end())
                   puntuacion[i] -= 5;

               // Penalización por casilla de color incorrecto cerca de la meta
               if (dist < 14 && dist % 2 != 0)
                   puntuacion[i] -= 2;

               
               // Movimiento con 5 bloqueado
               Box destino = estado.computeMove(ficha, 5);
               if (!estado.anyWall(pos, destino).empty() && pos.type == normal)
                   puntuacion[i] -= 3;

               // --- Acciones posibles ---
               if (estado.isGoalMove() && estado.isLegalMove(ficha, 10))
                   puntuacion[i] += 2;
               if (estado.isEatingMove() && estado.isLegalMove(ficha, 20))
                   puntuacion[i] += 2;

               // Comer al rival
               if (estado.isEatingMove() &&
                   find(player_colors.begin(), player_colors.end(), estado.eatenPiece().first) == player_colors.end())
                   puntuacion[i] += 10;
      

            } // fin for casilla
         } // fin for color
      } // fin for jugador

      // Devuelvo la puntuación de mi jugador menos la puntuación del oponente.
      return puntuacion[jugador] - puntuacion[oponente];
   }
}




float Heuristica2::getHeuristic(const Parchis& estado, int jugador) const{


   const int MAX_DIST = estado.distanceToGoal(yellow, Box(0, home, yellow));

   int ganador = estado.getWinner();
   int oponente = (jugador + 1) % 2;

   // Si hay un ganador, devuelvo más/menos infinito, según si he ganado yo o el oponente.
   if (ganador == jugador) return gana;
   else if (ganador == oponente) return pierde;
   
   else{
      
      vector<float> puntuacion(num_jugadores, 0.0);
      for (int i = 0; i < num_jugadores; i++){
         vector<color> player_colors = estado.getPlayerColors(i);
         vector<int> player_dices = estado.getAvailableNormalDices(i);
         
         for (color c : player_colors){
            // Recorro las fichas de ese color.
            for (int j = 0; j < num_pieces; j++){
               const Piece& ficha = estado.getBoard().getPiece(c, j);
               Box pos = ficha.get_box();
               int dist = estado.distanceToGoal(c, j);

               // --- Seguridad y posición ---
               if (estado.isSafePiece(c, j))
                  puntuacion[i] += 3;  // Ficha segura
               if (c == estado.isWall(pos))
                     puntuacion[i] += 2;  // Ficha en muro propio
               if (pos.type == final_queue)
                     puntuacion[i] += 4;  // Ya casi gana
               if (pos.type == goal)
                     puntuacion[i] += 6;  // Ya ganó esa ficha
               if (pos.type == home)
                     puntuacion[i] -= 3;  // Aún en casa
               
               // --- Avance relativo ---
               puntuacion[i] += ((MAX_DIST - dist) / (float)MAX_DIST) * 12;

               // Penalización por rebote
               if (estado.goalBounce() && find(player_colors.begin(), player_colors.end(), get<0>(estado.getLastAction())) != player_colors.end())
                   puntuacion[i] -= 5;

               // Penalización por casilla de color incorrecto cerca de la meta
               if (dist < 14 && dist % 2 != 0)
                   puntuacion[i] -= 2;

               
               // Movimiento con 5 bloqueado
               Box destino = estado.computeMove(ficha, 5);
               if (!estado.anyWall(pos, destino).empty() && pos.type == normal)
                   puntuacion[i] -= 2;

               // --- Acciones posibles ---
               if (estado.isGoalMove() && estado.isLegalMove(ficha, 10))
                   puntuacion[i] += 3;
               if (estado.isEatingMove() && estado.isLegalMove(ficha, 20))
                   puntuacion[i] += 3;

               // Comer al rival
               if (estado.isEatingMove() &&
                   find(player_colors.begin(), player_colors.end(), estado.eatenPiece().first) == player_colors.end())
                   puntuacion[i] += 10;


               // --- Opcional: bonus si varias fichas propias están cerca (agrupamiento) ---
               for (color co : player_colors)
                  for (int k = 0; k < num_pieces; k++){
                     // Si es esta misma ficha, no la cuento
                     if (c == co && j == k) continue;

                     Box pos2 = estado.getBoard().getPiece(co, k).get_box();
                     int dist_casillas = estado.distanceBoxtoBox(co, pos, pos2);

                     // Si la distancia es pequeña, sumo un bonus
                     if (0<dist_casillas && dist_casillas <= 5)
                        puntuacion[i] += 0.3; // Bonus por agrupamiento
                  }
      

            } // fin for casilla
         } // fin for color
      } // fin for jugador

      // Devuelvo la puntuación de mi jugador menos la puntuación del oponente.
      return puntuacion[jugador] - puntuacion[oponente];
   }
}
