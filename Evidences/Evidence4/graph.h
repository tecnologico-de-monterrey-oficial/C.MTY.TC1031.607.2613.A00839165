#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <queue>
#include <stack>
#include <climits>
#include <iomanip>
#include "TablaEncadenamiento.h"
#include "Heap.h"

enum class MedioTransporte { TREN, CARRO };
enum class MetricaRuta { DISTANCIA, TIEMPO };

struct AristaEuropa {
    int destino;
    bool tieneTren;
    int tiempoTrenMin;
    int distTrenKm;
    bool tieneCarro;
    int tiempoCarroMin;
    int distCarroKm;
};

struct CiudadInfo {
    std::string nombreOriginal;
    std::string nombreNormalizado;
    int indice;
};

struct ResultadoDijkstra {
    bool alcanzable = false;
    std::vector<int> camino;
    int distanciaTotalKm = 0;
    int tiempoTotalMin = 0;
    int tramos = 0;
    int contPush = 0;
    int contPop = 0;
    int contPopDescartados = 0;
    int contRelajaciones = 0;
};

// Nodo para el Min-Heap de Dijkstra
struct EstadoDijkstra {
    int vertice;
    int costo;
    bool operator>(const EstadoDijkstra& otro) const {
        return costo > otro.costo;
    }
};

// Comparador alfabético de ciudades (normalizado, desempate por original)
struct ComparadorCiudad {
    bool operator()(const CiudadInfo& a, const CiudadInfo& b) const {
        if (a.nombreNormalizado != b.nombreNormalizado) {
            return a.nombreNormalizado < b.nombreNormalizado;
        }
        return a.nombreOriginal < b.nombreOriginal;
    }
};

class GraphEuropa {
private:
    std::vector<std::string> nombresOriginales;
    std::vector<std::string> nombresNormalizados;
    std::vector<std::vector<AristaEuropa>> adjList;
    TablaEncadenamiento tablaVertices;

    // Comparador de aristas por nombre normalizado del destino
    struct ComparadorArista {
        const std::vector<std::string>* norm;
        const std::vector<std::string>* orig;
        bool operator()(const AristaEuropa& a, const AristaEuropa& b) const {
            if ((*norm)[a.destino] != (*norm)[b.destino]) {
                return (*norm)[a.destino] < (*norm)[b.destino];
            }
            return (*orig)[a.destino] < (*orig)[b.destino];
        }
    };

public:
    GraphEuropa() : tablaVertices(11, hashPolinomial31) {}

    int buscarIndiceCiudad(const std::string& nombre) const {
        std::string norm = normalizarNombre(nombre);
        return tablaVertices.search(norm).first;
    }

    int agregarOConsultarCiudad(const std::string& nombreOriginal) {
        std::string norm = normalizarNombre(nombreOriginal);
        int idx = tablaVertices.search(norm).first;
        if (idx != -1) {
            return idx;
        }
        int nuevoIdx = static_cast<int>(nombresOriginales.size());
        nombresOriginales.push_back(nombreOriginal);
        nombresNormalizados.push_back(norm);
        adjList.push_back(std::vector<AristaEuropa>());
        tablaVertices.insert(norm, nuevoIdx);
        return nuevoIdx;
    }

    bool existeArista(int origenIdx, int destinoIdx) const {
        for (const auto& a : adjList[origenIdx]) {
            if (a.destino == destinoIdx) return true;
        }
        return false;
    }

    void agregarArista(int origenIdx, const AristaEuropa& arista) {
        adjList[origenIdx].push_back(arista);
    }

    int getNumCiudades() const {
        return static_cast<int>(nombresOriginales.size());
    }

    std::string getNombreOriginal(int idx) const {
        return nombresOriginales[idx];
    }

    std::string getNombreNormalizado(int idx) const {
        return nombresNormalizados[idx];
    }

    const TablaEncadenamiento& getTablaHash() const {
        return tablaVertices;
    }

    static std::string formatearTiempo(int minutosTotales) {
        int horas = minutosTotales / 60;
        int mins = minutosTotales % 60;
        std::string hStr = std::to_string(horas);
        std::string mStr = (mins < 10 ? "0" : "") + std::to_string(mins);
        return hStr + ":" + mStr;
    }

    // Devuelve todas las ciudades ordenadas alfabéticamente usando heapSort
    std::vector<CiudadInfo> obtenerCiudadesOrdenadas(long long* comparaciones = nullptr) const {
        std::vector<CiudadInfo> lista;
        lista.reserve(nombresOriginales.size());
        for (int i = 0; i < static_cast<int>(nombresOriginales.size()); ++i) {
            lista.push_back({nombresOriginales[i], nombresNormalizados[i], i});
        }
        return heapSort<CiudadInfo, ComparadorCiudad>(lista, comparaciones);
    }

    // Devuelve los vecinos de un vértice ordenados alfabéticamente
    std::vector<AristaEuropa> obtenerVecinosOrdenados(int u) const {
        ComparadorArista comp{&nombresNormalizados, &nombresOriginales};
        return heapSort<AristaEuropa, ComparadorArista>(adjList[u], nullptr, nullptr, comp);
    }

    // Opción 2: Imprime lista de adyacencias y genera output602-2.out
    void imprimirListaAdyacencias(const std::string& archivoSalida) const {
        std::ofstream out(archivoSalida);
        std::vector<CiudadInfo> ciudades = obtenerCiudadesOrdenadas();

        for (const auto& c : ciudades) {
            std::vector<AristaEuropa> vecinos = obtenerVecinosOrdenados(c.indice);
            std::string linea = c.nombreOriginal + " -> ";
            if (vecinos.empty()) {
                linea += "(sin salidas)";
            } else {
                for (size_t j = 0; j < vecinos.size(); ++j) {
                    const auto& a = vecinos[j];
                    linea += nombresOriginales[a.destino] + " (tren ";
                    if (a.tieneTren) {
                        linea += formatearTiempo(a.tiempoTrenMin) + " " + std::to_string(a.distTrenKm) + " km";
                    } else {
                        linea += "-";
                    }
                    linea += " | carro ";
                    if (a.tieneCarro) {
                        linea += formatearTiempo(a.tiempoCarroMin) + " " + std::to_string(a.distCarroKm) + " km";
                    } else {
                        linea += "-";
                    }
                    linea += ")";
                    if (j + 1 < vecinos.size()) linea += ", ";
                }
            }
            std::cout << linea << "\n";
            if (out.is_open()) out << linea << "\n";
        }
        if (out.is_open()) out.close();
    }

    // Opción 3: BFS y DFS desde ciudad de inicio
    void ejecutarRecorridos(int inicioIdx, const std::string& archivoBFS, const std::string& archivoDFS) const {
        int n = getNumCiudades();
        std::vector<CiudadInfo> todasOrdenadas = obtenerCiudadesOrdenadas();

        // --- BFS ---
        std::vector<bool> visitadoBFS(n, false);
        std::vector<int> nivel(n, -1);
        std::vector<int> ordenBFS;
        std::queue<int> q;

        visitadoBFS[inicioIdx] = true;
        nivel[inicioIdx] = 0;
        q.push(inicioIdx);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            ordenBFS.push_back(u);

            std::vector<AristaEuropa> vecinos = obtenerVecinosOrdenados(u);
            for (const auto& a : vecinos) {
                if ((a.tieneTren || a.tieneCarro) && !visitadoBFS[a.destino]) {
                    visitadoBFS[a.destino] = true;
                    nivel[a.destino] = nivel[u] + 1;
                    q.push(a.destino);
                }
            }
        }

        std::cout << "\n--- BFS desde " << nombresOriginales[inicioIdx] << " ---\n";
        std::ofstream outBFS(archivoBFS);
        for (int u : ordenBFS) {
            std::cout << "Nivel " << nivel[u] << ": " << nombresOriginales[u] << "\n";
            if (outBFS.is_open()) outBFS << nombresOriginales[u] << "\n";
        }

        std::string noAlcanzablesBFS;
        for (const auto& c : todasOrdenadas) {
            if (!visitadoBFS[c.indice]) {
                if (!noAlcanzablesBFS.empty()) noAlcanzablesBFS += ", ";
                noAlcanzablesBFS += c.nombreOriginal;
            }
        }
        if (noAlcanzablesBFS.empty()) noAlcanzablesBFS = "-";
        std::cout << "No alcanzables: " << noAlcanzablesBFS << "\n";
        if (outBFS.is_open()) {
            outBFS << "No alcanzables: " << noAlcanzablesBFS << "\n";
            outBFS.close();
        }

        // --- DFS (Preorden iterativo con pila en orden inverso) ---
        std::vector<bool> visitadoDFS(n, false);
        std::vector<int> ordenDFS;
        std::stack<int> s;
        s.push(inicioIdx);

        while (!s.empty()) {
            int u = s.top();
            s.pop();

            if (!visitadoDFS[u]) {
                visitadoDFS[u] = true;
                ordenDFS.push_back(u);

                std::vector<AristaEuropa> vecinos = obtenerVecinosOrdenados(u);
                for (int i = static_cast<int>(vecinos.size()) - 1; i >= 0; --i) {
                    const auto& a = vecinos[i];
                    if ((a.tieneTren || a.tieneCarro) && !visitadoDFS[a.destino]) {
                        s.push(a.destino);
                    }
                }
            }
        }

        std::cout << "\n--- DFS (Preorden) desde " << nombresOriginales[inicioIdx] << " ---\n";
        std::ofstream outDFS(archivoDFS);
        for (size_t i = 0; i < ordenDFS.size(); ++i) {
            int u = ordenDFS[i];
            std::cout << (i + 1) << ". " << nombresOriginales[u] << "\n";
            if (outDFS.is_open()) outDFS << nombresOriginales[u] << "\n";
        }

        std::string noAlcanzablesDFS;
        for (const auto& c : todasOrdenadas) {
            if (!visitadoDFS[c.indice]) {
                if (!noAlcanzablesDFS.empty()) noAlcanzablesDFS += ", ";
                noAlcanzablesDFS += c.nombreOriginal;
            }
        }
        if (noAlcanzablesDFS.empty()) noAlcanzablesDFS = "-";
        std::cout << "No alcanzables: " << noAlcanzablesDFS << "\n";
        if (outDFS.is_open()) {
            outDFS << "No alcanzables: " << noAlcanzablesDFS << "\n";
            outDFS.close();
        }
    }

    // Opción 4: Dijkstra con Min-Heap propio y eliminación perezosa
    ResultadoDijkstra dijkstra(int origenIdx, int destinoIdx, MedioTransporte medio, MetricaRuta metrica) const {
        int n = getNumCiudades();
        std::vector<int> dist(n, INT_MAX);
        std::vector<int> padre(n, -1);
        ResultadoDijkstra res;

        // std::greater<EstadoDijkstra> convierte Heap en un Min-Heap
        Heap<EstadoDijkstra, std::greater<EstadoDijkstra>> minHeap;

        dist[origenIdx] = 0;
        minHeap.push({origenIdx, 0});
        res.contPush++;

        while (!minHeap.empty()) {
            EstadoDijkstra actual = minHeap.pop();
            res.contPop++;

            int u = actual.vertice;
            int d = actual.costo;

            // Eliminación perezosa: si es una entrada obsoleta, se descarta
            if (d > dist[u]) {
                res.contPopDescartados++;
                continue;
            }

            if (u == destinoIdx) {
                break; // Ya encontramos el costo óptimo al destino
            }

            for (const auto& arista : adjList[u]) {
                bool disponible = (medio == MedioTransporte::TREN) ? arista.tieneTren : arista.tieneCarro;
                if (!disponible) continue;

                int peso = 0;
                if (medio == MedioTransporte::TREN) {
                    peso = (metrica == MetricaRuta::DISTANCIA) ? arista.distTrenKm : arista.tiempoTrenMin;
                } else {
                    peso = (metrica == MetricaRuta::DISTANCIA) ? arista.distCarroKm : arista.tiempoCarroMin;
                }

                int v = arista.destino;
                if (dist[u] != INT_MAX && dist[u] + peso < dist[v]) {
                    dist[v] = dist[u] + peso;
                    padre[v] = u;
                    minHeap.push({v, dist[v]});
                    res.contPush++;
                    res.contRelajaciones++;
                }
            }
        }

        if (dist[destinoIdx] == INT_MAX) {
            res.alcanzable = false;
            return res;
        }

        res.alcanzable = true;
        // Reconstruir camino desde destino hasta origen
        std::vector<int> caminoInverso;
        for (int curr = destinoIdx; curr != -1; curr = padre[curr]) {
            caminoInverso.push_back(curr);
        }
        for (int i = static_cast<int>(caminoInverso.size()) - 1; i >= 0; --i) {
            res.camino.push_back(caminoInverso[i]);
        }

        res.tramos = static_cast<int>(res.camino.size()) - 1;

        // Calcular tanto distancia total como tiempo total del camino encontrado
        for (size_t i = 0; i + 1 < res.camino.size(); ++i) {
            int u = res.camino[i];
            int v = res.camino[i + 1];
            for (const auto& arista : adjList[u]) {
                if (arista.destino == v) {
                    if (medio == MedioTransporte::TREN) {
                        res.distanciaTotalKm += arista.distTrenKm;
                        res.tiempoTotalMin += arista.tiempoTrenMin;
                    } else {
                        res.distanciaTotalKm += arista.distCarroKm;
                        res.tiempoTotalMin += arista.tiempoCarroMin;
                    }
                    break;
                }
            }
        }

        return res;
    }
};

#endif // GRAPH_H