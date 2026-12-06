#ifndef CSV_LOADER_H
#define CSV_LOADER_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cctype>
#include "Graph.h"

struct Ruta {
    std::string ciudadA;
    std::string ciudadB;
    bool tieneTren;
    int tiempoTrenMin;
    int distTrenKm;
    bool tieneCarro;
    int tiempoCarroMin;
    int distCarroKm;
};

struct ResumenCarga {
    int renglonesLeidos = 0;
    int renglonesValidos = 0;
    int renglonesDescartados = 0;
};

inline std::string limpiarEspacios(const std::string& s) {
    size_t inicio = 0;
    while (inicio < s.size() && (s[inicio] == ' ' || s[inicio] == '\t' || s[inicio] == '\r' || s[inicio] == '\n')) {
        inicio++;
    }
    if (inicio == s.size()) return "";
    size_t fin = s.size() - 1;
    while (fin > inicio && (s[fin] == ' ' || s[fin] == '\t' || s[fin] == '\r' || s[fin] == '\n')) {
        fin--;
    }
    return s.substr(inicio, fin - inicio + 1);
}

inline std::vector<std::string> dividirCSV(const std::string& linea) {
    std::vector<std::string> campos;
    std::string actual;
    for (char c : linea) {
        if (c == ',') {
            campos.push_back(limpiarEspacios(actual));
            actual.clear();
        } else {
            actual.push_back(c);
        }
    }
    campos.push_back(limpiarEspacios(actual));
    return campos;
}

// Valida formato h:mm con minutos entre 00 y 59. Devuelve minutos totales o -1 si es inválido.
inline int parsearTiempoMinutos(const std::string& str) {
    size_t posDosPuntos = str.find(':');
    if (posDosPuntos == std::string::npos || posDosPuntos == 0) return -1;
    if (str.find(':', posDosPuntos + 1) != std::string::npos) return -1;

    std::string horasStr = str.substr(0, posDosPuntos);
    std::string minsStr = str.substr(posDosPuntos + 1);

    if (minsStr.size() != 2) return -1;
    for (char c : horasStr) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return -1;
    }
    for (char c : minsStr) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return -1;
    }

    int horas = 0;
    int mins = 0;
    try {
        horas = std::stoi(horasStr);
        mins = std::stoi(minsStr);
    } catch (...) {
        return -1;
    }

    if (horas < 0 || mins < 0 || mins > 59) return -1;
    return horas * 60 + mins;
}

// Valida entero positivo (> 0). Devuelve el entero o -1 si es inválido.
inline int parsearEnteroPositivo(const std::string& str) {
    if (str.empty()) return -1;
    for (char c : str) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return -1;
    }
    try {
        int val = std::stoi(str);
        return (val > 0) ? val : -1;
    } catch (...) {
        return -1;
    }
}

inline ResumenCarga cargarCSV(const std::string& nombreArchivo, GraphEuropa& grafo, std::vector<Ruta>& rutasValidas) {
    ResumenCarga resumen;
    std::ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo " << nombreArchivo << "\n";
        return resumen;
    }

    std::string linea;
    int numLinea = 0;

    // Leer encabezado (línea 1)
    if (std::getline(archivo, linea)) {
        numLinea++;
        // Eliminar BOM UTF-8 si existe
        if (linea.size() >= 3 &&
            static_cast<unsigned char>(linea[0]) == 0xEF &&
            static_cast<unsigned char>(linea[1]) == 0xBB &&
            static_cast<unsigned char>(linea[2]) == 0xBF) {
            linea = linea.substr(3);
        }
    }

    std::cout << "=== REPORTE DE VALIDACION DE " << nombreArchivo << " ===\n";

    while (std::getline(archivo, linea)) {
        numLinea++;
        if (limpiarEspacios(linea).empty()) continue;
        resumen.renglonesLeidos++;

        std::vector<std::string> campos = dividirCSV(linea);

        // Regla 1: Debe tener exactamente 6 campos
        if (campos.size() != 6) {
            std::cout << "Linea " << numLinea << " descartada: no tiene exactamente 6 campos (tiene " << campos.size() << ").\n";
            resumen.renglonesDescartados++;
            continue;
        }

        std::string ciudadA = campos[0];
        std::string ciudadB = campos[1];
        std::string tTrenStr = campos[2];
        std::string dTrenStr = campos[3];
        std::string tCarroStr = campos[4];
        std::string dCarroStr = campos[5];

        // Regla 2: Origen o destino vacíos o iguales
        if (ciudadA.empty() || ciudadB.empty()) {
            std::cout << "Linea " << numLinea << " descartada: ciudad de origen o destino vacia.\n";
            resumen.renglonesDescartados++;
            continue;
        }
        if (normalizarNombre(ciudadA) == normalizarNombre(ciudadB)) {
            std::cout << "Linea " << numLinea << " descartada: origen y destino son la misma ciudad (" << ciudadA << ").\n";
            resumen.renglonesDescartados++;
            continue;
        }

        // Regla 4: Ambos medios vacíos
        bool trenVacio = tTrenStr.empty() && dTrenStr.empty();
        bool carroVacio = tCarroStr.empty() && dCarroStr.empty();
        if (trenVacio && carroVacio) {
            std::cout << "Linea " << numLinea << " descartada: vienen vacios los datos de tren y de carro (" << ciudadA << " -> " << ciudadB << ").\n";
            resumen.renglonesDescartados++;
            continue;
        }

        // Regla 3: Validar formato de tiempo y distancia cuando el medio existe
        bool tieneTren = false;
        int tiempoTren = 0;
        int distTren = 0;
        if (!trenVacio) {
            if (tTrenStr.empty() || dTrenStr.empty()) {
                std::cout << "Linea " << numLinea << " descartada: datos de tren incompletos (" << ciudadA << " -> " << ciudadB << ").\n";
                resumen.renglonesDescartados++;
                continue;
            }
            tiempoTren = parsearTiempoMinutos(tTrenStr);
            distTren = parsearEnteroPositivo(dTrenStr);
            if (tiempoTren == -1 || distTren == -1) {
                std::cout << "Linea " << numLinea << " descartada: formato invalido en tiempo/distancia de tren (" << tTrenStr << ", " << dTrenStr << ").\n";
                resumen.renglonesDescartados++;
                continue;
            }
            tieneTren = true;
        }

        bool tieneCarro = false;
        int tiempoCarro = 0;
        int distCarro = 0;
        if (!carroVacio) {
            if (tCarroStr.empty() || dCarroStr.empty()) {
                std::cout << "Linea " << numLinea << " descartada: datos de carro incompletos (" << ciudadA << " -> " << ciudadB << ").\n";
                resumen.renglonesDescartados++;
                continue;
            }
            tiempoCarro = parsearTiempoMinutos(tCarroStr);
            distCarro = parsearEnteroPositivo(dCarroStr);
            if (tiempoCarro == -1 || distCarro == -1) {
                std::cout << "Linea " << numLinea << " descartada: formato invalido en tiempo/distancia de carro (" << tCarroStr << ", " << dCarroStr << ").\n";
                resumen.renglonesDescartados++;
                continue;
            }
            tieneCarro = true;
        }

        // Regla 5: Conexión origen -> destino repetida
        int idxA = grafo.buscarIndiceCiudad(ciudadA);
        int idxB = grafo.buscarIndiceCiudad(ciudadB);
        if (idxA != -1 && idxB != -1 && grafo.existeArista(idxA, idxB)) {
            std::cout << "Linea " << numLinea << " descartada: conexion repetida " << ciudadA << " -> " << ciudadB << ".\n";
            resumen.renglonesDescartados++;
            continue;
        }

        // Renglón válido: insertar ciudades en tabla hash/grafo y agregar arista
        idxA = grafo.agregarOConsultarCiudad(ciudadA);
        idxB = grafo.agregarOConsultarCiudad(ciudadB);

        AristaEuropa arista{idxB, tieneTren, tiempoTren, distTren, tieneCarro, tiempoCarro, distCarro};
        grafo.agregarArista(idxA, arista);

        rutasValidas.push_back({ciudadA, ciudadB, tieneTren, tiempoTren, distTren, tieneCarro, tiempoCarro, distCarro});
        resumen.renglonesValidos++;
    }

    archivo.close();

    std::cout << "\nRESUMEN DE CARGA\n";
    std::cout << "Renglones leidos (sin encabezado): " << resumen.renglonesLeidos << "\n";
    std::cout << "Renglones validos: " << resumen.renglonesValidos << "\n";
    std::cout << "Renglones descartados: " << resumen.renglonesDescartados << "\n";
    std::cout << "Numero de ciudades en el grafo: " << grafo.getNumCiudades() << "\n";
    std::cout << "Estadisticas Tabla Hash: ";
    grafo.getTablaHash().imprimirEstadisticas(std::cout);

    return resumen;
}

#endif // CSV_LOADER_H