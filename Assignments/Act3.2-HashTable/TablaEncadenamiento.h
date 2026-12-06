#ifndef TABLA_ENCADENAMIENTO_H
#define TABLA_ENCADENAMIENTO_H

#include <vector>
#include <list>
#include <string>
#include <ostream>
#include <iomanip>
#include <tuple>
#include <utility>
#include <algorithm>
#include "hashfunction.h"

class TablaEncadenamiento {
private:
    int m;
    int n;
    std::vector<std::list<std::string>> tabla;
    int (*hashFunc)(const std::string&, int);

public:
    TablaEncadenamiento(int tam, int (*func)(const std::string&, int) = hashOriginal)
        : m(tam), n(0), tabla(tam), hashFunc(func) {}

    // Retorna: {insertado?, casilla, comparaciones}
    std::tuple<bool, int, int> insertar(const std::string& mat) {
        int idx = hashFunc(mat, m);
        int comp = 0;
        for (const std::string& s : tabla[idx]) {
            comp++;
            if (s == mat) {
                return {false, idx, comp}; // Rechaza repetidas
            }
        }
        tabla[idx].push_back(mat);
        n++;
        return {true, idx, comp};
    }

    // Retorna: {encontrado?, comparaciones}
    std::pair<bool, int> buscar(const std::string& mat) const {
        int idx = hashFunc(mat, m);
        int comp = 0;
        for (const std::string& s : tabla[idx]) {
            comp++;
            if (s == mat) {
                return {true, comp};
            }
        }
        return {false, comp};
    }

    bool eliminar(const std::string& mat) {
        int idx = hashFunc(mat, m);
        for (auto it = tabla[idx].begin(); it != tabla[idx].end(); ++it) {
            if (*it == mat) {
                tabla[idx].erase(it);
                n--;
                return true;
            }
        }
        return false;
    }

    void rehash(int nuevoM) {
        std::vector<std::list<std::string>> vieja = tabla;
        m = nuevoM;
        n = 0;
        tabla.clear();
        tabla.resize(m);

        for (int i = 0; i < static_cast<int>(vieja.size()); ++i) {
            for (const std::string& mat : vieja[i]) {
                insertar(mat);
            }
        }
    }

    void imprimir(std::ostream& out) const {
        for (int i = 0; i < m; ++i) {
            out << "[" << i << "] ";
            if (tabla[i].empty()) {
                out << "-";
            } else {
                bool primero = true;
                for (const std::string& s : tabla[i]) {
                    if (!primero) out << " -> ";
                    out << s;
                    primero = false;
                }
            }
            out << "\n";
        }
    }

    void imprimirEstadisticas(std::ostream& out) const {
        int vacias = 0;
        int colisiones = 0;
        int listaMasLarga = 0;
        long long totalComparaciones = 0;

        for (int i = 0; i < m; ++i) {
            int tam = static_cast<int>(tabla[i].size());
            if (tam == 0) {
                vacias++;
            } else {
                if (tam > 1) colisiones += (tam - 1);
                if (tam > listaMasLarga) listaMasLarga = tam;
                totalComparaciones += static_cast<long long>(tam) * (tam + 1) / 2;
            }
        }

        double alpha = static_cast<double>(n) / m;
        double promComp = (n > 0) ? static_cast<double>(totalComparaciones) / n : 0.0;

        out << "Estadisticas Encadenamiento\n";
        out << "n = " << n << ", m = " << m << ", alpha = " << std::fixed << std::setprecision(4) << alpha << "\n";
        out << "Casillas vacias: " << vacias << "\n";
        out << "Colisiones acumuladas: " << colisiones << "\n";
        out << "Lista mas larga: " << listaMasLarga << "\n";
        out << "Promedio comparaciones (busqueda exitosa): " << std::fixed << std::setprecision(4) << promComp << "\n\n";
    }

    int getVacias() const {
        int v = 0;
        for (const auto& l : tabla) {
            if (l.empty()) v++;
        }
        return v;
    }

    int getListaMasLarga() const {
        int maxL = 0;
        for (const auto& l : tabla) {
            maxL = std::max(maxL, static_cast<int>(l.size()));
        }
        return maxL;
    }
};

#endif // TABLA_ENCADENAMIENTO_H