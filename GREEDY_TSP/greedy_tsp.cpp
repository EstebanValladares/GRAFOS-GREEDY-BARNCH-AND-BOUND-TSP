/**
 * @file tsp_greedy.cpp
 * @brief Implementacion del algoritmo Greedy para el Problema del Agente Viajero (TSP).
 * * REFERENCIAS BIBLIOGRAFICAS:
 * [1] Rodriguez Tello, E. A. (2025). Algoritmos voraces (greedy). Notas de curso, CINVESTAV, pp. 1-29.
 * [2] Brassard, G., & Bratley, P. (1996). Fundamentals of Algorithmics. Prentice Hall.
 */

#include <iostream>
#include <vector>
#include <limits>
#include <iomanip>
#include <chrono>

using namespace std;

/**
 * Funcion: tsp_ciudad_cercana
 * Los algoritmos voraces construyen una solucion paso a paso mediante una secuencia 
 * de elecciones (Rodriguez Tello, 2025, p. 4).
 */
vector<int> tsp_ciudad_cercana(int N, const vector<vector<int>>& dist,
                               long long& coste_total, long long& operaciones) {
    vector<int> tour;
    vector<bool> visitado(N, false);

    coste_total = 0;
    operaciones = 0;

    // Se inicia con un vertice cualquiera del grafo (Rodriguez Tello, 2025, p. 13).
    int ciudad_actual = 0; 
    visitado[ciudad_actual] = true;
    tour.push_back(ciudad_actual);

    // El proceso se repite hasta que todos los vertices estan incluidos (Rodriguez Tello, 2025, p. 13).
    for (int step = 0; step < N - 1; ++step) {
        int siguiente_ciudad = -1;
        int min_dist = numeric_limits<int>::max();

        // PASO VORAZ: Se elige la opcion localmente optima (Rodriguez Tello, 2025, p. 4).
        // Se busca el vertice mas cercano a los ya visitados (Rodriguez Tello, 2025, p. 13).
        for (int j = 0; j < N; ++j) {
            operaciones++; // Verificacion de factibilidad: ciudad no visitada (Rodriguez Tello, 2025, p. 4).
            if (!visitado[j]) {
                operaciones++; // Comparacion de distancia para optimalidad local.
                if (dist[ciudad_actual][j] < min_dist) {
                    min_dist = dist[ciudad_actual][j];
                    siguiente_ciudad = j;
                }
            }
        }

        // Las elecciones son irrevocables, no pueden cambiarse posteriormente (Rodriguez Tello, 2025, p. 4).
        tour.push_back(siguiente_ciudad);
        visitado[siguiente_ciudad] = true;

        coste_total += min_dist;
        ciudad_actual = siguiente_ciudad;
    }

    // Regreso al inicio para completar el ciclo del agente viajero.
    coste_total += dist[ciudad_actual][tour[0]];
    operaciones++; 

    return tour;
}

// Funcion para validar si la entrada de datos es consistente
bool esSimetrica(const vector<vector<int>>& dist, int N) {
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            if (dist[i][j] != dist[j][i]) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    // Optimizacion de entrada y salida
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N) || N <= 0) {
        cerr << "El numero de ciudades es invalido\n";
        return 1;
    }

    vector<vector<int>> dist(N, vector<int>(N));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (!(cin >> dist[i][j])) {
                cerr << "Formato incorrecto al leer matriz\n";
                return 1;
            }
            if (dist[i][j] < 0) {
                cerr << "Distancia negativa detectada.\n";
                return 1;
            }
        }
    }

    long long coste = 0;
    long long operaciones = 0;

    // Medicion de tiempo de alta precision
    auto start = chrono::high_resolution_clock::now();
    vector<int> tour = tsp_ciudad_cercana(N, dist, coste, operaciones);
    auto end = chrono::high_resolution_clock::now();

    double tiempo = chrono::duration<double>(end - start).count();

    // Despliegue de resultados finales
    cout << "\nCosto total: " << coste << "\n";
    cout << "Operaciones basicas: " << operaciones << "\n";
    cout << fixed << setprecision(8) << "Tiempo: " << tiempo << " segundos\n";

    cout << "Tour generado: ";
    for (int ciudad : tour) cout << ciudad << " ";
    cout << tour[0] << "\n"; 

    return 0;
}