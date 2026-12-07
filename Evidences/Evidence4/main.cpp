#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include "CsvLoader.h"

int leerEnteroSeguro(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string linea;
        if (!std::getline(std::cin, linea)) return -1;
        linea = limpiarEspacios(linea);
        if (linea.empty()) {
            std::cout << "Entrada vacia. Por favor ingresa un numero valido.\n";
            continue;
        }
        bool valido = true;
        for (size_t i = 0; i < linea.size(); ++i) {
            if (i == 0 && linea[i] == '-') continue;
            if (!std::isdigit(static_cast<unsigned char>(linea[i]))) {
                valido = false;
                break;
            }
        }
        if (!valido) {
            std::cout << "Entrada invalida. Ingresa un numero entero.\n";
            continue;
        }
        try {
            return std::stoi(linea);
        } catch (...) {
            std::cout << "Numero fuera de rango. Intenta de nuevo.\n";
        }
    }
}

std::string leerLineaNoVacia(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string linea;
        if (!std::getline(std::cin, linea)) return "";
        linea = limpiarEspacios(linea);
        if (!linea.empty()) return linea;
        std::cout << "El texto no puede estar vacio. Intenta de nuevo.\n";
    }
}

void opcion1CiudadesOrdenadas(const GraphEuropa& grafo) {
    std::cout << "\nOPCION 1: CIUDADES EN ORDEN ALFABETICO \n";
    std::string pred = leerLineaNoVacia("Prediccion: En que posicion aproximada quedaran Malaga y Ostersund, y que pasaria si compararas los string sin normalizar? ");
    std::cout << "Tu prediccion registrada: \"" << pred << "\"\n\n";

    long long comparaciones = 0;
    std::vector<CiudadInfo> ordenadas = grafo.obtenerCiudadesOrdenadas(&comparaciones);

    std::ofstream out("output602-1.out");
    int posMalaga = -1;
    int posOstersund = -1;

    for (size_t i = 0; i < ordenadas.size(); ++i) {
        std::cout << (i + 1) << ". " << ordenadas[i].nombreOriginal << "\n";
        if (out.is_open()) out << ordenadas[i].nombreOriginal << "\n";
        if (ordenadas[i].nombreNormalizado == "malaga") posMalaga = static_cast<int>(i + 1);
        if (ordenadas[i].nombreNormalizado == "ostersund") posOstersund = static_cast<int>(i + 1);
    }
    if (out.is_open()) out.close();

    std::cout << "\nAlgoritmo utilizado: Heap Sort (usando Heap propio)\n";
    std::cout << "Total de ciudades: " << ordenadas.size() << "\n";
    std::cout << "Numero de comparaciones: " << comparaciones << "\n";
    if (posMalaga != -1) std::cout << "Posicion real de Malaga: " << posMalaga << "\n";
    if (posOstersund != -1) std::cout << "Posicion real de Ostersund: " << posOstersund << "\n";
    std::cout << "Archivo generado: output602-1.out\n";
}

void opcion2ListaAdyacencias(const GraphEuropa& grafo) {
    std::cout << "\nOPCION 2: LISTA DE ADYACENCIAS\n";
    grafo.imprimirListaAdyacencias("output602-2.out");
    std::cout << "\nArchivo generado: output602-2.out\n";
    std::cout << "Estadisticas finales de la Tabla Hash:\n";
    grafo.getTablaHash().imprimirEstadisticas(std::cout);
}

void opcion3Recorridos(const GraphEuropa& grafo) {
    std::cout << "\nOPCION 3: RECORRIDOS DEL GRAFO (BFS Y DFS)\n";
    int idxInicio = -1;
    while (idxInicio == -1) {
        std::string ciudad = leerLineaNoVacia("Ingresa la ciudad de inicio: ");
        idxInicio = grafo.buscarIndiceCiudad(ciudad);
        if (idxInicio == -1) {
            std::cout << "La ciudad '" << ciudad << "' no existe en el grafo. Intenta nuevamente.\n";
        }
    }

    grafo.ejecutarRecorridos(idxInicio, "output602-3.out", "output602-4.out");
    std::cout << "\nArchivos generados: output602-3.out (BFS) y output602-4.out (DFS)\n";
}

void imprimirDetalleDijkstra(const std::string& titulo, const ResultadoDijkstra& res, const GraphEuropa& grafo) {
    std::cout << "\n[" << titulo << "]\n";
    if (!res.alcanzable) {
        std::cout << "  No existe ruta disponible por este medio.\n";
        std::cout << "  Contadores -> push: " << res.contPush
                  << " pop: " << res.contPop
                  << " pop descartados: " << res.contPopDescartados
                  << " relajaciones: " << res.contRelajaciones << "\n";
        return;
    }

    std::cout << "  Ruta: ";
    for (size_t i = 0; i < res.camino.size(); ++i) {
        std::cout << grafo.getNombreOriginal(res.camino[i]);
        if (i + 1 < res.camino.size()) std::cout << " -> ";
    }
    std::cout << "\n";
    std::cout << "  Distancia total: " << res.distanciaTotalKm << " km\n";
    std::cout << "  Tiempo total:    " << GraphEuropa::formatearTiempo(res.tiempoTotalMin) << " h:mm\n";
    std::cout << "  Numero de tramos:" << res.tramos << "\n";
    std::cout << "  Contadores -> push: " << res.contPush
              << " pop: " << res.contPop
              << " pop descartados: " << res.contPopDescartados
              << " relajaciones: " << res.contRelajaciones << "\n";
}

void opcion4Rutas(const GraphEuropa& grafo) {
    std::cout << "\nOPCION 4: RUTAS ENTRE DOS CIUDADES\n";
    int idxOrigen = -1;
    int idxDestino = -1;

    while (true) {
        while (idxOrigen == -1) {
            std::string origen = leerLineaNoVacia("Ciudad de origen: ");
            idxOrigen = grafo.buscarIndiceCiudad(origen);
            if (idxOrigen == -1) {
                std::cout << "La ciudad de origen '" << origen << "' no existe. Vuelve a pedirla.\n";
            }
        }

        while (idxDestino == -1) {
            std::string destino = leerLineaNoVacia("Ciudad de destino: ");
            idxDestino = grafo.buscarIndiceCiudad(destino);
            if (idxDestino == -1) {
                std::cout << "La ciudad de destino '" << destino << "' no existe. Vuelve a pedirla.\n";
            }
        }

        if (idxOrigen == idxDestino) {
            std::cout << "Aviso: El origen y el destino son la misma ciudad ("
                      << grafo.getNombreOriginal(idxOrigen) << "). Elige ciudades distintas.\n";
            idxOrigen = -1;
            idxDestino = -1;
        } else {
            break;
        }
    }

    std::string pred = leerLineaNoVacia("Prediccion: La ruta mas corta y la mas rapida seran la misma? Sera mas rapido el tren o el carro? ");
    std::cout << "Tu prediccion: \"" << pred << "\"\n";

    std::cout << "\nCalculando rutas de " << grafo.getNombreOriginal(idxOrigen)
              << " a " << grafo.getNombreOriginal(idxDestino) << "...\n";

    ResultadoDijkstra trenKm   = grafo.dijkstra(idxOrigen, idxDestino, MedioTransporte::TREN, MetricaRuta::DISTANCIA);
    ResultadoDijkstra trenMin  = grafo.dijkstra(idxOrigen, idxDestino, MedioTransporte::TREN, MetricaRuta::TIEMPO);
    ResultadoDijkstra carroKm  = grafo.dijkstra(idxOrigen, idxDestino, MedioTransporte::CARRO, MetricaRuta::DISTANCIA);
    ResultadoDijkstra carroMin = grafo.dijkstra(idxOrigen, idxDestino, MedioTransporte::CARRO, MetricaRuta::TIEMPO);

    imprimirDetalleDijkstra("TREN - MAS CORTA (km)", trenKm, grafo);
    imprimirDetalleDijkstra("TREN - MAS RAPIDA (tiempo)", trenMin, grafo);
    imprimirDetalleDijkstra("CARRO - MAS CORTA (km)", carroKm, grafo);
    imprimirDetalleDijkstra("CARRO - MAS RAPIDA (tiempo)", carroMin, grafo);
}

void opcion5ExperimentoHash(const GraphEuropa& grafo) {
    std::cout << "\nEXPERIMENTO B.3: COMPARACION DE FUNCIONES HASH\n";
    std::string pred = leerLineaNoVacia("Prediccion: Cual sera la lista mas larga con la funcion polinomial vs. primer caracter mod m? ");
    std::cout << "Prediccion registrada: \"" << pred << "\"\n\n";

    TablaEncadenamiento tablaPoli(11, hashPolinomial31);
    TablaEncadenamiento tablaPrimerChar(11, hashPrimerCaracter);

    int totalCiudades = grafo.getNumCiudades();
    for (int i = 0; i < totalCiudades; ++i) {
        std::string norm = grafo.getNombreNormalizado(i);
        tablaPoli.insert(norm, i);
        tablaPrimerChar.insert(norm, i);
    }

    std::cout << "1) Funcion Hash Polinomial Base 31 (Horner):\n";
    tablaPoli.imprimirEstadisticas(std::cout);
    std::cout << "   Promedio comparaciones (busqueda exitosa): "
              << std::fixed << std::setprecision(4) << tablaPoli.getPromedioComparaciones() << "\n\n";

    std::cout << "2) Funcion Hash Primer Caracter (h(k) = k[0] mod m):\n";
    tablaPrimerChar.imprimirEstadisticas(std::cout);
    std::cout << "   Promedio comparaciones (busqueda exitosa): "
              << std::fixed << std::setprecision(4) << tablaPrimerChar.getPromedioComparaciones() << "\n";
}

int main() {
    GraphEuropa grafo;
    std::vector<Ruta> rutasValidas;

    cargarCSV("EuropeCities2026.csv", grafo, rutasValidas);

    if (grafo.getNumCiudades() == 0) {
        std::cerr << "No se cargaron ciudades validas. Verifica que EuropeCities2026.csv este en la misma carpeta.\n";
        return 1;
    }

    int opcion = -1;
    while (opcion != 0) {
        std::cout << " \n";
        std::cout << "1. Ciudades en orden alfabetico (genera output602-1.out)\n";
        std::cout << "2. Lista de adyacencias (genera output602-2.out)\n";
        std::cout << "3. Recorridos del grafo BFS y DFS (genera output602-3.out y output602-4.out)\n";
        std::cout << "4. Rutas entre dos ciudades (Dijkstra 4 combinaciones)\n";
        std::cout << "5. Experimento B.3: Comparacion de funciones hash\n";
        std::cout << "0. Salir\n";

        opcion = leerEnteroSeguro("Selecciona una opcion: ");

        switch (opcion) {
            case 1: opcion1CiudadesOrdenadas(grafo); break;
            case 2: opcion2ListaAdyacencias(grafo); break;
            case 3: opcion3Recorridos(grafo); break;
            case 4: opcion4Rutas(grafo); break;
            case 5: opcion5ExperimentoHash(grafo); break;
            case 0: std::cout << "Saliste de la aplicacion.\n"; break;
            default: std::cout << "Opcion no valida. Elige entre 0 y 5.\n"; break;
        }
    }

    return 0;
}