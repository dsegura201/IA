/*
 * Inteligencia Artificial - Práctica 2: agentes con búsqueda
 * Autor: David Segura Sánchez
 * Doble Grado en Informática y Matemáticas - Universidad de Granada
 *
 * Solución sobre el simulador y el código base proporcionados por el profesorado.
 */

#include "../Comportamientos_Jugador/rescatador.hpp"
#include "motorlib/util.h"
#include <iostream>

using namespace std;

Action ComportamientoRescatador::think(Sensores sensores)
{
	Action accion = IDLE;

	switch (sensores.nivel)
	{
	case 0:
		accion = ComportamientoRescatadorNivel_0(sensores);
		break;
	case 1:
		accion = ComportamientoRescatadorNivel_1(sensores);
		break;
	case 2:
		accion = ComportamientoRescatadorNivel_2(sensores);
		break;
	case 3:
		// accion = ComportamientoRescatadorNivel_3 (sensores);
		break;
	case 4:
		accion = ComportamientoRescatadorNivel_4(sensores);
		break;
	}

	return accion;
}

bool ComportamientoRescatador::PuedoCorrerRN1(int difAlturaFinal, bool tiene_zapatillas,
											  char terrenoIntermedio, char terrenoFinal,
											  char ocupIntermedio, char ocupFinal)
{
	// Altura aceptable: ±1 sin zapatillas, ±2 con zapatillas
	bool alturaOk = abs(difAlturaFinal) < 2 || (tiene_zapatillas && abs(difAlturaFinal) < 3);

	// La casilla intermedia y la de destino deben ser transitables
	bool casillasTransitables =
		(terrenoIntermedio == 'C' || terrenoIntermedio == 'S' || terrenoIntermedio == 'D' ||
		 terrenoIntermedio == 'X' || terrenoIntermedio == 'T' || terrenoIntermedio == 'A') &&
		(terrenoFinal == 'C' || terrenoFinal == 'S' || terrenoFinal == 'D' ||
		 terrenoFinal == 'X' || terrenoFinal == 'T' || terrenoFinal == 'A');

	// Las casillas deben estar libres de agentes
	bool casillasLibres = ocupIntermedio == '_' && ocupFinal == '_';

	return alturaOk && casillasTransitables && casillasLibres;
}

int ComportamientoRescatador::ElegirDireccionMenosVisitadaRN1(Sensores sensores)
{
	struct Opcion
	{
		int visitas;
		int pos;
		int prioridad;
	};

	vector<Opcion> opciones;

	auto esTransitable = [](char tipo)
	{
		return tipo == 'C' || tipo == 'S' || tipo == 'D' || tipo == 'X' || tipo == 'T' || tipo == 'A';
	};
	auto prioridadTipo = [](char tipo)
	{
		if (tipo == 'X')
			return 0;
		if (tipo == 'D')
			return 1;
		if (tipo == 'C')
			return 2;
		if (tipo == 'S')
			return 3;
		if (tipo == 'T')
			return 4;
		if (tipo == 'A')
			return 5;
		return 6;
	};

	int f = sensores.posF;
	int c_pos = sensores.posC;
	int fi, ci, fc, cc, fd, cd, fcc, ccc;
	switch (sensores.rumbo)
	{
	case norte:
		fi = f - 1;
		ci = c_pos - 1;
		fc = f - 1;
		cc = c_pos;
		fd = f - 1;
		cd = c_pos + 1;
		fcc = f - 2;
		ccc = c_pos;
		break;
	case sur:
		fi = f + 1;
		ci = c_pos + 1;
		fc = f + 1;
		cc = c_pos;
		fd = f + 1;
		cd = c_pos - 1;
		fcc = f + 2;
		ccc = c_pos;
		break;
	case este:
		fi = f - 1;
		ci = c_pos + 1;
		fc = f;
		cc = c_pos + 1;
		fd = f + 1;
		cd = c_pos + 1;
		fcc = f;
		ccc = c_pos + 2;
		break;
	case oeste:
		fi = f + 1;
		ci = c_pos - 1;
		fc = f;
		cc = c_pos - 1;
		fd = f - 1;
		cd = c_pos - 1;
		fcc = f;
		ccc = c_pos - 2;
		break;
	case noreste:
		fi = f - 1;
		ci = c_pos;
		fc = f - 1;
		cc = c_pos + 1;
		fd = f;
		cd = c_pos + 1;
		fcc = f - 2;
		ccc = c_pos + 2;
		break;
	case sureste:
		fi = f;
		ci = c_pos + 1;
		fc = f + 1;
		cc = c_pos + 1;
		fd = f + 1;
		cd = c_pos;
		fcc = f + 2;
		ccc = c_pos + 2;
		break;
	case noroeste:
		fi = f;
		ci = c_pos - 1;
		fc = f - 1;
		cc = c_pos - 1;
		fd = f - 1;
		cd = c_pos;
		fcc = f - 2;
		ccc = c_pos - 2;
		break;
	case suroeste:
		fi = f + 1;
		ci = c_pos;
		fc = f + 1;
		cc = c_pos - 1;
		fd = f;
		cd = c_pos - 1;
		fcc = f + 2;
		ccc = c_pos - 2;
		break;
	}

	char i = sensores.superficie[1];
	char c = sensores.superficie[2];
	char d = sensores.superficie[3];
	char cc_ = sensores.superficie[6];

	if (esTransitable(i) && sensores.agentes[1] == '_')
		opciones.push_back({visitados[fi][ci], 1, prioridadTipo(i)});
	if (esTransitable(c) && sensores.agentes[2] == '_')
		opciones.push_back({visitados[fc][cc], 2, prioridadTipo(c)});
	if (esTransitable(d) && sensores.agentes[3] == '_')
		opciones.push_back({visitados[fd][cd], 3, prioridadTipo(d)});
	if (esTransitable(cc_) && sensores.agentes[6] == '_' && esTransitable(c) && sensores.agentes[2] == '_')
		opciones.push_back({visitados[fcc][ccc], 6, prioridadTipo(cc_)});

	if (!opciones.empty())
	{
		sort(opciones.begin(), opciones.end(), [](Opcion a, Opcion b)
			 {
			if (a.prioridad != b.prioridad) return a.prioridad < b.prioridad;
			if (a.visitas != b.visitas) return a.visitas < b.visitas;
			return a.pos < b.pos; });
		return opciones[0].pos;
	}

	return 0;
}

int ComportamientoRescatador::VeoCasillaInteresanteRN1(
	char i, char c, char d, char CC,
	bool zap, Sensores sensores,
	bool puedo_correr)
{
	struct Opcion
	{
		int fila, col;
		int visitas;
		int posVision; // 1 izquierda, 2 centro, 3 derecha, 6 correr
		char tipo;
		int prioridad;
	};

	vector<Opcion> opciones;

	// Funciones internas
	auto esTransitable = [](char tipo)
	{
		return tipo == 'C' || tipo == 'S' || tipo == 'D' || tipo == 'X' || tipo == 'T' || tipo == 'A';
	};

	auto prioridadTipo = [](char tipo)
	{
		switch (tipo)
		{
		case 'C':
			return 0;
		case 'S':
			return 1;
		case 'D':
			return 2;
		case 'X':
			return 3;
		case 'T':
			return 4;
		case 'A':
			return 5;
		default:
			return 6;
		}
	};

	// Obtener coordenadas absolutas según rumbo
	int f = sensores.posF;
	int c_pos = sensores.posC;

	int fi, ci, fc, cc, fd, cd, fcc, ccc;

	switch (sensores.rumbo)
	{
	case norte:
		fi = f - 1;
		ci = c_pos - 1;
		fc = f - 1;
		cc = c_pos;
		fd = f - 1;
		cd = c_pos + 1;
		fcc = f - 2;
		ccc = c_pos;
		break;
	case sur:
		fi = f + 1;
		ci = c_pos + 1;
		fc = f + 1;
		cc = c_pos;
		fd = f + 1;
		cd = c_pos - 1;
		fcc = f + 2;
		ccc = c_pos;
		break;
	case este:
		fi = f - 1;
		ci = c_pos + 1;
		fc = f;
		cc = c_pos + 1;
		fd = f + 1;
		cd = c_pos + 1;
		fcc = f;
		ccc = c_pos + 2;
		break;
	case oeste:
		fi = f + 1;
		ci = c_pos - 1;
		fc = f;
		cc = c_pos - 1;
		fd = f - 1;
		cd = c_pos - 1;
		fcc = f;
		ccc = c_pos - 2;
		break;
	case noreste:
		fi = f - 1;
		ci = c_pos;
		fc = f - 1;
		cc = c_pos + 1;
		fd = f;
		cd = c_pos + 1;
		fcc = f - 2;
		ccc = c_pos + 2;
		break;
	case sureste:
		fi = f;
		ci = c_pos + 1;
		fc = f + 1;
		cc = c_pos + 1;
		fd = f + 1;
		cd = c_pos;
		fcc = f + 2;
		ccc = c_pos + 2;
		break;
	case noroeste:
		fi = f;
		ci = c_pos - 1;
		fc = f - 1;
		cc = c_pos - 1;
		fd = f - 1;
		cd = c_pos;
		fcc = f - 2;
		ccc = c_pos - 2;
		break;
	case suroeste:
		fi = f + 1;
		ci = c_pos;
		fc = f + 1;
		cc = c_pos - 1;
		fd = f;
		cd = c_pos - 1;
		fcc = f + 2;
		ccc = c_pos - 2;
		break;
	}

	// Evaluar cada casilla
	if (esTransitable(i) && sensores.agentes[1] == '_')
		opciones.push_back({fi, ci, visitados[fi][ci], 1, i, prioridadTipo(i)});

	if (esTransitable(c) && sensores.agentes[2] == '_')
		opciones.push_back({fc, cc, visitados[fc][cc], 2, c, prioridadTipo(c)});

	if (esTransitable(d) && sensores.agentes[3] == '_')
		opciones.push_back({fd, cd, visitados[fd][cd], 3, d, prioridadTipo(d)});

	if (puedo_correr &&
		esTransitable(CC) &&
		sensores.agentes[6] == '_' &&
		esTransitable(c) &&
		sensores.agentes[2] == '_')
	{
		opciones.push_back({fcc, ccc, visitados[fcc][ccc], 6, CC, prioridadTipo(CC)});
	}

	// Ordenar y devolver la mejor opción
	if (!opciones.empty())
	{
		std::sort(opciones.begin(), opciones.end(), [](const Opcion &a, const Opcion &b)
				  {
			if (a.prioridad != b.prioridad)
				return a.prioridad < b.prioridad;
			if (a.visitas != b.visitas)
				return a.visitas < b.visitas;
			return a.posVision < b.posVision; });

		return opciones[0].posVision;
	}

	return 0;
}

int ComportamientoRescatador::ElegirDireccionMenosVisitadaNivel1(Sensores sensores)
{
	struct Opcion
	{
		int visitas;
		int pos; // 1 = izq, 2 = centro, 3 = der
	};

	vector<Opcion> opciones;

	int f = sensores.posF;
	int c_pos = sensores.posC;

	int dif_i = sensores.cota[1] - sensores.cota[0];
	int dif_c = sensores.cota[2] - sensores.cota[0];
	int dif_d = sensores.cota[3] - sensores.cota[0];

	int fi, ci, fc, cc, fd, cd;

	switch (sensores.rumbo)
	{
	case norte:
		fi = f - 1;
		ci = c_pos - 1;
		fc = f - 1;
		cc = c_pos;
		fd = f - 1;
		cd = c_pos + 1;
		break;
	case sur:
		fi = f + 1;
		ci = c_pos + 1;
		fc = f + 1;
		cc = c_pos;
		fd = f + 1;
		cd = c_pos - 1;
		break;
	case este:
		fi = f - 1;
		ci = c_pos + 1;
		fc = f;
		cc = c_pos + 1;
		fd = f + 1;
		cd = c_pos + 1;
		break;
	case oeste:
		fi = f + 1;
		ci = c_pos - 1;
		fc = f;
		cc = c_pos - 1;
		fd = f - 1;
		cd = c_pos - 1;
		break;
	case noreste:
		fi = f - 1;
		ci = c_pos;
		fc = f - 1;
		cc = c_pos + 1;
		fd = f;
		cd = c_pos + 1;
		break;
	case sureste:
		fi = f;
		ci = c_pos + 1;
		fc = f + 1;
		cc = c_pos + 1;
		fd = f + 1;
		cd = c_pos;
		break;
	case noroeste:
		fi = f;
		ci = c_pos - 1;
		fc = f - 1;
		cc = c_pos - 1;
		fd = f - 1;
		cd = c_pos;
		break;
	case suroeste:
		fi = f + 1;
		ci = c_pos;
		fc = f + 1;
		cc = c_pos - 1;
		fd = f;
		cd = c_pos - 1;
		break;
	}

	if ((sensores.superficie[1] == 'C' || sensores.superficie[1] == 'S' || sensores.superficie[1] == 'X') &&
		abs(dif_i) <= 1 && sensores.agentes[1] == '_')
		opciones.push_back({visitados[fi][ci], 1});

	if ((sensores.superficie[2] == 'C' || sensores.superficie[2] == 'S' || sensores.superficie[2] == 'X') &&
		abs(dif_c) <= 1 && sensores.agentes[2] == '_')
		opciones.push_back({visitados[fc][cc], 2});

	if ((sensores.superficie[3] == 'C' || sensores.superficie[3] == 'S' || sensores.superficie[3] == 'X') &&
		abs(dif_d) <= 1 && sensores.agentes[3] == '_')
		opciones.push_back({visitados[fd][cd], 3});

	if (!opciones.empty())
	{
		sort(opciones.begin(), opciones.end(), [](Opcion a, Opcion b)
			 {
			if (a.visitas != b.visitas)
				return a.visitas < b.visitas;
			auto prioridad = [](int p) {
				if (p == 2) return 0; if (p == 3) return 1; if (p == 1) return 2;
				return 3;
			};
			return prioridad(a.pos) < prioridad(b.pos); });
		return opciones[0].pos;
	}

	return 0;
}

char ComportamientoRescatador::ViablePorAlturaNivel1(char casilla, int dif, bool zap)
{
	if ((casilla == 'C' || casilla == 'S' || casilla == 'X') && (abs(dif) <= 1 || (zap && abs(dif) <= 2)))
		return casilla;
	else
		return 'P'; // no transitable
}

Action ComportamientoRescatador::ComportamientoRescatadorNivel_1(Sensores sensores)
{
	Action accion;

	// 1. Actualizar la información del mapa
	SituarSensorEnMapaR(mapaResultado, mapaCotas, sensores);
	marcarVisitado(sensores.posF, sensores.posC);

	// 2. Verificar si recoge zapatillas
	if (sensores.superficie[0] == 'D')
		tiene_zapatillas = true;

	// 3. Comprobar si se puede correr
	int difAlturaFinal = sensores.cota[6] - sensores.cota[0];
	char terrenoIntermedio = sensores.superficie[2];
	char terrenoFinal = sensores.superficie[6];
	char ocupIntermedio = sensores.agentes[2];
	char ocupFinal = sensores.agentes[6];

	bool puedo_correr = PuedoCorrer(difAlturaFinal, tiene_zapatillas, terrenoIntermedio, terrenoFinal, ocupIntermedio, ocupFinal);

	int avance = puedo_correr ? 2 : 1;

	// 4. Clasificamos casillas visibles como viables por altura
	char i = ViablePorAlturaNivel1(sensores.superficie[1], sensores.cota[1] - sensores.cota[0], tiene_zapatillas);

	char c = ViablePorAlturaNivel1(sensores.superficie[2], sensores.cota[2] - sensores.cota[0], tiene_zapatillas);

	char d = ViablePorAlturaNivel1(sensores.superficie[3], sensores.cota[3] - sensores.cota[0], tiene_zapatillas);

	char cc = sensores.superficie[6]; // casilla 2 pasos hacia delante

	// 5. Usamos la misma función del nivel 0
	int direccion = ElegirDireccionMenosVisitadaNivel1(sensores);

	// Si está en medio de un giro compuesto
	if (giro45Izq != 0)
	{
		giro45Izq--;
		return TURN_L;
	}

	// 7. Seleccionamos acción según dirección elegida

	switch (direccion)
	{
	case 6:
		return last_action = RUN;
	case 2:
		return last_action = WALK;
	case 1:
		giro45Izq = 1; // Simula giro de 45º izquierda con 1 TURN_SR
		return last_action = TURN_SR;
	case 3:
		return last_action = TURN_SR;
	default:
		return last_action = TURN_L;
	}

	return IDLE;
}

void AnularMatrizR(vector<vector<unsigned char>> &m)
{
	for (int i = 0; i < m[0].size(); i++)
	{
		for (int j = 0; j < m.size(); j++)
		{
			m[i][j] = 0;
		}
	}
}

void ComportamientoRescatador::VisualizaPlan(const EstadoR &st, const list<Action> &plan)
{
	AnularMatrizR(mapaConPlan);
	EstadoR cst = st;
	auto it = plan.begin();
	while (it != plan.end())
	{
		switch (*it)
		{
		case RUN:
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
			mapaConPlan[cst.f][cst.c] = 3;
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
			mapaConPlan[cst.f][cst.c] = 1;
			break;
		case TURN_SR:
			cst.brujula = (cst.brujula + 1) % 8;
			break;
		case TURN_L:
			cst.brujula = (cst.brujula + 6) % 8;
			break;
		}
		it++;
	}
}

void ComportamientoRescatador::PintaPlan(const list<Action> &plan, bool zap)
{
	auto it = plan.begin();
	while (it != plan.end())
	{
		if (*it == WALK)
		{
			cout << "W ";
		}
		else if (*it == RUN)
		{
			cout << "R ";
		}
		else if (*it == TURN_SR)
		{
			cout << "r ";
		}
		else if (*it == TURN_L)
		{
			cout << "L ";
		}
		else if (*it == CALL_ON)
		{
			cout << "C ";
		}
		else if (*it == CALL_OFF)
		{
			cout << "c ";
		}
		else if (*it == IDLE)
		{
			cout << "I ";
		}
		else
		{
			cout << "-_ ";
		}
		it++;
	}
	cout << "( longitud " << plan.size();
	if (zap)
		cout << "[Z]";
	cout << ")\n";
}

EstadoR NextCasillaRescatador(const EstadoR &st)
{
	EstadoR siguiente = st;
	switch (st.brujula)
	{
	case norte:
		siguiente.f--;
		break;
	case noreste:
		siguiente.f--;
		siguiente.c++;
		break;
	case este:
		siguiente.c++;
		break;
	case sureste:
		siguiente.f++;
		siguiente.c++;
		break;
	case sur:
		siguiente.f++;
		break;
	case suroeste:
		siguiente.f++;
		siguiente.c--;
		break;
	case oeste:
		siguiente.c--;
		break;
	case noroeste:
		siguiente.f--;
		siguiente.c--;
		break;
	default:
		break;
	}
	return siguiente;
}

bool CasillaAccesibleRescatador(const EstadoR &st, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura)
{
	EstadoR next = NextCasillaRescatador(st);

	bool check1 = false;
	bool check2 = false;
	bool check3 = false;

	check1 = terreno[next.f][next.c] != 'P' && terreno[next.f][next.c] != 'M';
	check2 = terreno[next.f][next.c] != 'B';

	int dif = abs(altura[next.f][next.c] - altura[st.f][st.c]);

	check3 = (dif <= 1) || (dif <= 2 && st.zapatillas);

	return check1 && check2 && check3;
}

bool CasillaAccesibleRescatadorN4(const EstadoR &st, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura)
{
	EstadoR next = NextCasillaRescatador(st);

	// Verifica que el destino esté dentro del mapa
	if (next.f < 0 || next.f >= terreno.size() || next.c < 0 || next.c >= terreno[0].size())
		return false;

	char tipo = terreno[next.f][next.c];

	// Si es intransitable directo
	if (tipo == 'P' || tipo == 'M' || tipo == 'B')
		return false;

	// Si es desconocido, lo permitimos
	if (tipo == '?')
		return true;

	// Verificamos el desnivel
	int dif = abs(altura[next.f][next.c] - altura[st.f][st.c]);
	if (dif > (st.zapatillas ? 2 : 1))
		return false;

	// Todo bien
	return true;
}

bool ComportamientoRescatador::PuedoCorrerDesdeEstado(
	const EstadoR &st,
	const vector<vector<unsigned char>> &terreno,
	const vector<vector<unsigned char>> &altura)
{
	EstadoR intermedia = st;
	EstadoR destino = st;

	// Movimiento intermedio
	intermedia = NextCasillaRescatador(intermedia);
	destino = NextCasillaRescatador(intermedia); // avanzar dos veces

	if (destino.f < 0 || destino.f >= terreno.size() || destino.c < 0 || destino.c >= terreno[0].size())
		return false;

	char terrenoIntermedio = terreno[intermedia.f][intermedia.c];
	char terrenoDestino = terreno[destino.f][destino.c];

	int altOrig = altura[st.f][st.c];
	int altDest = altura[destino.f][destino.c];

	int difAltura = altDest - altOrig;

	bool alturaOk = abs(difAltura) <= 1 || (st.zapatillas && abs(difAltura) <= 2);

	// Verificamos que ambos terrenos (intermedio y destino) sean transitables
	bool intermedioTransitable = (terrenoIntermedio == 'C' || terrenoIntermedio == 'S' ||
								  terrenoIntermedio == 'T' || terrenoIntermedio == 'A' ||
								  terrenoIntermedio == 'D' || terrenoIntermedio == 'X');

	bool destinoTransitable = (terrenoDestino == 'C' || terrenoDestino == 'S' ||
							   terrenoDestino == 'T' || terrenoDestino == 'A' ||
							   terrenoDestino == 'D' || terrenoDestino == 'X');

	bool transitables = intermedioTransitable && destinoTransitable;

	return alturaOk && transitables;
}

bool PuedoCorrerDesdeEstadoN4(
	const EstadoR &st,
	const vector<vector<unsigned char>> &terreno,
	const vector<vector<unsigned char>> &altura)
{
	EstadoR intermedia = NextCasillaRescatador(st);
	EstadoR destino = NextCasillaRescatador(intermedia);

	// Verificar que ambas casillas están dentro del mapa
	if (intermedia.f < 0 || intermedia.f >= terreno.size() || intermedia.c < 0 || intermedia.c >= terreno[0].size())
		return false;

	if (destino.f < 0 || destino.f >= terreno.size() || destino.c < 0 || destino.c >= terreno[0].size())
		return false;

	char tInter = terreno[intermedia.f][intermedia.c];
	char tDest = terreno[destino.f][destino.c];

	// Si alguna es intransitable claramente
	if (tInter == 'P' || tInter == 'M' || tInter == 'B' || tDest == 'P' || tDest == 'M' || tDest == 'B')
		return false;

	// Se permite correr sobre '?'
	bool transitable = (tInter == '?' || tInter == 'C' || tInter == 'S' || tInter == 'T' ||
						tInter == 'A' || tInter == 'D' || tInter == 'X') &&
					   (tDest == '?' || tDest == 'C' || tDest == 'S' || tDest == 'T' ||
						tDest == 'A' || tDest == 'D' || tDest == 'X');

	if (!transitable)
		return false;

	// Diferencia de altura
	int altOrig = altura[st.f][st.c];
	int altDest = altura[destino.f][destino.c];
	int difAltura = abs(altDest - altOrig);

	if (difAltura > (st.zapatillas ? 2 : 1))
		return false;

	return true;
}

EstadoR ComportamientoRescatador::applyR(Action accion, const EstadoR &st,
										 const vector<vector<unsigned char>> &terreno,
										 const vector<vector<unsigned char>> &altura)
{
	EstadoR next = st;

	switch (accion)
	{
	case WALK:
		if (CasillaAccesibleRescatador(st, terreno, altura))
		{
			next = NextCasillaRescatador(st);
		}
		break;
	case RUN:
		if (PuedoCorrerDesdeEstado(st, terreno, altura))
		{
			EstadoR intermedia = NextCasillaRescatador(st);
			next = NextCasillaRescatador(intermedia);
		}
		break;
	case TURN_SR:
		next.brujula = (next.brujula + 1) % 8;
		break;
	case TURN_L:
		next.brujula = (next.brujula + 6) % 8;
		break;
	}

	return next;
}

int CalcularCoste(EstadoR estado, Action accion,
				  const vector<vector<unsigned char>> &terreno,
				  const vector<vector<unsigned char>> &altura)
{
	int coste = 1;

	char terrenoOrig = terreno[estado.f][estado.c];
	int altOrig = altura[estado.f][estado.c];
	int altDest = altOrig;

	if (accion == WALK || accion == RUN)
	{
		EstadoR dest = estado;

		if (accion == WALK)
			dest = NextCasillaRescatador(estado);
		else if (accion == RUN)
		{
			EstadoR intermedia = NextCasillaRescatador(estado);
			dest = NextCasillaRescatador(intermedia);
		}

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

	case RUN:
		if (terrenoOrig == 'A')
			coste = 150 + 15 * signo;
		else if (terrenoOrig == 'T')
			coste = 35 + 5 * signo;
		else if (terrenoOrig == 'S')
			coste = 3 + 2 * signo;
		else
			coste = 1;
		break;

	case TURN_L:
		if (terrenoOrig == 'A')
			coste = 30;
		else if (terrenoOrig == 'T')
			coste = 5;
		else if (terrenoOrig == 'S')
			coste = 1;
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

/**
 * @brief Algoritmo de Dijkstra para el agente Rescatador.
 *
 * Calcula la ruta de menor coste acumulado desde un estado inicial hasta un estado final.
 *
 * @param inicio Estado inicial del agente (posición, orientación, zapatillas).
 * @param final Estado objetivo (solo se considera la posición f y c).
 * @param terreno Mapa de tipos de casillas (agua, camino, bosque, etc.).
 * @param altura Mapa de alturas del terreno.
 * @return list<Action> Plan (secuencia de acciones) para llegar al destino, vacío si no hay solución.
 */
list<Action> ComportamientoRescatador::DijkstraRescatador(
	const EstadoR &inicio, const EstadoR &final,
	const vector<vector<unsigned char>> &terreno,
	const vector<vector<unsigned char>> &altura)
{

	// Cola con prioridad que mantiene nodos pendientes por explorar
	// (abiertos), ordenados por coste.
	// Siempre se extrae el nodo con menor coste acumulado.
	priority_queue<NodoR> frontier;
	set<EstadoR> explored;		   // Cerrados
	map<EstadoR, int> costeMinimo; // Se guardan los nodos ya explorados
	list<Action> path;

	// Nodo actual que se explora
	NodoR current_node;
	current_node.estado = inicio;
	current_node.coste = 0;

	// Insertamos el nodo inicial en la cola y lo registramos con coste 0
	frontier.push(current_node);
	costeMinimo[inicio] = 0;

	while (!frontier.empty()) // mientras haya nodos por explorar
	{
		// Seleccionamos el nodo con menor coste acumulado
		current_node = frontier.top();
		frontier.pop();

		// Si ya ha sido explorado, lo ignoramos
		if (explored.find(current_node.estado) != explored.end())
			continue;

		// Marcamos el nodo como explorado
		explored.insert(current_node.estado);

		// Revisar si es solución
		if (current_node.estado.f == final.f && current_node.estado.c == final.c)
		{
			path = current_node.secuencia;
			break;
		}

		// Si pisa zapatillas
		EstadoR estado_actual = current_node.estado;
		// tiene_zap no esta?
		if (terreno[estado_actual.f][estado_actual.c] == 'D')
			estado_actual.zapatillas = true;

		// === Acciones posibles ===
		for (Action a : {WALK, RUN, TURN_SR, TURN_L})
		{
			EstadoR sucesor_estado = applyR(a, estado_actual, terreno, altura);
			if (!(sucesor_estado == estado_actual)) // Evita estancarse si la acción no aplica
			{
				int nuevo_coste = current_node.coste + CalcularCoste(estado_actual, a, terreno, altura);

				// Si no se ha visitado o se encuentra mejor coste
				if (costeMinimo.find(sucesor_estado) == costeMinimo.end() || nuevo_coste < costeMinimo[sucesor_estado])
				{
					// Creamos el nodo sucesor con la nueva secuencia y coste
					NodoR sucesor;
					sucesor.estado = sucesor_estado;
					sucesor.secuencia = current_node.secuencia;
					sucesor.secuencia.push_back(a);
					sucesor.coste = nuevo_coste;

					frontier.push(sucesor);

					// Actualizamos el menor coste para ese estado
					costeMinimo[sucesor_estado] = nuevo_coste;
				}
			}
		}
	}

	return path; // Vacía si no se encontró solución
}

Action ComportamientoRescatador::ComportamientoRescatadorNivel_2(Sensores sensores)
{
	Action accion = IDLE;
	if (!hayPlan)
	{
		// Invocar al método de búsqueda
		EstadoR inicio, fin;
		inicio.f = sensores.posF;
		inicio.c = sensores.posC;
		inicio.brujula = sensores.rumbo;
		inicio.zapatillas = tiene_zapatillas;
		fin.f = sensores.destinoF;
		fin.c = sensores.destinoC;
		plan = DijkstraRescatador(inicio, fin, mapaResultado, mapaCotas);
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

Action ComportamientoRescatador::ComportamientoRescatadorNivel_0(Sensores sensores)
{
	Action accion;

	// Actualizar la información del mapa
	SituarSensorEnMapaR(mapaResultado, mapaCotas, sensores);
	marcarVisitado(sensores.posF, sensores.posC);

	// Verificar si el agente recoge zapatillas
	if (sensores.superficie[0] == 'D')
		tiene_zapatillas = true;

	bool puedo_correr = false;

	int difAlturaFinal = sensores.cota[6] - sensores.cota[0];
	char terrenoIntermedio = sensores.superficie[2];
	char terrenoFinal = sensores.superficie[6];
	char ocupIntermedio = sensores.agentes[2];
	char ocupFinal = sensores.agentes[6];

	puedo_correr = PuedoCorrer(difAlturaFinal, tiene_zapatillas, terrenoIntermedio, terrenoFinal, ocupIntermedio, ocupFinal);
	int avance = (puedo_correr ? 2 : 1);

	char i = ViablePorAlturaR(sensores.superficie[1], sensores.cota[1] - sensores.cota[0], tiene_zapatillas);
	char c = ViablePorAlturaR(sensores.superficie[2], sensores.cota[2] - sensores.cota[0], tiene_zapatillas);
	char d = ViablePorAlturaR(sensores.superficie[3], sensores.cota[3] - sensores.cota[0], tiene_zapatillas);
	char cc = sensores.superficie[6];

	int pos = VeoCasillaInteresanteR(i, c, d, cc, tiene_zapatillas, sensores, puedo_correr);

	// Si llegó al objetivo, se queda QUIETO
	if (sensores.superficie[0] == 'X')
	{
		return IDLE;
	}

	int direccion = ElegirDireccionMenosVisitada(sensores);

	// Si está en medio de un giro compuesto
	if (giro45Izq != 0)
	{
		giro45Izq--;
		return TURN_L;
	}
	else
	{
		switch (direccion)
		{
		case 6:
			return last_action = RUN;
		case 2:
			return last_action = WALK;
		case 1:
			giro45Izq = 1; // Simula giro de 45º izquierda con 1 TURN_SR
			return last_action = TURN_SR;
		case 3:
			return last_action = TURN_SR;
		default:
			return last_action = TURN_L;
		}

		return IDLE;
	}
}

Action ComportamientoRescatador::ComportamientoRescatadorNivel_3(Sensores sensores)
{
}

int CalcularCosteN4(EstadoR estado, Action accion,
					const vector<vector<unsigned char>> &terreno,
					const vector<vector<unsigned char>> &altura)
{
	int coste = 1;

	char terrenoOrig = terreno[estado.f][estado.c];
	int altOrig = altura[estado.f][estado.c];
	int altDest = altOrig;

	EstadoR dest = estado;

	if (accion == WALK)
		dest = NextCasillaRescatador(estado);
	else if (accion == RUN)
		dest = NextCasillaRescatador(NextCasillaRescatador(estado));

	if (dest.f < 0 || dest.f >= terreno.size() || dest.c < 0 || dest.c >= terreno[0].size())
		return 9999; // Fuera del mapa

	char terrenoDest = terreno[dest.f][dest.c];
	altDest = altura[dest.f][dest.c];
	int delta = altDest - altOrig;

	// Si el destino es '?' (desconocido), penalizamos pero lo permitimos
	if (terrenoDest == '?')
		return 100;

	// Si es intransitable, coste muy alto
	if (terrenoDest == 'P' || terrenoDest == 'M' || terrenoDest == 'B')
		return 9999;

	// Si el desnivel es demasiado alto
	int limite = estado.zapatillas ? 2 : 1;
	if (abs(delta) > limite)
		return 9999;

	// Penalización positiva/negativa por subir/bajar
	int signo = (delta > 0) ? 1 : (delta < 0) ? -1
											  : 0;

	switch (accion)
	{
	case WALK:
		if (terrenoDest == 'A')
			coste = 100 + 10 * signo;
		else if (terrenoDest == 'T')
			coste = 20 + 5 * signo;
		else if (terrenoDest == 'S')
			coste = 2 + 1 * signo;
		else
			coste = 1;
		break;

	case RUN:
		if (terrenoDest == 'A')
			coste = 150 + 15 * signo;
		else if (terrenoDest == 'T')
			coste = 35 + 5 * signo;
		else if (terrenoDest == 'S')
			coste = 3 + 2 * signo;
		else
			coste = 1;
		break;

	case TURN_L:
	case TURN_SR:
		coste = 1; // Girar siempre tiene poco coste, no afecta al terreno de destino
		break;

	default:
		coste = 1;
		break;
	}

	return coste;
}

EstadoR ComportamientoRescatador::applyR4(Action accion, const EstadoR &st,
										  const vector<vector<unsigned char>> &terreno,
										  const vector<vector<unsigned char>> &altura)
{
	EstadoR next = st;

	switch (accion)
	{
	case WALK:
		if (CasillaAccesibleRescatadorN4(st, terreno, altura))
		{
			next = NextCasillaRescatador(st);
		}
		break;
	case RUN:
		if (PuedoCorrerDesdeEstadoN4(st, terreno, altura))
		{
			EstadoR intermedia = NextCasillaRescatador(st);
			next = NextCasillaRescatador(intermedia);
		}
		break;
	case TURN_SR:
		next.brujula = (next.brujula + 1) % 8;
		break;
	case TURN_L:
		next.brujula = (next.brujula + 6) % 8;
		break;
	}

	return next;
}

list<Action> ComportamientoRescatador::DijkstraRescatadorN4(
	const EstadoR &inicio, const EstadoR &final,
	const vector<vector<unsigned char>> &terreno,
	const vector<vector<unsigned char>> &altura)
{
	priority_queue<NodoR> frontier;
	set<EstadoR> explored;
	map<EstadoR, int> costeMinimo;
	list<Action> path;

	NodoR current_node;
	current_node.estado = inicio;
	current_node.coste = 0;

	frontier.push(current_node);
	costeMinimo[inicio] = 0;

	while (!frontier.empty())
	{
		current_node = frontier.top();
		frontier.pop();

		if (explored.find(current_node.estado) != explored.end())
			continue;

		explored.insert(current_node.estado);

		if (current_node.estado.f == final.f && current_node.estado.c == final.c)
		{
			path = current_node.secuencia;
			break;
		}

		EstadoR estado_actual = current_node.estado;
		if (terreno[estado_actual.f][estado_actual.c] == 'D')
			estado_actual.zapatillas = true;

		for (Action a : {WALK, RUN, TURN_SR, TURN_L})
		{
			EstadoR sucesor_estado = applyR4(a, estado_actual, terreno, altura);

			if (!(sucesor_estado == estado_actual))
			{
				int nuevo_coste = current_node.coste + CalcularCosteN4(estado_actual, a, terreno, altura);

				// Si no se ha visitado o se encuentra mejor coste
				if (costeMinimo.find(sucesor_estado) == costeMinimo.end() ||
					nuevo_coste < costeMinimo[sucesor_estado])
				{
					NodoR sucesor;
					sucesor.estado = sucesor_estado;
					sucesor.secuencia = current_node.secuencia;
					sucesor.secuencia.push_back(a);
					sucesor.coste = nuevo_coste;

					frontier.push(sucesor);
					costeMinimo[sucesor_estado] = nuevo_coste;
				}
			}
		}
	}

	return path;
} 

Action ComportamientoRescatador::ComportamientoRescatadorNivel_4(Sensores sensores)
{
	Action accion = IDLE;

	// 1. Actualizar mapa y recoger zapatillas
	SituarSensorEnMapaR(mapaResultado, mapaCotas, sensores);
	marcarVisitado(sensores.posF, sensores.posC);

	if (sensores.superficie[0] == 'D')
	{
		tiene_zapatillas = true;
	}

	// 2. Verificar si hemos llegado al destino
	bool en_destino = sensores.posF == sensores.destinoF && sensores.posC == sensores.destinoC;

	if (en_destino)
	{
		if (!sensores.gravedad)
		{
			return IDLE;
		}
		else
		{
			return CALL_ON;
		}
	}

	// 3. Estados
	EstadoR inicio = {sensores.posF, sensores.posC, sensores.rumbo, tiene_zapatillas};
	EstadoR fin = {sensores.destinoF, sensores.destinoC, 0, false};

	// 4. Generar plan si no existe
	if (!hayPlan)
	{
		plan = DijkstraRescatadorN4(inicio, fin, mapaResultado, mapaCotas);

		if (!plan.empty())
		{
			cout << "[Nivel 4] Plan generado con éxito. Longitud: " << plan.size() << "\n";
			VisualizaPlan(inicio, plan);
			PintaPlan(plan, tiene_zapatillas);
			hayPlan = true;
		}
	}

	// 5. Ejecutar el plan
	if (hayPlan && !plan.empty())
	{
		accion = plan.front();

		EstadoR actual = {sensores.posF, sensores.posC, sensores.rumbo, tiene_zapatillas};
		EstadoR siguiente = applyR4(accion, actual, mapaResultado, mapaCotas);

		bool noSeMovio = siguiente.f == actual.f && siguiente.c == actual.c;
		bool esMovimiento = accion == WALK || accion == RUN;

		if (noSeMovio && esMovimiento)
		{
			hayPlan = false;
			plan.clear();
			accion = ComportamientoRescatadorNivel_1(sensores);
			return accion;
		}

		plan.pop_front(); 
	}

	// 6. Si termina el plan
	if (plan.empty())
	{
		hayPlan = false;
	}

	// 7. Exploración reactiva si no hay plan
	if (!hayPlan)
	{
		accion = ComportamientoRescatadorNivel_1(sensores);
	}

	return accion;
}

int ComportamientoRescatador::interact(Action accion, int valor)
{
	return 0;
}

bool ComportamientoRescatador::PuedoCorrer(int difAlturaFinal, bool tiene_zapatillas, char terrenoIntermedio, char terrenoFinal, char ocupIntermedio, char ocupFinal)
{

	bool puedo_correr = false;

	// La diferencia de altura entre la casilla inicial y final sea inferior a 2 en valor absoluto
	// Con ZAPATILLAS el desnivel superable puede ser inferior a 3.
	bool alturaOk = abs(difAlturaFinal) < 2 || (tiene_zapatillas && abs(difAlturaFinal) < 3);

	bool casillasTransitables = false;

	// La casilla de destino y la intermedia deben sean transitables
	if (terrenoIntermedio == 'C' || terrenoIntermedio == 'D' || terrenoIntermedio == 'X')
	{
		if (terrenoFinal == 'C' || terrenoFinal == 'D' || terrenoFinal == 'X')
		{
			casillasTransitables = true;
		}
	}

	// No puede haber un agente en la casilla intermedia o final
	bool casillasLibres = ocupIntermedio == '_' && ocupFinal == '_';

	if (casillasLibres && casillasTransitables && alturaOk)
	{
		puedo_correr = true;
	}

	return puedo_correr;
}

int ComportamientoRescatador::VeoCasillaInteresanteR(char i, char c, char d, char CC, bool zap, Sensores sensores, bool puedo_correr)
{
	struct Opcion
	{
		int fila, col;
		int visitas;
		int posVision; // 1 izquierda, 2 centro, 3 derecha
		char tipo;
		bool libre;
	};

	vector<Opcion> opciones;

	// Mapeo rápido
	int f = sensores.posF;
	int c_pos = sensores.posC;
	Orientacion o = sensores.rumbo;

	// Coordenadas de las 3 casillas
	int fi, ci, fc, cc, fd, cd, fcc, ccc; // fcc y ccc son la fila y la columna de la casilla 6

	switch (o)
	{
	case norte:
		fi = f - 1;
		ci = c_pos - 1;
		fc = f - 1;
		cc = c_pos;
		fd = f - 1;
		cd = c_pos + 1;
		fcc = f - 2;
		ccc = c_pos;
		break;
	case sur:
		fi = f + 1;
		ci = c_pos + 1;
		fc = f + 1;
		cc = c_pos;
		fd = f + 1;
		cd = c_pos - 1;
		fcc = f + 2;
		ccc = c_pos;
		break;
	case este:
		fi = f - 1;
		ci = c_pos + 1;
		fc = f;
		cc = c_pos + 1;
		fd = f + 1;
		cd = c_pos + 1;
		fcc = f;
		ccc = c_pos + 2;
		break;
	case oeste:
		fi = f + 1;
		ci = c_pos - 1;
		fc = f;
		cc = c_pos - 1;
		fd = f - 1;
		cd = c_pos - 1;
		fcc = f;
		ccc = c_pos - 2;
		break;
	case noreste:
		fi = f - 1;
		ci = c_pos;
		fc = f - 1;
		cc = c_pos + 1;
		fd = f;
		cd = c_pos + 1;
		fcc = f - 2;
		ccc = c_pos + 2;
		break;
	case sureste:
		fi = f;
		ci = c_pos + 1;
		fc = f + 1;
		cc = c_pos + 1;
		fd = f + 1;
		cd = c_pos;
		fcc = f + 2;
		ccc = c_pos + 2;
		break;
	case noroeste:
		fi = f;
		ci = c_pos - 1;
		fc = f - 1;
		cc = c_pos - 1;
		fd = f - 1;
		cd = c_pos;
		fcc = f - 2;
		ccc = c_pos - 2;
		break;
	case suroeste:
		fi = f + 1;
		ci = c_pos;
		fc = f + 1;
		cc = c_pos - 1;
		fd = f;
		cd = c_pos - 1;
		fcc = f + 2;
		ccc = c_pos - 2;
		break;
	}

	// Solo se consideran C o X y sin agentes
	if ((i == 'C' || i == 'X') && sensores.agentes[1] == '_')
		opciones.push_back({fi, ci, visitados[fi][ci], 1, i, true});
	if ((c == 'C' || c == 'X') && sensores.agentes[2] == '_')
		opciones.push_back({fc, cc, visitados[fc][cc], 2, c, true});
	if ((d == 'C' || d == 'X') && sensores.agentes[3] == '_')
		opciones.push_back({fd, cd, visitados[fd][cd], 3, d, true});
	if ((cc == 'C' || cc == 'X') && sensores.agentes[3] == '_' && c == 'C' && sensores.agentes[2] == '_')
		opciones.push_back({fcc, ccc, visitados[fcc][ccc], 6, CC, true});

	if (!opciones.empty())
	{
		// Ordenar por visitas (menos visitada primero)
		sort(opciones.begin(), opciones.end(), [](Opcion a, Opcion b)
			 { return a.visitas < b.visitas; });
		return opciones[0].posVision; // Devuelve 1, 2, 3 o 6
	}

	// Nada interesante
	return 0;
}

int ComportamientoRescatador::ElegirDireccionMenosVisitada(Sensores sensores)
{
	struct Opcion
	{
		int visitas;
		int pos; // 1 = izquierda, 2 = centro, 3 = derecha, 6 = cc
	};

	vector<Opcion> opciones;

	int f = sensores.posF;
	int c_pos = sensores.posC;
	int dif_i = sensores.cota[1] - sensores.cota[0];
	int dif_c = sensores.cota[2] - sensores.cota[0];
	int dif_d = sensores.cota[3] - sensores.cota[0];
	int dif_cc = sensores.cota[6] - sensores.cota[0];

	// Coordenadas reales según rumbo
	int fi, ci, fc, cc, fd, cd, fcc, ccc;

	switch (sensores.rumbo)
	{
	case norte:
		fi = f - 1;
		ci = c_pos - 1;
		fc = f - 1;
		cc = c_pos;
		fd = f - 1;
		cd = c_pos + 1;
		fcc = f - 2;
		ccc = c_pos;
		break;
	case sur:
		fi = f + 1;
		ci = c_pos + 1;
		fc = f + 1;
		cc = c_pos;
		fd = f + 1;
		cd = c_pos - 1;
		fcc = f + 2;
		ccc = c_pos;
		break;
	case este:
		fi = f - 1;
		ci = c_pos + 1;
		fc = f;
		cc = c_pos + 1;
		fd = f + 1;
		cd = c_pos + 1;
		fcc = f;
		ccc = c_pos + 2;
		break;
	case oeste:
		fi = f + 1;
		ci = c_pos - 1;
		fc = f;
		cc = c_pos - 1;
		fd = f - 1;
		cd = c_pos - 1;
		fcc = f;
		ccc = c_pos - 2;
		break;
	case noreste:
		fi = f - 1;
		ci = c_pos;
		fc = f - 1;
		cc = c_pos + 1;
		fd = f;
		cd = c_pos + 1;
		fcc = f - 2;
		ccc = c_pos + 2;
		break;
	case sureste:
		fi = f;
		ci = c_pos + 1;
		fc = f + 1;
		cc = c_pos + 1;
		fd = f + 1;
		cd = c_pos;
		fcc = f + 2;
		ccc = c_pos + 2;
		break;
	case noroeste:
		fi = f;
		ci = c_pos - 1;
		fc = f - 1;
		cc = c_pos - 1;
		fd = f - 1;
		cd = c_pos;
		fcc = f - 2;
		ccc = c_pos - 2;
		break;
	case suroeste:
		fi = f + 1;
		ci = c_pos;
		fc = f + 1;
		cc = c_pos - 1;
		fd = f;
		cd = c_pos - 1;
		fcc = f + 2;
		ccc = c_pos - 2;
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

	// cc
	if ((sensores.superficie[6] == 'C' || sensores.superficie[6] == 'X') &&
		abs(dif_cc) <= 1 && sensores.agentes[6] == '_' && sensores.superficie[2] == 'C' && abs(dif_c) <= 1 && sensores.agentes[2] == '_')
	{
		opciones.push_back({visitados[fcc][ccc], 6});
	}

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
					case 6: return 6; // centro run, más prioritario
					case 2: return 0; // centro
					case 3: return 1; // derecha
					case 1: return 2; // izquierda
					default: return 3; // no debería pasar
				}
			};
		
			return prioridad(a.pos) < prioridad(b.pos); });
		return opciones[0].pos; // 1 = izq, 2 = centro, 3 = der, 6 = cc
	}

	return 0; // No hay casillas interesantes
}

char ComportamientoRescatador::ViablePorAlturaR(char casilla, int dif, bool zap)
{
	if (abs(dif) <= 1 || (zap && abs(dif) <= 2))
		return casilla;
	else
		return 'P'; // No es viable
}

void ComportamientoRescatador::SituarSensorEnMapaR(vector<vector<unsigned char>> &m, vector<vector<unsigned char>> &a, Sensores sensores)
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