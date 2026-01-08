/** * REFERENCIAS BIBLIOGRAFICAS:
 * [1] Rodriguez Tello, E. A. (2025). Backtracking y Branch and Bound. Notas de curso, CINVESTAV.
 * [2] Reinelt, G. (1991). TSPLIB - A Library of Sample Instances for the TSP. Universidad de Heidelberg.
 * (Instancias de prueba para validacion de algoritmos de optimizacion combinatoria).
 */
/**
 * Nota de implementacion: La integracion de una solucion Greedy como limite superior 
 * inicial para optimizar la poda en Branch and Bound sigue el enfoque practico en GitHub.
 * Referencia: https://github.com/donfaq/max_clique
 */

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <limits>

using namespace std;

int N; 
vector<vector<int>> C; 
long long op_basicas = 0;

/**
 * Clase Nodo: Representa un estado en el espacio de busqueda.
 * Los enfoques de Branch and Bound construyen soluciones agregando un componente a la vez 
 * y evaluan estas soluciones parciales (Rodriguez Tello, 2025, p. 4).
 */
class Nodo {
public:
    int lb;      // Cota inferior (Lower Bound)
    int costo;   // Costo acumulado
    int actual;  // Ciudad actual
    int nivel;   // Profundidad en el arbol de busqueda
    vector<int> camino;
    vector<bool> visitado;

    Nodo() : lb(0), costo(0), actual(0), nivel(0) {}

    // La cola de prioridad ayuda a explorar nodos con mejor cota inferior primero.
    bool operator>(const Nodo& otro) const {
        return lb > otro.lb;
    }
};

/**
 * Uso de Greedy para acotar el espacio de busqueda:
 * Se utiliza una solucion voraz para obtener un limite superior (Upper Bound) inicial, 
 * lo que permite podar ramas del arbol desde el comienzo (Rodriguez Tello, 2025, p. 31).
 */
int encontrar_limite_superior_inicial() {
    int costo = 0;
    int actual = 0;
    vector<bool> visitado(N, false);
    visitado[0] = true;
    int visitadas = 1;

    while (visitadas < N) {
        int mejor_siguiente = -1;
        int min_costo = numeric_limits<int>::max(); 
        for (int j = 0; j < N; ++j) {
            op_basicas++;
            if (!visitado[j] && C[actual][j] != 0 && C[actual][j] < min_costo) {
                min_costo = C[actual][j];
                mejor_siguiente = j;
            }
        }
        if (mejor_siguiente == -1) return numeric_limits<int>::max();
        costo += min_costo;
        actual = mejor_siguiente;
        visitado[actual] = true;
        visitadas++;
    }
    costo += C[actual][0];
    return costo;
}

/**
 * Funcion para calcular la cota inferior (Lower Bound):
 * Permite determinar si una rama puede conducir a una solucion mejor que la actual 
 * o si debe ser finalizada (Rodriguez Tello, 2025, p. 33).
 */
int calcular_lower_bound_opt(const Nodo& nodo) {
    op_basicas++;
    int lb = nodo.costo;
    // Se evaluan componentes restantes para decidir si se sigue generando el nodo (Rodriguez Tello, 2025, p. 4).
    for (int i = 0; i < N; ++i) {
        if (!nodo.visitado[i]) {
            int min_costo = numeric_limits<int>::max();
            for (int j = 0; j < N; ++j) {
                op_basicas++;
                if (i != j && C[i][j] != 0 && C[i][j] < min_costo) {
                    min_costo = C[i][j];
                }
            }
            if (min_costo != numeric_limits<int>::max()) lb += min_costo;
        }
    }
    return lb;
}

/**
 * Algoritmo Branch and Bound:
 * Explora el arbol de busqueda y utiliza la poda para descartar ramas 
 * que no superen el limite superior actual (Rodriguez Tello, 2025, p. 32).
 */
int branch_and_bound_tsp(vector<int>& mejor_camino_final) {
    int costo_optimo = encontrar_limite_superior_inicial();
    priority_queue<Nodo, vector<Nodo>, greater<Nodo>> pq;

    Nodo raiz;
    raiz.actual = 0;
    raiz.nivel = 1;
    raiz.camino = {0};
    raiz.visitado.resize(N, false);
    raiz.visitado[0] = true;
    raiz.lb = calcular_lower_bound_opt(raiz);
    
    pq.push(raiz);
    op_basicas++;

    while (!pq.empty()) {
        op_basicas++;
        Nodo actual = pq.top();
        pq.pop();

        // PODA: Si lb costo_optimo, el nodo se finaliza (Rodriguez Tello, 2025, p. 40).
        if (actual.lb >= costo_optimo) continue;

        if (actual.nivel == N) { 
            int costo_vuelta = C[actual.actual][0];
            if (costo_vuelta != 0) {
                int costo_total = actual.costo + costo_vuelta;
                if (costo_total < costo_optimo) {
                    // Se encuentra una nueva solucion optima y factible (Rodriguez Tello, 2025, p. 40).
                    costo_optimo = costo_total;
                    mejor_camino_final = actual.camino;
                    mejor_camino_final.push_back(0); 
                }
            }
            continue; 
        }

        for (int siguiente = 0; siguiente < N; ++siguiente) {
            if (!actual.visitado[siguiente] && C[actual.actual][siguiente] != 0) {
                Nodo hijo;
                hijo.nivel = actual.nivel + 1;
                hijo.camino = actual.camino;
                hijo.camino.push_back(siguiente);
                hijo.actual = siguiente;
                hijo.costo = actual.costo + C[actual.actual][siguiente];
                hijo.visitado = actual.visitado;
                hijo.visitado[siguiente] = true;
                hijo.lb = calcular_lower_bound_opt(hijo);

                // Solo se agregan hijos que prometan una mejor solucion (Rodriguez Tello, 2025, p. 32).
                if (hijo.lb < costo_optimo) {
                    pq.push(hijo); 
                    op_basicas++;
                }
            }
        }
    }
    return costo_optimo;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> N)) return 0;

    C.assign(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            cin >> C[i][j];

    vector<int> mejor_camino;
    clock_t inicio_tiempo = clock();
    
    int costo_final = branch_and_bound_tsp(mejor_camino);
    
    clock_t fin_tiempo = clock();
    double tiempo = (double)(fin_tiempo - inicio_tiempo) / CLOCKS_PER_SEC;

    cout << "RESULTADOS B&B: " << endl;
    cout << "Costo optimo: " << costo_final << endl;
    cout << "Camino optimo: ";
    for (int i = 0; i < mejor_camino.size(); ++i) {
        cout << mejor_camino[i] << (i == mejor_camino.size() - 1 ? "" : " -> ");
    }
    cout << "\nOperaciones basicas: " << op_basicas << endl;
    cout << "Tiempo: " << fixed << setprecision(6) << tiempo << " s" << endl;

    return 0;
}

//ULTIMA VERSION Y CAMBIO DE STRUCT A CLASS
//ULTIMA VERSION Y CAMBIO DE STRUCT A CLASS
//ULTIMA VERSION Y CAMBIO DE STRUCT A CLASS
/*
#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <limits>

using namespace std;

int N; // numero de nodos o ciudades
vector<vector<int>> C; // matriz de los costos de transporte
long long op_basicas = 0;

struct Nodo { // estructura de nodo para el branch and bound
    int lb;
    int costo;
    int actual;
    int nivel;
    vector<int> camino;
    vector<bool> visitado;

    bool operator>(const Nodo& otro) const { // para la cola de prioridad
        return lb > otro.lb; // el lb es la cota inferior
    }
};

int encontrar_limite_superior_inicial() { // funcion para encontrar una solucion inicial 
    int costo = 0;
    int actual = 0;
    vector<bool> visitado(N, false); // marca los nodos visitados
    visitado[0] = true; // empieza desde el nodo 0
    int visitadas = 1; // numero de nodos visitados, empieza en 1 por el nodo inicial

    while (visitadas < N) { // ciclo que visita todos los nodos 
        int mejor_siguiente = -1; // indice del siguiente nodo a visitar
        int min_costo = numeric_limits<int>::max(); 

        for (int j = 0; j < N; ++j) { // ciclo para encontrar el nodo no visitado con el costo minimo
            op_basicas++;
            if (!visitado[j] && C[actual][j] != 0 && C[actual][j] < min_costo) { // si no ha sido visitado y el costo es menor
                min_costo = C[actual][j]; // actualiza el costo minimo
                mejor_siguiente = j; // actualiza el siguiente nodo
            }
        }
        if (mejor_siguiente == -1) return numeric_limits<int>::max();

        costo += min_costo;
        actual = mejor_siguiente;
        visitado[actual] = true;
        visitadas++;
    }
    costo += C[actual][0];
    return costo;
}

int calcular_lower_bound_opt(const Nodo& nodo) { // funcion para calcular la cota inferior optimizada 
    op_basicas++;
    int lb = nodo.costo; // empieza con el costo actual del nodo
    
    for (int i = 0; i < N; ++i) { // ciclo para cada nodo
        if (!nodo.visitado[i]) {
            int min_costo = numeric_limits<int>::max();
            
            for (int j = 0; j < N; ++j) { // ciclo para encontrar el costo minimo de las aristas salientes
                op_basicas++;
                if (i != j && C[i][j] != 0 && C[i][j] < min_costo) {
                    min_costo = C[i][j];
                }
            }
            if (min_costo != numeric_limits<int>::max()) lb += min_costo; // suma el costo minimo encontrado
        }
    }
    
    if (nodo.nivel < N) {
        int min_costo_al_inicio = numeric_limits<int>::max();
        for (int j = 0; j < N; ++j) {
            op_basicas++;
            if (j == 0 || !nodo.visitado[j]) {
                 if (C[nodo.actual][j] != 0 && C[nodo.actual][j] < min_costo_al_inicio) {
                    min_costo_al_inicio = C[nodo.actual][j];
                }
            }
        }
        if (min_costo_al_inicio != numeric_limits<int>::max()) lb += min_costo_al_inicio;
    }
    return lb;
}

int branch_and_bound_tsp() { // funcion principal del branch and bound
    int costo_optimo = encontrar_limite_superior_inicial(); // encuentra una solucion inicial 
    vector<int> mejor_camino;
    priority_queue<Nodo, vector<Nodo>, greater<Nodo>> pq; //

    Nodo raiz = {0, 0, 0, 1, {0}}; // nodo raiz, hace el primer movimiento desde el nodo 0
    raiz.visitado.resize(N, false);
    raiz.visitado[0] = true;
    raiz.lb = calcular_lower_bound_opt(raiz); // calcula la cota inferior del nodo raiz
    
    pq.push(raiz); // inserta el nodo raiz en la cola de prioridad
    op_basicas++;

    while (!pq.empty()) { // ciclo principal del brach and bound
        op_basicas++;
        Nodo actual = pq.top(); // obtiene el nodo con la cota inferior mas baja
        pq.pop(); // lo elimina de la cola
        op_basicas++;

        if (actual.lb >= costo_optimo) continue; // poda si la cota inferior es mayor o igual al costo optimo encontrado

        if (actual.nivel == N) { // if si se ha visitado todos los nodos
            op_basicas++;
            int costo_vuelta = C[actual.actual][0]; // costo de volver al nodo inicial
            op_basicas++;

            if (costo_vuelta != 0) { // si no hay una arista de vuelta, no se considera esta solucion
                int costo_tour = actual.costo + costo_vuelta;
                op_basicas++;
                if (costo_tour < costo_optimo) { // si el costo del tour es mejor que el optimo encontrado
                    costo_optimo = costo_tour;
                    mejor_camino = actual.camino;
                    mejor_camino.push_back(0);
                    op_basicas++;
                }
            }
            continue;
        }
        for (int siguiente = 0; siguiente < N; ++siguiente) { // ciclo para generar los nodos hijos
            if (!actual.visitado[siguiente] && C[actual.actual][siguiente] != 0) { // si el nodo no ha sido visitado y hay una arista 
                op_basicas++;
                // datos para el nodo hijo
                Nodo hijo;
                hijo.nivel = actual.nivel + 1;
                hijo.camino = actual.camino;
                hijo.camino.push_back(siguiente);
                hijo.actual = siguiente;
                hijo.costo = actual.costo + C[actual.actual][siguiente];
                hijo.visitado = actual.visitado;
                hijo.visitado[siguiente] = true;
                op_basicas++;

                hijo.lb = calcular_lower_bound_opt(hijo);
                // si la cota inferior del hijo es mejor que el costo optimo, se agrega a la cola
                if (hijo.lb < costo_optimo) {
                    pq.push(hijo);
                    op_basicas++;
                }
            }
        }
    }

    cout << "Resultado de la ejecucion:" << endl;
    cout << "Costo optimo: " << costo_optimo << endl;
    cout << "Camino optimo: ";
    for (int i = 0; i < mejor_camino.size(); ++i) {
        cout << mejor_camino[i] << (i == mejor_camino.size() - 1 ? "" : " -> ");
    } 
    cout << endl;
    
    return costo_optimo;
}

// Función Principal MODIFICADA PARA REDIRECCIÓN
int main() {
    if (!(cin >> N)) {
        return 0;
    }

    C.resize(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            cin >> C[i][j];

    clock_t inicio_tiempo = clock();
    op_basicas = 0;
    
    int costo_optimo_final = branch_and_bound_tsp();
    
    clock_t fin_tiempo = clock();
    double tiempo_segundos = (double)(fin_tiempo - inicio_tiempo) / CLOCKS_PER_SEC;

    // Impresión de resultados
    cout << "Costo optimo: " << costo_optimo_final << endl;
    cout << "Numero de operaciones basicas: " << op_basicas << endl;
    cout << "Tiempo de ejecucion (segundos): " << fixed << setprecision(6) << tiempo_segundos << endl;
    return 0;
}
    */

// VERSION 1 DEL CODIGO DE BRANCH AND BOUND 
// VERSION 1 DEL CODIGO DE BRANCH AND BOUND 
// VERSION 1 DEL CODIGO DE BRANCH AND BOUND 
/*
#include <iostream> // entrada y salida de datos
#include <fstream> //manejo de archivos
#include <vector> //para uso de vectores dinamicos
#include <limits> // uso de limites numericos
#include <set> // uso para los datos repetidos

using namespace std;

void ramificacion(const vector<vector<int>>& matriz, int N){
    for(int i = 0; i < N ; i++){   
        for(int j = 0; j < N ; j++){ 
            int valor = matriz[i][j];
            cout << "[" << j << "]=" << valor << "  ";
            int nuevaLb = 0;

            for(int k = 0; k < N ; k++){
                if(k == i) continue; 
                int menor = INT_MAX;
                for(int l = 0; l < N ; l++){
                    if(l == j) continue; 
                    if(matriz[k][l] < menor){
                        menor = matriz[k][l];
                    }
                }
                cout << " " << menor;
                nuevaLb += menor;
            }
            cout << " suma total: " << nuevaLb + valor << endl; 
        }
        cout << " " << endl;
    }
}

int main() {
    // para abrir el archivo de entrada
    ifstream archivo("archivoInstancia.txt");
    if(!archivo.is_open()){
        cout << "No se pudo abrir el archivo" << endl;
        return 1;
    }

    int N; // el numero de nodos
    archivo >> N; // para leer el primer valor del archivo
    int lb = 0; // guarda la cota inferior

    //crea la matriz de adyacencia
    vector<vector<int>> matriz(N, vector<int>(N));

    //leer los datos del archivo
    for(int i = 0; i < N; i++){
        for(int j = 0; j < N; j++){ 
            archivo >> matriz[i][j];
        }
    }
    archivo.close();

    //calcular cota inferior inicial y calculo de factibilidad
    set<int> columnasUsadas;
    bool factible = true;

    for(int i = 0; i < N; i++){
        int numMenor = INT_MAX;
        int colMenor = -1;
        for(int j = 0; j < N; j++){
            if(matriz[i][j] < numMenor){
                numMenor = matriz[i][j];
                colMenor = j;
            }
        }
        cout << "Numero menor " << numMenor << endl;
        lb += numMenor;

        if(columnasUsadas.count(colMenor)){
            factible = false;
        }
        columnasUsadas.insert(colMenor);
    }
    cout << "cota inferior: " << lb << endl;
    cout << "factibilidad de la matriz: " << (factible  ? "TRUE" : "FALSE") << endl;

    if(factible){
        cout << "el nodo raiz es factible, fin" << endl;
    }else{
        ramificacion(matriz, N);
    }

    
    return 0;
}
*/

// version numero 2 del codigo 
// version numero 2 del codigo 
// version numero 2 del codigo 

/*
#include <iostream> // entrada y salida de datos
#include <fstream> // manejo de archivos
#include <vector>  // para uso de vectores dinámicos
#include <limits>  // uso de límites numéricos
#include <set>     // uso para los datos repetidos
#include <algorithm>
using namespace std;

struct Minimos {
    int menor;
    int segundo;
    int colMenor;
};

// Precalcular minimos por fila
vector<Minimos> precalcularMinimos(const vector<vector<int>>& matriz, int N) {
    vector<Minimos> info(N);
    for (int i = 0; i < N; i++) {
        int menor = INT_MAX, segundo = INT_MAX, colMenor = -1;
        for (int j = 0; j < N; j++) {
            if (matriz[i][j] < menor) {
                segundo = menor;
                menor = matriz[i][j];
                colMenor = j;
            } else if (matriz[i][j] < segundo) {
                segundo = matriz[i][j];
            }
        }
        info[i] = {menor, segundo, colMenor};
    }
    return info;
}

// optimizando con los valores minimos
void ramificacion(const vector<vector<int>>& matriz, int N, const vector<Minimos>& info) {
    for (int i = 0; i < N; i++) {   // recorrer filas
        cout << "Fila " << char('a' + i) << endl;
        for (int j = 0; j < N; j++) {  // recorrer columnas
            int valor = matriz[i][j];
            int nuevaLb = 0;

            // calcular minimos en las demas filas ignorando esta columna
            for (int k = 0; k < N; k++) {
                if (k == i) continue;
                int menor = (info[k].colMenor == j) ? info[k].segundo : info[k].menor;
                nuevaLb += menor;
                cout << " " << menor;
            }
            cout << "suma total: " << nuevaLb + valor << endl;
        }
        cout << " " << endl;
    }
}

int main() {
    // abrir archivo de entrada
    ifstream archivo("archivoInstancia.txt");
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo" << endl;
        return 1;
    }

    int N; // numero de nodos
    archivo >> N;
    int lb = 0; // guarda la cota inferior

    // crear matriz de adyacencia
    vector<vector<int>> matriz(N, vector<int>(N));

    // leer datos del archivo
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            archivo >> matriz[i][j];
        }
    }
    archivo.close();

    // calcular cota inferior inicial y factibilidad
    set<int> columnasUsadas;
    bool factible = true;

    for (int i = 0; i < N; i++) {
        int numMenor = INT_MAX;
        int colMenor = -1;
        for (int j = 0; j < N; j++) {
            if (matriz[i][j] < numMenor) {
                numMenor = matriz[i][j];
                colMenor = j;
            }
        }
        cout << "Numero menor fila " << char('a' + i) << " = " << numMenor << endl;
        lb += numMenor;

        if (columnasUsadas.count(colMenor)) {
            factible = false;
        }
        columnasUsadas.insert(colMenor);
    }

    cout << "cota inferior: " << lb << endl;
    cout << "factibilidad de la matriz: " << (factible ? "TRUE" : "FALSE") << endl;

    if (factible) {
        cout << "el nodo raiz es factible, fin" << endl;
    } else {
        // precalcular minimos y segundos minimos
        vector<Minimos> info = precalcularMinimos(matriz, N);
        ramificacion(matriz, N, info);
    }

    return 0;
}

*/