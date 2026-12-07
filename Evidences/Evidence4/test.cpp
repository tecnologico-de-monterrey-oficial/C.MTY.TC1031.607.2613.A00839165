#include <iostream>
#include <cassert>
#include <vector>
#include <string>
#include <iomanip>
#include "CsvLoader.h"

void probarTablaHash() {
    std::cout << "Test 1, Probando Tabla Hash con Encadenamiento y Rehash\n";
    TablaEncadenamiento tabla(11, hashPolinomial31);

    // Normalización de acentos
    assert(normalizarNombre("Málaga") == "malaga");
    assert(normalizarNombre("Östersund") == "ostersund");
    assert(normalizarNombre("SANTIAGO DE COMPOSTELA") == "santiago de compostela");

    // Inserción de 9 elementos en m = 11 -> alpha = 9/11 = 0.818 > 0.75 -> debe disparar rehash a 23
    std::vector<std::string> ciudades = {
        "Madrid", "Barcelona", "Sevilla", "Valencia", "Bilbao",
        "Málaga", "Zaragoza", "Murcia", "Palma"
    };

    for (size_t i = 0; i < ciudades.size(); ++i) {
        bool ok = tabla.insert(normalizarNombre(ciudades[i]), static_cast<int>(i));
        assert(ok);
    }

    assert(tabla.getN() == 9);
    assert(tabla.getNumRehashes() == 1);
    assert(tabla.getM() == 23); // Primer primo >= 22

    // Búsqueda exitosa y no exitosa
    auto [idxMalaga, comp1] = tabla.search(normalizarNombre("MALAGA"));
    assert(idxMalaga == 5);
    assert(comp1 >= 1);

    auto [idxInexistente, comp2] = tabla.search(normalizarNombre("Atlantis"));
    assert(idxInexistente == -1);

    std::cout << "Rehash automatico y busquedas verificadas.\n";
}

void probarMinHeap() {
    std::cout << "Test 2, Probando Min-Heap propio\n";
    Heap<EstadoDijkstra, std::greater<EstadoDijkstra>> minHeap;
    minHeap.push({1, 50});
    minHeap.push({2, 10});
    minHeap.push({3, 30});
    minHeap.push({4, 5});

    assert(minHeap.size() == 4);
    assert(minHeap.pop().costo == 5);
    assert(minHeap.pop().costo == 10);
    assert(minHeap.pop().costo == 30);
    assert(minHeap.pop().costo == 50);
    assert(minHeap.empty());

    std::cout << "  ->Extraccion en orden minimo verificada.\n";
}

void probarGrafoManualYDijkstra() {
    std::cout << "Test 3, Probando Grafo hecho a mano, BFS, DFS y Dijkstra\n";
    // Grafo pequeño de 4 ciudades: A, B, C, D
    // A -> B: tren (60 min, 100 km), carro (90 min, 110 km)
    // A -> C: tren (200 min, 80 km), carro (100 min, 95 km)
    // B -> D: tren (60 min, 100 km), carro (120 min, 150 km)
    // C -> D: tren (30 min, 50 km), carro (40 min, 50 km)
    //
    // En TREN de A a D:
    //   - Ruta más corta (km): A -> C -> D = 80 + 50 = 130 km (tiempo: 230 min)
    //   - Ruta más rápida (min): A -> B -> D = 60 + 60 = 120 min (distancia: 200 km)
    // ¡Aquí se demuestra que la ruta más corta y la más rápida NO coinciden!

    GraphEuropa g;
    int idxA = g.agregarOConsultarCiudad("Ciudad A");
    int idxB = g.agregarOConsultarCiudad("Ciudad B");
    int idxC = g.agregarOConsultarCiudad("Ciudad C");
    int idxD = g.agregarOConsultarCiudad("Ciudad D");

    g.agregarArista(idxA, {idxB, true, 60, 100, true, 90, 110});
    g.agregarArista(idxA, {idxC, true, 200, 80, true, 100, 95});
    g.agregarArista(idxB, {idxD, true, 60, 100, true, 120, 150});
    g.agregarArista(idxC, {idxD, true, 30, 50, true, 40, 50});

    std::vector<AristaEuropa> vecinosA = g.obtenerVecinosOrdenados(idxA);
    assert(vecinosA.size() == 2);
    assert(vecinosA[0].destino == idxC);
    assert(vecinosA[1].destino == idxB);

    ResultadoDijkstra trenCorta = g.dijkstra(idxA, idxD, MedioTransporte::TREN, MetricaRuta::DISTANCIA);
    assert(trenCorta.alcanzable);
    assert(trenCorta.distanciaTotalKm == 130);
    assert(trenCorta.tiempoTotalMin == 230);
    assert(trenCorta.camino.size() == 3);
    assert(trenCorta.camino[1] == idxC);

    ResultadoDijkstra trenRapida = g.dijkstra(idxA, idxD, MedioTransporte::TREN, MetricaRuta::TIEMPO);
    assert(trenRapida.alcanzable);
    assert(trenRapida.tiempoTotalMin == 120);
    assert(trenRapida.distanciaTotalKm == 200);
    assert(trenRapida.camino.size() == 3);
    assert(trenRapida.camino[1] == idxB);

    std::cout << "  ->Dijkstra por distancia (130 km) y por tiempo (120 min) verificados.\n";
}

void ejecutarExperimentoB3() {
    std::cout << "\nExperimento B.3, Cargando EuropeCities2026.csv para comparar funciones hash\n";
    GraphEuropa grafo;
    std::vector<Ruta> rutas;
    cargarCSV("EuropeCities2026.csv", grafo, rutas);

    if (grafo.getNumCiudades() == 0) {
        std::cout << "  (No se encontro EuropeCities2026.csv en este directorio para el experimento)\n";
        return;
    }

    TablaEncadenamiento tPoli(11, hashPolinomial31);
    TablaEncadenamiento tChar(11, hashPrimerCaracter);

    for (int i = 0; i < grafo.getNumCiudades(); ++i) {
        std::string norm = grafo.getNombreNormalizado(i);
        tPoli.insert(norm, i);
        tChar.insert(norm, i);
    }

    std::cout << "\nResultados Experimento B.3:\n";
    std::cout << "Hash Polinomial Base 31:";
    tPoli.imprimirEstadisticas(std::cout);
    std::cout << "  Comparaciones promedio (exito): " << std::fixed << std::setprecision(4) << tPoli.getPromedioComparaciones() << "\n";

    std::cout << "Hash Primer Caracter:";
    tChar.imprimirEstadisticas(std::cout);
    std::cout << "  Comparaciones promedio (exito): " << std::fixed << std::setprecision(4) << tChar.getPromedioComparaciones() << "\n";
}

int main() {
    std::cout << "EJECUTANDO PRUEBAS UNITARIAS\n\n";
    probarTablaHash();
    probarMinHeap();
    probarGrafoManualYDijkstra();
    ejecutarExperimentoB3();
    std::cout << "\nTODAS LAS PRUEBAS PASARON EXITOSAMENTE \n";
    return 0;
}