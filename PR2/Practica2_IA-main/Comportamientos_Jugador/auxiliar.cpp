/*
 * Inteligencia Artificial - Práctica 2: agentes con búsqueda
 * Autor: David Segura Sánchez
 * Doble Grado en Informática y Matemáticas - Universidad de Granada
 *
 * Solución sobre el simulador y el código base proporcionados por el profesorado.
 */

#include "../Comportamientos_Jugador/auxiliar.hpp"
#include <iostream>
#include "motorlib/util.h"

Action ComportamientoAuxiliar::think(Sensores sensores)
{
	Action accion = IDLE;

	switch (sensores.nivel)
	{
	case 0:
		accion = ComportamientoAuxiliarNivel_0(sensores);
		break;
	case 1:
		accion = ComportamientoAuxiliarNivel_1(sensores);
		break;
	case 2:
		// accion = ComportamientoAuxiliarNivel_2 (sensores);
		break;
	case 3:
		accion = ComportamientoAuxiliarNivel_3(sensores);
		break;
	case 4:
		// accion = ComportamientoAuxiliarNivel_4 (sensores);
		break;
	}

	return accion;
}

int ComportamientoAuxiliar::interact(Action accion, int valor)
{
	return 0;
}

// Heurística (maximo)
int ComportamientoAuxiliar::Heuristica(const EstadoA &origen, const EstadoA &destino)
{
	int df = abs(origen.f - destino.f);
	int dc = abs(origen.c - destino.c);
	return max(df, dc);
}

void AnularMatrizA(vector<vector<unsigned char>> &m)
{
	for (int i = 0; i < m[0].size(); i++)
	{
		for (int j = 0; j < m.size(); j++)
		{
			m[i][j] = 0;
		}
	}
}

void ComportamientoAuxiliar::VisualizaPlan(const EstadoA &st, const list<Action> &plan)
{
	AnularMatrizA(mapaConPlan);
	EstadoA cst = st;
	auto it = plan.begin();
	while (it != plan.end())
	{
		switch (*it)
		{
		case WALK:
			switch (cst.brujula)
			{
			case 0:
				cst.f--;
				break;
			case 1:
				cst.f--;
				cst.c++;
				break;
			case 2:
				cst.c++;
				break;
			case 3:
				cst.f++;
				cst.c++;
				break;
			case 4:
				cst.f++;
				break;
			case 5:
				cst.f++;
				cst.c--;
				break;
			case 6:
				cst.c--;
				break;
			case 7:
				cst.f--;
				cst.c--;
				break;
			}
			mapaConPlan[cst.f][cst.c] = 2;
			break;
		case TURN_SR:
			cst.brujula = (cst.brujula + 1) % 8;
			break;
		}
		it++;
	}
}

EstadoA NextCasillaAuxiliar(const EstadoA &st)
{
	EstadoA siguiente = st;
	switch (st.brujula)
	{
	case norte:
		siguiente.f = st.f - 1;
		break;
	case noreste:
		siguiente.f = st.f - 1;
		siguiente.c = st.c + 1;
		break;
	case este:
		siguiente.c = st.c + 1;
		break;
	case sureste:
		siguiente.f = st.f + 1;
		siguiente.c = st.c + 1;
		break;
	case sur:
		siguiente.f = st.f + 1;
		break;
	case suroeste:
		siguiente.f = st.f + 1;
		siguiente.c = st.c - 1;
		break;
	case oeste:
		siguiente.c = st.c - 1;
		break;
	case noroeste:
		siguiente.f = st.f - 1;
		siguiente.c = st.c - 1;
	}
	return siguiente;
}

bool CasillaAccesibleAuxiliar(const EstadoA &st, const vector<vector<unsigned char>> &terreno,
							  const vector<vector<unsigned char>> &altura)
{
	EstadoA next = NextCasillaAuxiliar(st);
	bool check1 = false, check2 = false, check3 = false;
	check1 = terreno[next.f][next.c] != 'P' && terreno[next.f][next.c] != 'M';
	check2 = terreno[next.f][next.c] != 'B' || (terreno[next.f][next.c] == 'B' &&
												st.zapatillas);
	check3 = abs(altura[next.f][next.c] - altura[st.f][st.c]) <= 1;
	return check1 && check2 && check3;
}

int CalcularCoste(EstadoA estado, Action accion,
				  const vector<vector<unsigned char>> &terreno,
				  const vector<vector<unsigned char>> &altura)
{
	int coste = 1;

	char terrenoOrig = terreno[estado.f][estado.c];
	int altOrig = altura[estado.f][estado.c];
	int altDest = altOrig;

	// Calcular altura destino si es WALK
	if (accion == WALK)
	{
		EstadoA dest = NextCasillaAuxiliar(estado);
		if (dest.f >= 0 && dest.f < terreno.size() && dest.c >= 0 && dest.c < terreno[0].size())
		{
			altDest = altura[dest.f][dest.c];
		}
	}

	int delta = altDest - altOrig;
	int signo = (delta > 0) ? 1 : (delta < 0) ? -1
											  : 0;

	switch (accion)
	{
	case WALK:
		if (terrenoOrig == 'A')
			coste = 100 + 10 * signo;
		else if (terrenoOrig == 'T')
			coste = 20 + 5 * signo;
		else if (terrenoOrig == 'S')
			coste = 2 + 1 * signo;
		else
			coste = 1;
		break;

	case TURN_SR:
		if (terrenoOrig == 'A')
			coste = 16;
		else if (terrenoOrig == 'T')
			coste = 3;
		else if (terrenoOrig == 'S')
			coste = 1;
		else
			coste = 1;
		break;

	default:
		coste = 1;
		break;
	}

	return coste;
}

EstadoA applyA(Action accion, const EstadoA &st, const vector<vector<unsigned char>> &terreno,
			   const vector<vector<unsigned char>> &altura)
{
	EstadoA next = st;
	switch (accion)
	{
	case WALK:
		if (CasillaAccesibleAuxiliar(st, terreno, altura))
		{
			next = NextCasillaAuxiliar(st);
		}
		break;
	case TURN_SR:
		next.brujula = (next.brujula + 1) % 8;
		break;
	}
	return next;
}

/**
 * @brief Algoritmo A* para el agente Auxiliar.
 *
 * Calcula la ruta óptima en consumo energético desde un estado inicial hasta un estado final,
 * usando el coste real + heurística (A*) para priorizar la búsqueda.
 *
 * @param inicio Estado inicial del agente (posición, orientación, zapatillas).
 * @param final Estado destino (solo se considera posición f y c).
 * @param terreno Mapa de tipos de casillas del entorno.
 * @param altura Mapa de alturas por casilla.
 * @return list<Action> Secuencia óptima de acciones para llegar al destino.
 */
list<Action> ComportamientoAuxiliar::AEstrellaAuxiliar(
	const EstadoA &inicio, const EstadoA &final,
	const vector<vector<unsigned char>> &terreno,
	const vector<vector<unsigned char>> &altura)
{
	// Cola de prioridad (frontera) ordenada por menor f(n) = g(n) + h(n)
	priority_queue<NodoA> frontier;

	// Conjunto de estados ya explorados
	set<EstadoA> explored;

	// Mapa para registrar el menor coste acumulado encontrado para cada estado
	map<EstadoA, int> costeMinimo;

	// Plan resultante (vacío por defecto)
	list<Action> path;

	// Nodo inicial
	NodoA current_node;
	current_node.estado = inicio;
	current_node.secuencia.clear();
	current_node.coste = 0;
	current_node.f = Heuristica(inicio, final);  // f = g + h

	// Inicializar la frontera
	frontier.push(current_node);
	costeMinimo[inicio] = 0;

	// Bucle principal de búsqueda
	while (!frontier.empty())
	{
		// Seleccionar el nodo con menor f(n)
		current_node = frontier.top();
		frontier.pop();

		// Si ya fue explorado, lo ignoramos
		if (explored.find(current_node.estado) != explored.end())
			continue;

		// Marcar como explorado
		explored.insert(current_node.estado);

		// Comprobar si hemos llegado al destino (posición f y c coinciden)
		if (current_node.estado.f == final.f && current_node.estado.c == final.c)
		{
			path = current_node.secuencia; // Se guarda el plan completo
			break;
		}

		EstadoA estado_actual = current_node.estado;

		// Si pisa una casilla de tipo 'D', adquiere zapatillas
		if (terreno[estado_actual.f][estado_actual.c] == 'D')
			estado_actual.zapatillas = true;

		// Evaluar acciones posibles desde este estado
		for (Action a : {WALK, TURN_SR})
		{
			// Generar nuevo estado aplicando la acción
			EstadoA sucesor_estado = applyA(a, estado_actual, terreno, altura);

			// Validar que se ha producido un cambio (estado válido)
			if (!(sucesor_estado == estado_actual))
			{
				// Calcular nuevo coste acumulado
				int nuevo_coste = current_node.coste + CalcularCoste(estado_actual, a, terreno, altura);

				// Solo continuar si este camino mejora el coste mínimo conocido
				if (costeMinimo.find(sucesor_estado) == costeMinimo.end() || nuevo_coste < costeMinimo[sucesor_estado])
				{
					// Crear el nuevo nodo sucesor
					NodoA sucesor;
					sucesor.estado = sucesor_estado;
					sucesor.secuencia = current_node.secuencia;
					sucesor.secuencia.push_back(a);  // Añadir la acción ejecutada
					sucesor.coste = nuevo_coste;

					// Calcular heurística y f(n)
					int heur = Heuristica(sucesor.estado, final);
					sucesor.f = sucesor.coste + heur;

					// Añadir a la frontera
					frontier.push(sucesor);
					costeMinimo[sucesor_estado] = nuevo_coste;
				}
			}
		}
	}
	return path;
}

Action ComportamientoAuxiliar::ComportamientoAuxiliarNivel_3(Sensores sensores)
{
	Action accion = IDLE;
	if (!hayPlan)
	{
		// Invocar al método de búsqueda
		EstadoA inicio, fin;
		inicio.f = sensores.posF;
		inicio.c = sensores.posC;
		inicio.brujula = sensores.rumbo;
		inicio.zapatillas = tiene_zapatillas;
		fin.f = sensores.destinoF;
		fin.c = sensores.destinoC;
		plan = AEstrellaAuxiliar(inicio, fin, mapaResultado, mapaCotas);
		VisualizaPlan(inicio, plan);
		hayPlan = plan.size() != 0;
	}
	if (hayPlan and plan.size() > 0)
	{
		accion = plan.front();
		plan.pop_front();
	}
	if (plan.size() == 0)
	{
		hayPlan = false;
	}
	return accion;
}

Action ComportamientoAuxiliar::ComportamientoAuxiliarNivel_0(Sensores sensores)
{
	Action accion;

	SituarSensorEnMapaA(mapaResultado, mapaCotas, sensores);
	marcarVisitado(sensores.posF, sensores.posC);

	if (sensores.superficie[0] == 'X') // Llegué al objetivo
	{
		return IDLE;
	}

	if (giro45Izq > 0) // Estoy ejecutando un giro a la izquierda (simulado con TURN_SR)
	{
		giro45Izq--;
		last_action = TURN_SR;
		return TURN_SR;
	}

	int direccion = ElegirDireccionMenosVisitada(sensores);

	switch (direccion)
	{
	case 2:
		return last_action = WALK;
	case 1:
		giro45Izq = 6; // Simula giro de 45º izquierda con 1 TURN_SR
		return last_action = TURN_SR;
	case 3:
		return last_action = TURN_SR;
	default:
		giro45Izq = 2; // Simula giro 90º izquierda con 2 TURN_SR
					   // return last_action = TURN_SR;
	}

	return IDLE;
}

int ComportamientoAuxiliar::ElegirDireccionMenosVisitadaNivel1(Sensores sensores)
{
	// Elegir la dirección menos visitada entre izquierda, centro y derecha
	struct Opcion
	{
		int visitas;
		int prioridadTerreno; // menor = mejor
		int pos;			  // 1 = izq, 2 = centro, 3 = der
	};

	vector<Opcion> opciones;

	int f = sensores.posF;
	int c = sensores.posC;

	// Diferencias de altura entre sensores
	int dif_i = sensores.cota[1] - sensores.cota[0];
	int dif_c = sensores.cota[2] - sensores.cota[0];
	int dif_d = sensores.cota[3] - sensores.cota[0];

	// Coordenadas reales según rumbo
	int fi, ci, fc, cc, fd, cd;

	// Según el rumbo, situamos los sensores en el mapa
	switch (sensores.rumbo)
	{
	case norte:
		fi = f - 1;
		ci = c - 1;
		fc = f - 1;
		cc = c;
		fd = f - 1;
		cd = c + 1;
		break;
	case sur:
		fi = f + 1;
		ci = c + 1;
		fc = f + 1;
		cc = c;
		fd = f + 1;
		cd = c - 1;
		break;
	case este:
		fi = f - 1;
		ci = c + 1;
		fc = f;
		cc = c + 1;
		fd = f + 1;
		cd = c + 1;
		break;
	case oeste:
		fi = f + 1;
		ci = c - 1;
		fc = f;
		cc = c - 1;
		fd = f - 1;
		cd = c - 1;
		break;
	case noreste:
		fi = f - 1;
		ci = c;
		fc = f - 1;
		cc = c + 1;
		fd = f;
		cd = c + 1;
		break;
	case sureste:
		fi = f;
		ci = c + 1;
		fc = f + 1;
		cc = c + 1;
		fd = f + 1;
		cd = c;
		break;
	case noroeste:
		fi = f;
		ci = c - 1;
		fc = f - 1;
		cc = c - 1;
		fd = f - 1;
		cd = c;
		break;
	case suroeste:
		fi = f + 1;
		ci = c;
		fc = f + 1;
		cc = c - 1;
		fd = f;
		cd = c - 1;
		break;
	}

	auto prioridadTerreno = [&](char casilla) -> int
	{
		if (casilla == 'C')
			return 0;
		if (casilla == 'S')
			return 1;
		if (casilla == 'X')
			return 2;
		if (casilla == 'D')
			return 3;
		if (tiene_zapatillas && casilla == 'B')
			return 4;
		return 100;
	};

	// Comprobamos si la casilla es transitable
	auto es_transitable = [&](char casilla, int dif)
	{
		return (
				   casilla == 'C' || casilla == 'S' || casilla == 'X' || casilla == 'D' ||
				   (tiene_zapatillas && casilla == 'B')) &&
			   abs(dif) <= 1;
	};

	// izquierda
	if (es_transitable(sensores.superficie[1], dif_i) && sensores.agentes[1] == '_')
		opciones.push_back({visitados[fi][ci], prioridadTerreno(sensores.superficie[1]), 1});

	// centro
	if (es_transitable(sensores.superficie[2], dif_c) && sensores.agentes[2] == '_')
		opciones.push_back({visitados[fc][cc], prioridadTerreno(sensores.superficie[2]), 2});

	// derecha
	if (es_transitable(sensores.superficie[3], dif_d) && sensores.agentes[3] == '_')
		opciones.push_back({visitados[fd][cd], prioridadTerreno(sensores.superficie[3]), 3});

	// Si hay opciones, las ordenamos por visitas y dirección
	if (!opciones.empty())
	{
		sort(opciones.begin(), opciones.end(), [](Opcion a, Opcion b)
			 {
			if (a.prioridadTerreno != b.prioridadTerreno)
				return a.prioridadTerreno < b.prioridadTerreno;
			if (a.visitas != b.visitas)
				return a.visitas < b.visitas;
			return a.pos == 2 || (a.pos == 3 && b.pos == 1); });
		return opciones[0].pos;
	}

	return 0; // Sin opciones
}

char ComportamientoAuxiliar::ViablePorAlturaNivel1(char casilla, int dif, bool zap)
{
	if ((casilla == 'C' || casilla == 'S' || casilla == 'X' || casilla == 'D' || (zap && casilla == 'B')) &&
		abs(dif) <= 1)
		return casilla;
	else
		return 'P'; // No transitable
}

Action ComportamientoAuxiliar::ComportamientoAuxiliarNivel_1(Sensores sensores)
{

	SituarSensorEnMapaA(mapaResultado, mapaCotas, sensores);
	marcarVisitado(sensores.posF, sensores.posC);

	if (sensores.superficie[0] == 'D')
	{
		tiene_zapatillas = true;
	}

	if (giro45Izq > 0)
	{
		giro45Izq--;
		return TURN_SR;
	}

	char i = ViablePorAlturaNivel1(sensores.superficie[1], sensores.cota[1] - sensores.cota[0], tiene_zapatillas);
	char c = ViablePorAlturaNivel1(sensores.superficie[2], sensores.cota[2] - sensores.cota[0], tiene_zapatillas);
	char d = ViablePorAlturaNivel1(sensores.superficie[3], sensores.cota[3] - sensores.cota[0], tiene_zapatillas);

	int direccion = ElegirDireccionMenosVisitadaNivel1(sensores);

	switch (direccion)
	{
	case 2:
		last_action = WALK;
		return WALK;

	case 1:
		giro45Izq = 6;
		return TURN_SR;

	case 3:
		return TURN_SR;

	default:
		giro45Izq = 1;
		return TURN_SR;
	}

	return IDLE;
}

Action ComportamientoAuxiliar::ComportamientoAuxiliarNivel_2(Sensores sensores)
{
}

Action ComportamientoAuxiliar::ComportamientoAuxiliarNivel_4(Sensores sensores)
{
}

int ComportamientoAuxiliar::ElegirDireccionMenosVisitada(Sensores sensores)
{
	struct Opcion
	{
		int visitas;
		int pos; // 1 = izquierda, 2 = centro, 3 = derecha
	};

	vector<Opcion> opciones;

	int f = sensores.posF;
	int c = sensores.posC;

	// Diferencias de altura entre sensores
	int dif_i = sensores.cota[1] - sensores.cota[0];
	int dif_c = sensores.cota[2] - sensores.cota[0];
	int dif_d = sensores.cota[3] - sensores.cota[0];

	// Coordenadas reales según rumbo
	int fi, ci, fc, cc, fd, cd;

	// Inicializamos las coordenadas según el rumbo
	switch (sensores.rumbo)
	{
	case norte:
		fi = f - 1;
		ci = c - 1;
		fc = f - 1;
		cc = c;
		fd = f - 1;
		cd = c + 1;
		break;
	case sur:
		fi = f + 1;
		ci = c + 1;
		fc = f + 1;
		cc = c;
		fd = f + 1;
		cd = c - 1;
		break;
	case este:
		fi = f - 1;
		ci = c + 1;
		fc = f;
		cc = c + 1;
		fd = f + 1;
		cd = c + 1;
		break;
	case oeste:
		fi = f + 1;
		ci = c - 1;
		fc = f;
		cc = c - 1;
		fd = f - 1;
		cd = c - 1;
		break;
	case noreste:
		fi = f - 1;
		ci = c;
		fc = f - 1;
		cc = c + 1;
		fd = f;
		cd = c + 1;
		break;
	case sureste:
		fi = f;
		ci = c + 1;
		fc = f + 1;
		cc = c + 1;
		fd = f + 1;
		cd = c;
		break;
	case noroeste:
		fi = f;
		ci = c - 1;
		fc = f - 1;
		cc = c - 1;
		fd = f - 1;
		cd = c;
		break;
	case suroeste:
		fi = f + 1;
		ci = c;
		fc = f + 1;
		cc = c - 1;
		fd = f;
		cd = c - 1;
		break;
	}

	// izquierda
	if ((sensores.superficie[1] == 'C' || sensores.superficie[1] == 'X') &&
		abs(dif_i) <= 1 && sensores.agentes[1] == '_')
	{
		opciones.push_back({visitados[fi][ci], 1});
	}
	// centro
	if ((sensores.superficie[2] == 'C' || sensores.superficie[2] == 'X') &&
		abs(dif_c) <= 1 && sensores.agentes[2] == '_')
	{
		opciones.push_back({visitados[fc][cc], 2});
	}
	// derecha
	if ((sensores.superficie[3] == 'C' || sensores.superficie[3] == 'X') &&
		abs(dif_d) <= 1 && sensores.agentes[3] == '_')
	{
		opciones.push_back({visitados[fd][cd], 3});
	}

	// Si hay opciones, las ordenamos por visitas y dirección
	if (!opciones.empty())
	{
		sort(opciones.begin(), opciones.end(), [](Opcion a, Opcion b)
			 {
			if (a.visitas != b.visitas)
				return a.visitas < b.visitas;
		
			// Si tienen las mismas visitas, priorizamos por dirección:
			// Centro (2) > Derecha (3) > Izquierda (1)
			// Es decir, menor valor = menor prioridad
			auto prioridad = [](int pos) {
				switch (pos) {
					case 2: return 0; // centro, más prioritario
					case 3: return 1; // derecha
					case 1: return 2; // izquierda
					default: return 3; // no debería pasar
				}
			};
		
			// Ordenar por prioridad
			return prioridad(a.pos) < prioridad(b.pos); });

		return opciones[0].pos; // 1 = izq, 2 = centro, 3 = der
	}

	return 0;
}

char ComportamientoAuxiliar::ViablePorAlturaA(char casilla, int dif)
{
	if (abs(dif) <= 1)
		return casilla;
	else
		return 'P'; // No es viable
}

void ComportamientoAuxiliar::SituarSensorEnMapaA(vector<vector<unsigned char>> &m, vector<vector<unsigned char>> &a, Sensores sensores)
{
	// Posición actual del agente
	m[sensores.posF][sensores.posC] = sensores.superficie[0];
	a[sensores.posF][sensores.posC] = sensores.cota[0];

	// Según el rumbo, situamos los sensores en el mapa
	switch (sensores.rumbo)
	{
	case norte:

		// Superficie
		m[sensores.posF - 1][sensores.posC - 1] = sensores.superficie[1];
		m[sensores.posF - 1][sensores.posC] = sensores.superficie[2];
		m[sensores.posF - 1][sensores.posC + 1] = sensores.superficie[3];
		m[sensores.posF - 2][sensores.posC - 2] = sensores.superficie[4];
		m[sensores.posF - 2][sensores.posC - 1] = sensores.superficie[5];
		m[sensores.posF - 2][sensores.posC] = sensores.superficie[6];
		m[sensores.posF - 2][sensores.posC + 1] = sensores.superficie[7];
		m[sensores.posF - 2][sensores.posC + 2] = sensores.superficie[8];
		m[sensores.posF - 3][sensores.posC - 3] = sensores.superficie[9];
		m[sensores.posF - 3][sensores.posC - 2] = sensores.superficie[10];
		m[sensores.posF - 3][sensores.posC - 1] = sensores.superficie[11];
		m[sensores.posF - 3][sensores.posC] = sensores.superficie[12];
		m[sensores.posF - 3][sensores.posC + 1] = sensores.superficie[13];
		m[sensores.posF - 3][sensores.posC + 2] = sensores.superficie[14];
		m[sensores.posF - 3][sensores.posC + 3] = sensores.superficie[15];

		// Cotas
		a[sensores.posF - 1][sensores.posC - 1] = sensores.superficie[1];
		a[sensores.posF - 1][sensores.posC] = sensores.superficie[2];
		a[sensores.posF - 1][sensores.posC + 1] = sensores.superficie[3];
		a[sensores.posF - 2][sensores.posC - 2] = sensores.superficie[4];
		a[sensores.posF - 2][sensores.posC - 1] = sensores.superficie[5];
		a[sensores.posF - 2][sensores.posC] = sensores.superficie[6];
		a[sensores.posF - 2][sensores.posC + 1] = sensores.superficie[7];
		a[sensores.posF - 2][sensores.posC + 2] = sensores.superficie[8];
		a[sensores.posF - 3][sensores.posC - 3] = sensores.superficie[9];
		a[sensores.posF - 3][sensores.posC - 2] = sensores.superficie[10];
		a[sensores.posF - 3][sensores.posC - 1] = sensores.superficie[11];
		a[sensores.posF - 3][sensores.posC] = sensores.superficie[12];
		a[sensores.posF - 3][sensores.posC + 1] = sensores.superficie[13];
		a[sensores.posF - 3][sensores.posC + 2] = sensores.superficie[14];
		a[sensores.posF - 3][sensores.posC + 3] = sensores.superficie[15];
		break;

	case sur:

		// Superficie
		m[sensores.posF + 1][sensores.posC + 1] = sensores.superficie[1];
		m[sensores.posF + 1][sensores.posC] = sensores.superficie[2];
		m[sensores.posF + 1][sensores.posC - 1] = sensores.superficie[3];
		m[sensores.posF + 2][sensores.posC + 2] = sensores.superficie[4];
		m[sensores.posF + 2][sensores.posC + 1] = sensores.superficie[5];
		m[sensores.posF + 2][sensores.posC] = sensores.superficie[6];
		m[sensores.posF + 2][sensores.posC - 1] = sensores.superficie[7];
		m[sensores.posF + 2][sensores.posC - 2] = sensores.superficie[8];
		m[sensores.posF + 3][sensores.posC + 3] = sensores.superficie[9];
		m[sensores.posF + 3][sensores.posC + 2] = sensores.superficie[10];
		m[sensores.posF + 3][sensores.posC + 1] = sensores.superficie[11];
		m[sensores.posF + 3][sensores.posC] = sensores.superficie[12];
		m[sensores.posF + 3][sensores.posC - 1] = sensores.superficie[13];
		m[sensores.posF + 3][sensores.posC - 2] = sensores.superficie[14];
		m[sensores.posF + 3][sensores.posC - 3] = sensores.superficie[15];

		// Cotas
		a[sensores.posF + 1][sensores.posC + 1] = sensores.cota[1];
		a[sensores.posF + 1][sensores.posC] = sensores.cota[2];
		a[sensores.posF + 1][sensores.posC - 1] = sensores.cota[3];
		a[sensores.posF + 2][sensores.posC + 2] = sensores.cota[4];
		a[sensores.posF + 2][sensores.posC + 1] = sensores.cota[5];
		a[sensores.posF + 2][sensores.posC] = sensores.cota[6];
		a[sensores.posF + 2][sensores.posC - 1] = sensores.cota[7];
		a[sensores.posF + 2][sensores.posC - 2] = sensores.cota[8];
		a[sensores.posF + 3][sensores.posC + 3] = sensores.cota[9];
		a[sensores.posF + 3][sensores.posC + 2] = sensores.cota[10];
		a[sensores.posF + 3][sensores.posC + 1] = sensores.cota[11];
		a[sensores.posF + 3][sensores.posC] = sensores.cota[12];
		a[sensores.posF + 3][sensores.posC - 1] = sensores.cota[13];
		a[sensores.posF + 3][sensores.posC - 2] = sensores.cota[14];
		a[sensores.posF + 3][sensores.posC - 3] = sensores.cota[15];
		break;

	case este:

		// Superficie
		m[sensores.posF - 1][sensores.posC + 1] = sensores.superficie[1];
		m[sensores.posF][sensores.posC + 1] = sensores.superficie[2];
		m[sensores.posF + 1][sensores.posC + 1] = sensores.superficie[3];
		m[sensores.posF - 2][sensores.posC + 2] = sensores.superficie[4];
		m[sensores.posF - 1][sensores.posC + 2] = sensores.superficie[5];
		m[sensores.posF][sensores.posC + 2] = sensores.superficie[6];
		m[sensores.posF + 1][sensores.posC + 2] = sensores.superficie[7];
		m[sensores.posF + 2][sensores.posC + 2] = sensores.superficie[8];
		m[sensores.posF - 3][sensores.posC + 3] = sensores.superficie[9];
		m[sensores.posF - 2][sensores.posC + 3] = sensores.superficie[10];
		m[sensores.posF - 1][sensores.posC + 3] = sensores.superficie[11];
		m[sensores.posF][sensores.posC + 3] = sensores.superficie[12];
		m[sensores.posF + 1][sensores.posC + 3] = sensores.superficie[13];
		m[sensores.posF + 2][sensores.posC + 3] = sensores.superficie[14];
		m[sensores.posF + 3][sensores.posC + 3] = sensores.superficie[15];

		// Cotas
		a[sensores.posF - 1][sensores.posC + 1] = sensores.cota[1];
		a[sensores.posF][sensores.posC + 1] = sensores.cota[2];
		a[sensores.posF + 1][sensores.posC + 1] = sensores.cota[3];
		a[sensores.posF - 2][sensores.posC + 2] = sensores.cota[4];
		a[sensores.posF - 1][sensores.posC + 2] = sensores.cota[5];
		a[sensores.posF][sensores.posC + 2] = sensores.cota[6];
		a[sensores.posF + 1][sensores.posC + 2] = sensores.cota[7];
		a[sensores.posF + 2][sensores.posC + 2] = sensores.cota[8];
		a[sensores.posF - 3][sensores.posC + 3] = sensores.cota[9];
		a[sensores.posF - 2][sensores.posC + 3] = sensores.cota[10];
		a[sensores.posF - 1][sensores.posC + 3] = sensores.cota[11];
		a[sensores.posF][sensores.posC + 3] = sensores.cota[12];
		a[sensores.posF + 1][sensores.posC + 3] = sensores.cota[13];
		a[sensores.posF + 2][sensores.posC + 3] = sensores.cota[14];
		a[sensores.posF + 3][sensores.posC + 3] = sensores.cota[15];
		break;

	case oeste:

		// Superficie
		m[sensores.posF + 1][sensores.posC - 1] = sensores.superficie[1];
		m[sensores.posF][sensores.posC - 1] = sensores.superficie[2];
		m[sensores.posF - 1][sensores.posC - 1] = sensores.superficie[3];
		m[sensores.posF + 2][sensores.posC - 2] = sensores.superficie[4];
		m[sensores.posF + 1][sensores.posC - 2] = sensores.superficie[5];
		m[sensores.posF][sensores.posC - 2] = sensores.superficie[6];
		m[sensores.posF - 1][sensores.posC - 2] = sensores.superficie[7];
		m[sensores.posF - 2][sensores.posC - 2] = sensores.superficie[8];
		m[sensores.posF + 3][sensores.posC - 3] = sensores.superficie[9];
		m[sensores.posF + 2][sensores.posC - 3] = sensores.superficie[10];
		m[sensores.posF + 1][sensores.posC - 3] = sensores.superficie[11];
		m[sensores.posF][sensores.posC - 3] = sensores.superficie[12];
		m[sensores.posF - 1][sensores.posC - 3] = sensores.superficie[13];
		m[sensores.posF - 2][sensores.posC - 3] = sensores.superficie[14];
		m[sensores.posF - 3][sensores.posC - 3] = sensores.superficie[15];

		// Cotas
		a[sensores.posF + 1][sensores.posC - 1] = sensores.cota[1];
		a[sensores.posF][sensores.posC - 1] = sensores.cota[2];
		a[sensores.posF - 1][sensores.posC - 1] = sensores.cota[3];
		a[sensores.posF + 2][sensores.posC - 2] = sensores.cota[4];
		a[sensores.posF + 1][sensores.posC - 2] = sensores.cota[5];
		a[sensores.posF][sensores.posC - 2] = sensores.cota[6];
		a[sensores.posF - 1][sensores.posC - 2] = sensores.cota[7];
		a[sensores.posF - 2][sensores.posC - 2] = sensores.cota[8];
		a[sensores.posF + 3][sensores.posC - 3] = sensores.cota[9];
		a[sensores.posF + 2][sensores.posC - 3] = sensores.cota[10];
		a[sensores.posF + 1][sensores.posC - 3] = sensores.cota[11];
		a[sensores.posF][sensores.posC - 3] = sensores.cota[12];
		a[sensores.posF - 1][sensores.posC - 3] = sensores.cota[13];
		a[sensores.posF - 2][sensores.posC - 3] = sensores.cota[14];
		a[sensores.posF - 3][sensores.posC - 3] = sensores.cota[15];
		break;

	case noreste:

		// Superficie
		m[sensores.posF - 1][sensores.posC] = sensores.superficie[1];
		m[sensores.posF - 1][sensores.posC + 1] = sensores.superficie[2];
		m[sensores.posF][sensores.posC + 1] = sensores.superficie[3];
		m[sensores.posF - 2][sensores.posC] = sensores.superficie[4];
		m[sensores.posF - 2][sensores.posC + 1] = sensores.superficie[5];
		m[sensores.posF - 2][sensores.posC + 2] = sensores.superficie[6];
		m[sensores.posF - 1][sensores.posC + 2] = sensores.superficie[7];
		m[sensores.posF][sensores.posC + 2] = sensores.superficie[8];
		m[sensores.posF - 3][sensores.posC] = sensores.superficie[9];
		m[sensores.posF - 3][sensores.posC + 1] = sensores.superficie[10];
		m[sensores.posF - 3][sensores.posC + 2] = sensores.superficie[11];
		m[sensores.posF - 3][sensores.posC + 3] = sensores.superficie[12];
		m[sensores.posF - 2][sensores.posC + 3] = sensores.superficie[13];
		m[sensores.posF - 1][sensores.posC + 3] = sensores.superficie[14];
		m[sensores.posF][sensores.posC + 3] = sensores.superficie[15];

		// Cotas
		a[sensores.posF - 1][sensores.posC] = sensores.cota[1];
		a[sensores.posF - 1][sensores.posC + 1] = sensores.cota[2];
		a[sensores.posF][sensores.posC + 1] = sensores.cota[3];
		a[sensores.posF - 2][sensores.posC] = sensores.cota[4];
		a[sensores.posF - 2][sensores.posC + 1] = sensores.cota[5];
		a[sensores.posF - 2][sensores.posC + 2] = sensores.cota[6];
		a[sensores.posF - 1][sensores.posC + 2] = sensores.cota[7];
		a[sensores.posF][sensores.posC + 2] = sensores.cota[8];
		a[sensores.posF - 3][sensores.posC] = sensores.cota[9];
		a[sensores.posF - 3][sensores.posC + 1] = sensores.cota[10];
		a[sensores.posF - 3][sensores.posC + 2] = sensores.cota[11];
		a[sensores.posF - 3][sensores.posC + 3] = sensores.cota[12];
		a[sensores.posF - 2][sensores.posC + 3] = sensores.cota[13];
		a[sensores.posF - 1][sensores.posC + 3] = sensores.cota[14];
		a[sensores.posF][sensores.posC + 3] = sensores.cota[15];
		break;

	case sureste:

		// Superficie
		m[sensores.posF][sensores.posC + 1] = sensores.superficie[1];
		m[sensores.posF + 1][sensores.posC + 1] = sensores.superficie[2];
		m[sensores.posF + 1][sensores.posC] = sensores.superficie[3];
		m[sensores.posF][sensores.posC + 2] = sensores.superficie[4];
		m[sensores.posF + 1][sensores.posC + 2] = sensores.superficie[5];
		m[sensores.posF + 2][sensores.posC + 2] = sensores.superficie[6];
		m[sensores.posF + 2][sensores.posC + 1] = sensores.superficie[7];
		m[sensores.posF + 2][sensores.posC] = sensores.superficie[8];
		m[sensores.posF][sensores.posC + 3] = sensores.superficie[9];
		m[sensores.posF + 1][sensores.posC + 3] = sensores.superficie[10];
		m[sensores.posF + 2][sensores.posC + 3] = sensores.superficie[11];
		m[sensores.posF + 3][sensores.posC + 3] = sensores.superficie[12];
		m[sensores.posF + 3][sensores.posC + 2] = sensores.superficie[13];
		m[sensores.posF + 3][sensores.posC + 1] = sensores.superficie[14];
		m[sensores.posF + 3][sensores.posC] = sensores.superficie[15];

		// Cotas
		a[sensores.posF][sensores.posC + 1] = sensores.superficie[1];
		a[sensores.posF + 1][sensores.posC + 1] = sensores.superficie[2];
		a[sensores.posF + 1][sensores.posC] = sensores.superficie[3];
		a[sensores.posF][sensores.posC + 2] = sensores.superficie[4];
		a[sensores.posF + 1][sensores.posC + 2] = sensores.superficie[5];
		a[sensores.posF + 2][sensores.posC + 2] = sensores.superficie[6];
		a[sensores.posF + 2][sensores.posC + 1] = sensores.superficie[7];
		a[sensores.posF + 2][sensores.posC] = sensores.superficie[8];
		a[sensores.posF][sensores.posC + 3] = sensores.superficie[9];
		a[sensores.posF + 1][sensores.posC + 3] = sensores.superficie[10];
		a[sensores.posF + 2][sensores.posC + 3] = sensores.superficie[11];
		a[sensores.posF + 3][sensores.posC + 3] = sensores.superficie[12];
		a[sensores.posF + 3][sensores.posC + 2] = sensores.superficie[13];
		a[sensores.posF + 3][sensores.posC + 1] = sensores.superficie[14];
		a[sensores.posF + 3][sensores.posC] = sensores.superficie[15];
		break;

	case noroeste:

		// Superficie
		m[sensores.posF][sensores.posC - 1] = sensores.superficie[1];
		m[sensores.posF - 1][sensores.posC - 1] = sensores.superficie[2];
		m[sensores.posF - 1][sensores.posC] = sensores.superficie[3];
		m[sensores.posF][sensores.posC - 2] = sensores.superficie[4];
		m[sensores.posF - 1][sensores.posC - 2] = sensores.superficie[5];
		m[sensores.posF - 2][sensores.posC - 2] = sensores.superficie[6];
		m[sensores.posF - 2][sensores.posC - 1] = sensores.superficie[7];
		m[sensores.posF - 2][sensores.posC] = sensores.superficie[8];
		m[sensores.posF][sensores.posC - 3] = sensores.superficie[9];
		m[sensores.posF - 1][sensores.posC - 3] = sensores.superficie[10];
		m[sensores.posF - 2][sensores.posC - 3] = sensores.superficie[11];
		m[sensores.posF - 3][sensores.posC - 3] = sensores.superficie[12];
		m[sensores.posF - 3][sensores.posC - 2] = sensores.superficie[13];
		m[sensores.posF - 3][sensores.posC - 1] = sensores.superficie[14];
		m[sensores.posF - 3][sensores.posC] = sensores.superficie[15];

		// Cotas
		a[sensores.posF][sensores.posC - 1] = sensores.superficie[1];
		a[sensores.posF - 1][sensores.posC - 1] = sensores.superficie[2];
		a[sensores.posF - 1][sensores.posC] = sensores.superficie[3];
		a[sensores.posF][sensores.posC - 2] = sensores.superficie[4];
		a[sensores.posF - 1][sensores.posC - 2] = sensores.superficie[5];
		a[sensores.posF - 2][sensores.posC - 2] = sensores.superficie[6];
		a[sensores.posF - 2][sensores.posC - 1] = sensores.superficie[7];
		a[sensores.posF - 2][sensores.posC] = sensores.superficie[8];
		a[sensores.posF][sensores.posC - 3] = sensores.superficie[9];
		a[sensores.posF - 1][sensores.posC - 3] = sensores.superficie[10];
		a[sensores.posF - 2][sensores.posC - 3] = sensores.superficie[11];
		a[sensores.posF - 3][sensores.posC - 3] = sensores.superficie[12];
		a[sensores.posF - 3][sensores.posC - 2] = sensores.superficie[13];
		a[sensores.posF - 3][sensores.posC - 1] = sensores.superficie[14];
		a[sensores.posF - 3][sensores.posC] = sensores.superficie[15];
		break;

	case suroeste:

		// Superficie
		m[sensores.posF + 1][sensores.posC] = sensores.superficie[1];
		m[sensores.posF + 1][sensores.posC - 1] = sensores.superficie[2];
		m[sensores.posF][sensores.posC - 1] = sensores.superficie[3];
		m[sensores.posF + 2][sensores.posC] = sensores.superficie[4];
		m[sensores.posF + 2][sensores.posC - 1] = sensores.superficie[5];
		m[sensores.posF + 2][sensores.posC - 2] = sensores.superficie[6];
		m[sensores.posF + 1][sensores.posC - 2] = sensores.superficie[7];
		m[sensores.posF][sensores.posC - 2] = sensores.superficie[8];
		m[sensores.posF + 3][sensores.posC] = sensores.superficie[9];
		m[sensores.posF + 3][sensores.posC - 1] = sensores.superficie[10];
		m[sensores.posF + 3][sensores.posC - 2] = sensores.superficie[11];
		m[sensores.posF + 3][sensores.posC - 3] = sensores.superficie[12];
		m[sensores.posF + 2][sensores.posC - 3] = sensores.superficie[13];
		m[sensores.posF + 1][sensores.posC - 3] = sensores.superficie[14];
		m[sensores.posF][sensores.posC - 3] = sensores.superficie[15];

		// Cotas
		a[sensores.posF + 1][sensores.posC] = sensores.cota[1];
		a[sensores.posF + 1][sensores.posC - 1] = sensores.cota[2];
		a[sensores.posF][sensores.posC - 1] = sensores.cota[3];
		a[sensores.posF + 2][sensores.posC] = sensores.cota[4];
		a[sensores.posF + 2][sensores.posC - 1] = sensores.cota[5];
		a[sensores.posF + 2][sensores.posC - 2] = sensores.cota[6];
		a[sensores.posF + 1][sensores.posC - 2] = sensores.cota[7];
		a[sensores.posF][sensores.posC - 2] = sensores.cota[8];
		a[sensores.posF + 3][sensores.posC] = sensores.cota[9];
		a[sensores.posF + 3][sensores.posC - 1] = sensores.cota[10];
		a[sensores.posF + 3][sensores.posC - 2] = sensores.cota[11];
		a[sensores.posF + 3][sensores.posC - 3] = sensores.cota[12];
		a[sensores.posF + 2][sensores.posC - 3] = sensores.cota[13];
		a[sensores.posF + 1][sensores.posC - 3] = sensores.cota[14];
		a[sensores.posF][sensores.posC - 3] = sensores.cota[15];
		break;
	}
} 