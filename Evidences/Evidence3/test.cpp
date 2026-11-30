#include <iostream>
#include <vector>
#include <cassert>
#include <stdexcept>
#include <string>
#include <functional>

#include "Heap.h"
#include "BST.h"
#include "Registro.h"

void testHeapEdgeCases() {
    std::cout << " Ejecutando pruebas de Heap (MaxHeap y MinHeap)..." << std::endl;

    // Caso borde: Heap vacio
    Heap<int> emptyHeap;
    assert(emptyHeap.empty());
    assert(emptyHeap.size() == 0);
    assert(emptyHeap.height() == -1);

    bool threwTop = false;
    try {
        emptyHeap.top();
    } catch (const std::out_of_range&) {
        threwTop = true;
    }
    assert(threwTop);

    bool threwPop = false;
    try {
        emptyHeap.pop();
    } catch (const std::out_of_range&) {
        threwPop = true;
    }
    assert(threwPop);

    // Caso borde: Un solo elemento
    emptyHeap.push(42);
    assert(!emptyHeap.empty());
    assert(emptyHeap.size() == 1);
    assert(emptyHeap.height() == 0);
    assert(emptyHeap.top() == 42);
    assert(emptyHeap.pop() == 42);
    assert(emptyHeap.empty());

    // MaxHeap con duplicados y verificacion de comparaciones
    Heap<int> maxHeap;
    std::vector<int> values = {15, 3, 27, 27, 8, 42, 1, 15};
    for (int v : values) {
        maxHeap.push(v);
    }
    assert(maxHeap.size() == 8);
    assert(maxHeap.height() == 3); // floor(log2(8)) = 3
    assert(maxHeap.getComparisons() > 0);
    assert(maxHeap.top() == 42);

    std::vector<int> desc;
    while (!maxHeap.empty()) {
        desc.push_back(maxHeap.pop());
    }
    std::vector<int> expectedDesc = {42, 27, 27, 15, 15, 8, 3, 1};
    assert(desc == expectedDesc);

    // MinHeap usando el mismo template con std::greater<int>
    Heap<int, std::greater<int>> minHeap(values);
    assert(minHeap.top() == 1);
    std::vector<int> asc;
    while (!minHeap.empty()) {
        asc.push_back(minHeap.pop());
    }
    std::vector<int> expectedAsc = {1, 3, 8, 15, 15, 27, 27, 42};
    assert(asc == expectedAsc);

    // Prueba de heapSort
    long long sortComps = 0;
    int heapH = 0;
    std::vector<int> sortedAsc = heapSort<int, std::greater<int>>(values, &sortComps, &heapH);
    assert(sortedAsc == expectedAsc);
    assert(sortComps > 0);
    assert(heapH == 3);

    std::cout << "  OK: Heap supero todas las pruebas (comparaciones en heapSort: "
              << sortComps << ")." << std::endl;
}

void testBSTEdgeCases() {
    std::cout << " Ejecutando pruebas de BST..." << std::endl;

    BST<uint32_t> tree;
    assert(tree.empty());
    assert(tree.size() == 0);
    assert(tree.height() == -1);

    // Busqueda en arbol vacio
    auto emptySearch = tree.search(100);
    assert(emptySearch.first == 0);
    assert(emptySearch.second == 0);

    // Insercion con llaves repetidas
    uint32_t ip1 = 0, ip2 = 0, ip3 = 0, ip4 = 0;
    std::string err;
    Registro::parseIPv4("10.14.9.200", ip1, err);
    Registro::parseIPv4("10.14.2.10", ip2, err);
    Registro::parseIPv4("10.14.100.3", ip3, err);
    Registro::parseIPv4("10.14.50.1", ip4, err);

    tree.insert(ip1);
    tree.insert(ip2);
    tree.insert(ip3);
    tree.insert(ip1); // Repetida
    tree.insert(ip1); // Repetida
    tree.insert(ip4);

    assert(tree.size() == 4);   // 4 IPs distintas
    assert(tree.height() == 2); // 10.14.9.200, 10.14.100.3, 10.14.50.1

    // Verificar conteo de apariciones y comparaciones
    auto resRoot = tree.search(ip1);
    assert(resRoot.first == 3);
    assert(resRoot.second == 1); // Encontrado en raiz en 1 comparacion

    auto resDeep = tree.search(ip4);
    assert(resDeep.first == 1);
    assert(resDeep.second > resRoot.second);

    // Verificar recorrido inorden (debe salir ordenado numericamente)
    auto inOrderList = tree.getInOrderPairs();
    assert(inOrderList.size() == 4);
    assert(inOrderList[0].first == ip2 && inOrderList[0].second == 1);
    assert(inOrderList[1].first == ip1 && inOrderList[1].second == 3);
    assert(inOrderList[2].first == ip4 && inOrderList[2].second == 1);
    assert(inOrderList[3].first == ip3 && inOrderList[3].second == 1);

    std::cout << "  OK: BST supero todas las pruebas (nodos distintos: "
              << tree.size() << ", altura: " << tree.height() << ")." << std::endl;
}

void testRegistroValidationAndOrdering() {
    std::cout << " Ejecutando pruebas de Registro y validacion..." << std::endl;

    std::string err;
    Registro r1, r2, r3, rInvalid;

    // Comparacion numerica de IP: 10.14.9.200 debe ser menor que 10.14.100.3
    assert(Registro::createValidated("Nov", 13, 2024, "04:46:01", "10.14.9.200", "SQL Injection Attempt", r1, err));
    assert(Registro::createValidated("Nov", 13, 2024, "04:46:01", "10.14.100.3", "SQL Injection Attempt", r2, err));
    assert(r1 < r2);
    assert(r2 > r1);

    // Desempate por fecha, hora y mensaje alfabetico cuando la IP es igual
    assert(Registro::createValidated("Nov", 13, 2024, "04:46:01", "10.14.9.200", "Brute Force Login", r3, err));
    assert(r3 < r1); // "Brute Force Login" < "SQL Injection Attempt"

    // Casos invalidos
    assert(!Registro::createValidated("Feb", 29, 2023, "12:00:00", "192.168.1.1", "Test", rInvalid, err)); // 2023 no es bisiesto
    assert(Registro::createValidated("Feb", 29, 2024, "12:00:00", "192.168.1.1", "Test", rInvalid, err));  // 2024 si es bisiesto
    assert(!Registro::createValidated("MesX", 10, 2024, "12:00:00", "192.168.1.1", "Test", rInvalid, err));
    assert(!Registro::createValidated("Jan", 10, 2024, "25:00:00", "192.168.1.1", "Test", rInvalid, err));
    assert(!Registro::createValidated("Jan", 10, 2024, "12:00:00", "192.168.300.1", "Test", rInvalid, err));
    assert(!Registro::createValidated("Jan", 10, 2024, "12:00:00", "192.168.1", "Test", rInvalid, err));
    assert(!Registro::createValidated("Jan", 10, 2024, "12:00:00", "192.168.1.1", "", rInvalid, err));

    std::cout << "  OK: Validaciones y ordenamiento global de Registro verificados." << std::endl;
}

void testBSTDegenerateComparison() {
    std::cout << " Ejecutando prueba de altura BST con insercion ordenada vs desordenada..." << std::endl;

    BST<int> sortedInsertBST;
    for (int i = 1; i <= 15; i++) {
        sortedInsertBST.insert(i);
    }
    // Con 15 nodos insertados en orden ascendente, la altura en aristas es 14 (degenerado)
    assert(sortedInsertBST.size() == 15);
    assert(sortedInsertBST.height() == 14);

    std::cout << "  OK: BST degenerado (n=15) tiene altura " << sortedInsertBST.height()
              << " frente a altura optima = 3." << std::endl;
}

int main() {
    std::cout << "INICIANDO SUITE DE PRUEBAS UNITARIAS (EVIDENCIA 3)" << std::endl;
    testHeapEdgeCases();
    testBSTEdgeCases();
    testRegistroValidationAndOrdering();
    testBSTDegenerateComparison();
    std::cout << "TODAS LAS PRUEBAS PASARON EXITOSAMENTE" << std::endl;
    return 0;
}