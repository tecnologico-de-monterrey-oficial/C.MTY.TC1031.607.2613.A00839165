#ifndef TABLA_ENCADENAMIENTO_H
#define TABLA_ENCADENAMIENTO_H

#include <vector>
#include <list>
#include <string>
#include <ostream>
#include <iomanip>
#include <utility>
#include "hashfunction.h"

struct EntradaHash {
    std::string claveNormalizada;
    int indiceVertice;
};

class TablaEncadenamiento {
private:
    int m;
    int n;
    int numRehashes;
    std::vector<std::list<EntradaHash>> tabla;
    int (*hashFunc)(const std::string&, int);

    bool esPrimo(int num) const {
        if (num <= 1) return false;
        if (num <= 3) return true;
        if (num % 2 == 0 || num % 3 == 0) return false;
        for (int i = 5; i * i <= num; i += 6) {
            if (num % i == 0 || num % (i + 2) == 0) return false;
        }
        return true;
    }

    int siguientePrimo(int inicio) const {
        int candidato = inicio;
        while (!esPrimo(candidato)) {
            candidato++;
        }
        return candidato;
    }

    void rehash() {
        int nuevoM = siguientePrimo(2 * m);
        std::vector<std::list<EntradaHash>> vieja = tabla;
        
        m = nuevoM;
        tabla.clear();
        tabla.resize(m);
        numRehashes++;

        for (const auto& lista : vieja) {
            for (const auto& entrada : lista) {
                int idx = hashFunc(entrada.claveNormalizada, m);
                tabla[idx].push_back(entrada);
            }
        }
    }

public:
    TablaEncadenamiento(int tamInicial = 11, int (*func)(const std::string&, int) = hashPolinomial31)
        : m(tamInicial), n(0), numRehashes(0), tabla(tamInicial), hashFunc(func) {}

    // Inserta {claveNormalizada, indiceVertice}. Retorna true si se insertó, false si ya existía.
    bool insert(const std::string& claveNorm, int indiceVertice) {
        int idx = hashFunc(claveNorm, m);
        for (const auto& entrada : tabla[idx]) {
            if (entrada.claveNormalizada == claveNorm) {
                return false; // Ya existe
            }
        }

        tabla[idx].push_back({claveNorm, indiceVertice});
        n++;

        if (static_cast<double>(n) / m > 0.75) {
            rehash();
        }
        return true;
    }

    // Retorna {indiceVertice (-1 si no existe), comparaciones}
    std::pair<int, int> search(const std::string& claveNorm) const {
        int idx = hashFunc(claveNorm, m);
        int comp = 0;
        for (const auto& entrada : tabla[idx]) {
            comp++;
            if (entrada.claveNormalizada == claveNorm) {
                return {entrada.indiceVertice, comp};
            }
        }
        return {-1, comp};
    }

    int getM() const { return m; }
    int getN() const { return n; }
    int getNumRehashes() const { return numRehashes; }
    double getAlpha() const { return m > 0 ? static_cast<double>(n) / m : 0.0; }

    int getVacias() const {
        int vacias = 0;
        for (const auto& lista : tabla) {
            if (lista.empty()) vacias++;
        }
        return vacias;
    }

    int getListaMasLarga() const {
        int maxL = 0;
        for (const auto& lista : tabla) {
            int tam = static_cast<int>(lista.size());
            if (tam > maxL) maxL = tam;
        }
        return maxL;
    }

    double getPromedioComparaciones() const {
        if (n == 0) return 0.0;
        long long totalComp = 0;
        for (const auto& lista : tabla) {
            long long tam = static_cast<long long>(lista.size());
            totalComp += tam * (tam + 1) / 2;
        }
        return static_cast<double>(totalComp) / n;
    }

    void imprimirEstadisticas(std::ostream& out) const {
        out << "m = " << m 
            << " | n = " << n 
            << " | alpha = " << std::fixed << std::setprecision(4) << getAlpha()
            << " | Casillas vacias = " << getVacias()
            << " | Lista mas larga = " << getListaMasLarga()
            << " | Rehashes = " << numRehashes << "\n";
    }
};

#endif // TABLA_ENCADENAMIENTO_H