#ifndef TABLA_SONDEO_LINEAL_H
#define TABLA_SONDEO_LINEAL_H

#include <vector>
#include <string>
#include <ostream>
#include <iomanip>
#include <tuple>
#include <utility>
#include <algorithm>
#include "hashfunction.h"

enum Estado { VACIA, OCUPADA, BORRADA };

struct Casilla {
    std::string matricula;
    Estado estado = VACIA;
};

class TablaSondeoLineal {
private:
    int m;
    int n;
    std::vector<Casilla> tabla;
    int (*hashFunc)(const std::string&, int);

public:
    TablaSondeoLineal(int tam, int (*func)(const std::string&, int) = hashOriginal)
        : m(tam), n(0), tabla(tam), hashFunc(func) {}

    // Retorna: {insertado?, casilla_final, sondeos}
    std::tuple<bool, int, int> insertar(const std::string& mat) {
        if (n >= m) return {false, -1, 0};

        int h = hashFunc(mat, m);
        int sondeos = 0;
        int primeraBorrada = -1;

        for (int i = 0; i < m; ++i) {
            int idx = (h + i) % m;
            sondeos++;

            if (tabla[idx].estado == OCUPADA) {
                if (tabla[idx].matricula == mat) {
                    return {false, idx, sondeos}; // Ya existe
                }
            } else if (tabla[idx].estado == BORRADA) {
                if (primeraBorrada == -1) {
                    primeraBorrada = idx; // Guarda la primera lápida, pero sigue buscando
                }
            } else if (tabla[idx].estado == VACIA) {
                int destino = (primeraBorrada != -1) ? primeraBorrada : idx;
                tabla[destino].matricula = mat;
                tabla[destino].estado = OCUPADA;
                n++;
                return {true, destino, sondeos};
            }
        }

        if (primeraBorrada != -1) {
            tabla[primeraBorrada].matricula = mat;
            tabla[primeraBorrada].estado = OCUPADA;
            n++;
            return {true, primeraBorrada, sondeos};
        }

        return {false, -1, sondeos};
    }

    // Retorna: {casilla (-1 si no está), sondeos}
    std::pair<int, int> buscar(const std::string& mat) const {
        int h = hashFunc(mat, m);
        int sondeos = 0;

        for (int i = 0; i < m; ++i) {
            int idx = (h + i) % m;
            sondeos++;

            if (tabla[idx].estado == VACIA) {
                return {-1, sondeos};
            }
            if (tabla[idx].estado == OCUPADA && tabla[idx].matricula == mat) {
                return {idx, sondeos};
            }
        }
        return {-1, sondeos};
    }

    bool eliminar(const std::string& mat, bool sinLapidas = false) {
        auto [idx, sondeos] = buscar(mat);
        if (idx != -1) {
            tabla[idx].matricula = "";
            tabla[idx].estado = sinLapidas ? VACIA : BORRADA;
            n--;
            return true;
        }
        return false;
    }

    void rehash(int nuevoM) {
        std::vector<Casilla> vieja = tabla;
        m = nuevoM;
        n = 0;
        tabla.clear();
        tabla.resize(m);

        for (int i = 0; i < static_cast<int>(vieja.size()); ++i) {
            if (vieja[i].estado == OCUPADA) {
                insertar(vieja[i].matricula);
            }
        }
    }

    void imprimir(std::ostream& out) const {
        for (int i = 0; i < m; ++i) {
            out << "[" << i << "] ";
            if (tabla[i].estado == VACIA) {
                out << "VACIA";
            } else if (tabla[i].estado == BORRADA) {
                out << "BORRADA";
            } else {
                int hOrig = hashFunc(tabla[i].matricula, m);
                out << tabla[i].matricula << " (h=" << hOrig << ")";
            }
            out << "\n";
        }
    }

    void imprimirEstadisticas(std::ostream& out) const {
        int vacias = 0;
        int borradas = 0;
        int colisiones = 0;
        long long totalSondeos = 0;

        for (int i = 0; i < m; ++i) {
            if (tabla[i].estado == VACIA) {
                vacias++;
            } else if (tabla[i].estado == BORRADA) {
                borradas++;
            } else {
                int hOrig = hashFunc(tabla[i].matricula, m);
                if (hOrig != i) colisiones++;
                auto [pos, sondeos] = buscar(tabla[i].matricula);
                totalSondeos += sondeos;
            }
        }

        int maxBloque = getBloqueMasLargo();
        double alpha = static_cast<double>(n) / m;
        double promSondeos = (n > 0) ? static_cast<double>(totalSondeos) / n : 0.0;

        out << "Estadisticas Sondeo Lineal\n";
        out << "n = " << n << ", m = " << m << ", alpha = " << std::fixed << std::setprecision(4) << alpha << "\n";
        out << "Casillas vacias: " << vacias << "\n";
        out << "Casillas BORRADAS: " << borradas << "\n";
        out << "Elementos fuera de su hash original (colisiones): " << colisiones << "\n";
        out << "Bloque ocupado/borrado mas largo: " << maxBloque << "\n";
        out << "Promedio sondeos (busqueda exitosa): " << std::fixed << std::setprecision(4) << promSondeos << "\n\n";
    }

    int getVacias() const {
        int v = 0;
        for (const auto& c : tabla) {
            if (c.estado == VACIA) v++;
        }
        return v;
    }

    int getBloqueMasLargo() const {
        int maxBloque = 0;
        for (int i = 0; i < m; ++i) {
            if (tabla[i].estado != VACIA) {
                int len = 0;
                for (int j = 0; j < m; ++j) {
                    if (tabla[(i + j) % m].estado != VACIA) len++;
                    else break;
                }
                maxBloque = std::max(maxBloque, len);
            }
        }
        return maxBloque;
    }
};

#endif // TABLA_SONDEO_LINEAL_H