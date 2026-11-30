#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <chrono>
#include <cmath>
#include <limits>
#include <functional>
#include <cctype>

#include "Registro.h"
#include "Heap.h"
#include "BST.h"

struct InvalidRecord {
    int lineNumber;
    std::string reason;
    std::string rawSnippet;
};

struct IPFrequency {
    uint32_t ipNum;
    std::string ipStr;
    int count;

    // Para MaxHeap: mayor conteo tiene prioridad; en empate, menor IP numerica tiene prioridad
    bool operator<(const IPFrequency& other) const {
        if (count != other.count) {
            return count < other.count;
        }
        return ipNum > other.ipNum;
    }

    bool operator>(const IPFrequency& other) const {
        return other < *this;
    }
};

// Convierte entero de 32 bits de vuelta a formato "A.B.C.D"
// Nota: aqui la IA me ayudo a recordar como extraer cada octeto usando bit shifting y mascara 0xFF
std::string uint32ToIPv4(uint32_t ip) {
    return std::to_string((ip >> 24) & 0xFF) + "." +
           std::to_string((ip >> 16) & 0xFF) + "." +
           std::to_string((ip >> 8) & 0xFF) + "." +
           std::to_string(ip & 0xFF);
}

// Extractor de campo string en un objeto JSON plano
bool extractJsonStringField(const std::string& jsonObj, const std::string& key, std::string& outVal) {
    std::string target = "\"" + key + "\"";
    size_t keyPos = jsonObj.find(target);
    if (keyPos == std::string::npos) return false;

    size_t colonPos = jsonObj.find(':', keyPos + target.size());
    if (colonPos == std::string::npos) return false;

    size_t i = colonPos + 1;
    while (i < jsonObj.size() && std::isspace(static_cast<unsigned char>(jsonObj[i]))) {
        i++;
    }
    if (i >= jsonObj.size() || jsonObj[i] != '"') return false;

    i++; // Saltar comilla de apertura
    std::string result;
    while (i < jsonObj.size()) {
        if (jsonObj[i] == '\\' && i + 1 < jsonObj.size()) {
            char next = jsonObj[i + 1];
            if (next == '"' || next == '\\' || next == '/') result.push_back(next);
            else if (next == 'n') result.push_back('\n');
            else if (next == 't') result.push_back('\t');
            else result.push_back(next);
            i += 2;
        } else if (jsonObj[i] == '"') {
            outVal = result;
            return true;
        } else {
            result.push_back(jsonObj[i]);
            i++;
        }
    }
    return false;
}

// Extractor de campo entero (acepta numero JSON o string numerico)
bool extractJsonIntField(const std::string& jsonObj, const std::string& key, int& outVal) {
    std::string target = "\"" + key + "\"";
    size_t keyPos = jsonObj.find(target);
    if (keyPos == std::string::npos) return false;

    size_t colonPos = jsonObj.find(':', keyPos + target.size());
    if (colonPos == std::string::npos) return false;

    size_t i = colonPos + 1;
    while (i < jsonObj.size() && std::isspace(static_cast<unsigned char>(jsonObj[i]))) {
        i++;
    }
    if (i >= jsonObj.size()) return false;

    bool quoted = false;
    if (jsonObj[i] == '"') {
        quoted = true;
        i++;
    }

    size_t start = i;
    if (i < jsonObj.size() && jsonObj[i] == '-') i++;
    while (i < jsonObj.size() && std::isdigit(static_cast<unsigned char>(jsonObj[i]))) {
        i++;
    }

    if (start == i || (i == start + 1 && jsonObj[start] == '-')) return false;
    std::string numStr = jsonObj.substr(start, i - start);

    if (quoted) {
        if (i >= jsonObj.size() || jsonObj[i] != '"') return false;
    }

    try {
        outVal = std::stoi(numStr);
        return true;
    } catch (...) {
        return false;
    }
}

// Limpia espacios al inicio y final
std::string trim(const std::string& s) {
    size_t first = 0;
    while (first < s.size() && std::isspace(static_cast<unsigned char>(s[first]))) first++;
    size_t last = s.size();
    while (last > first && std::isspace(static_cast<unsigned char>(s[last - 1]))) last--;
    return s.substr(first, last - first);
}

// Carga el archivo JSON linea por linea, valida registros y construye el BST de IPs una sola vez
bool loadLogs(
    const std::string& filename,
    std::vector<Registro>& validRecords,
    BST<uint32_t>& ipBST,
    std::vector<InvalidRecord>& invalidRecords,
    int& totalRead
) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo '" << filename << "'." << std::endl;
        return false;
    }

    totalRead = 0;
    std::string line;
    int fileLine = 0;

    while (std::getline(file, line)) {
        fileLine++;
        std::string trimmed = trim(line);
        if (trimmed.empty() || trimmed == "[" || trimmed == "]") {
            continue;
        }
        if (trimmed.back() == ',') {
            trimmed.pop_back();
            trimmed = trim(trimmed);
        }

        totalRead++;

        if (trimmed.front() != '{' || trimmed.back() != '}') {
            invalidRecords.push_back({fileLine, "Estructura JSON malformada (faltan llaves)", trimmed});
            continue;
        }

        std::string monthStr, timeStr, ipStr, message;
        int day = 0, year = 0;

        bool hasMonth = extractJsonStringField(trimmed, "month", monthStr);
        bool hasDay   = extractJsonIntField(trimmed, "day", day);
        bool hasYear  = extractJsonIntField(trimmed, "year", year);
        bool hasTime  = extractJsonStringField(trimmed, "time", timeStr);
        bool hasIp    = extractJsonStringField(trimmed, "ip", ipStr);
        bool hasMsg   = extractJsonStringField(trimmed, "message", message);

        if (!hasMonth || !hasDay || !hasYear || !hasTime || !hasIp || !hasMsg) {
            invalidRecords.push_back({fileLine, "Campos obligatorios faltantes o con tipo incorrecto", trimmed});
            continue;
        }

        Registro reg;
        std::string errorReason;
        if (!Registro::createValidated(monthStr, day, year, timeStr, ipStr, message, reg, errorReason)) {
            invalidRecords.push_back({fileLine, errorReason, trimmed});
            continue;
        }

        validRecords.push_back(reg);
        ipBST.insert(reg.ipNum);
    }

    return true;
}

int readValidatedInt(const std::string& prompt, int minVal, int maxVal) {
    int choice = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> choice && choice >= minVal && choice <= maxVal) {
            // Aqui la IA me ayudo con la sintaxis exacta para limpiar el buffer de std::cin
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return choice;
        }
        std::cout << "Entrada invalida. Por favor ingresa un numero entero entre "
                  << minVal << " y " << maxVal << "." << std::endl;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

void askAndEvaluatePrediction() {
    std::cout << "\nAntes de ejecutar el ordenamiento, responde:" << std::endl;
    std::cout << "Si se duplicara la cantidad de registros (2n), como crecera el numero de comparaciones?" << std::endl;
    std::cout << "  1) Igual (~1x)" << std::endl;
    std::cout << "  2) El doble (~2x)" << std::endl;
    std::cout << "  3) Un poco mas del doble (~2x * (1 + 1/log2(n)))" << std::endl;
    std::cout << "  4) Cuatro veces (~4x)" << std::endl;

    int pred = readValidatedInt("Tu prediccion (1-4): ", 1, 4);

    if (pred == 3) {
        std::cout << "-> !Prediccion CORRECTA! Heap Sort tiene complejidad O(n log n); al duplicar n,\n"
                  << "   las comparaciones crecen como 2n log2(2n) = 2n(log2(n) + 1), es decir, un poco mas del doble." << std::endl;
    } else {
        std::cout << "-> Prediccion INCORRECTA. La respuesta correcta es la opcion 3 (un poco mas del doble),\n"
                  << "   debido a que la complejidad de Heap Sort es O(n log n): 2n log2(2n) = 2n log2(n) + 2n." << std::endl;
    }
}

template <typename Compare>
void runHeapSortOption(
    const std::vector<Registro>& records,
    const std::string& outputFilename,
    const std::string& orderDescription
) {
    if (records.empty()) {
        std::cout << "No hay registros validos para ordenar." << std::endl;
        return;
    }

    askAndEvaluatePrediction();

    // Aqui la IA me ayudo a medir la duracion en milisegundos con std::chrono
    auto start = std::chrono::high_resolution_clock::now();

    long long totalComparisons = 0;
    int heapHeight = 0;
    std::vector<Registro> sorted = heapSort<Registro, Compare>(records, &totalComparisons, &heapHeight);

    auto end = std::chrono::high_resolution_clock::now();
    double elapsedMs = std::chrono::duration<double, std::milli>(end - start).count();

    std::ofstream outFile(outputFilename);
    if (!outFile.is_open()) {
        std::cerr << "Error: No se pudo escribir el archivo '" << outputFilename << "'." << std::endl;
        return;
    }

    for (size_t i = 0; i < sorted.size(); i++) {
        outFile << sorted[i].toString() << "\n";
    }
    outFile.close();

    std::cout << "\n Resultados (" << orderDescription << ") " << std::endl;
    std::cout << "Archivo generado:      " << outputFilename << " (" << sorted.size() << " registros)" << std::endl;
    std::cout << "Tiempo de ejecucion:   " << elapsedMs << " ms" << std::endl;
    std::cout << "Comparaciones totales: " << totalComparisons << std::endl;
    std::cout << "Altura del Heap:       " << heapHeight << std::endl;
}

void runTop10IPsOption(const BST<uint32_t>& ipBST) {
    if (ipBST.empty()) {
        std::cout << "El BST de IPs esta vacio." << std::endl;
        return;
    }

    // 1. Recorrer BST en inorden
    std::vector<std::pair<uint32_t, int>> inOrderPairs = ipBST.getInOrderPairs();

    // 2. Insertar pares en un MaxHeap ordenado por frecuencia
    Heap<IPFrequency> freqMaxHeap;
    for (const auto& entry : inOrderPairs) {
        freqMaxHeap.push({entry.first, uint32ToIPv4(entry.first), entry.second});
    }

    std::cout << "\nTop 10 IPs con mayor cantidad de registros:" << std::endl;
    int rank = 1;
    int tenthCount = -1;

    while (!freqMaxHeap.empty() && rank <= 10) {
        IPFrequency current = freqMaxHeap.pop();
        std::cout << rank << ". " << current.ipStr << " -> " << current.count << " apariciones" << std::endl;
        if (rank == 10) {
            tenthCount = current.count;
        }
        rank++;
    }

    // Verificar si hay empate con el puesto 10
    if (tenthCount != -1) {
        int tiedOutside = 0;
        while (!freqMaxHeap.empty() && freqMaxHeap.top().count == tenthCount) {
            freqMaxHeap.pop();
            tiedOutside++;
        }
        if (tiedOutside > 0) {
            std::cout << "\nNota: Hubo empate en el puesto 10 con " << tenthCount
                      << " apariciones. Quedaron fuera " << tiedOutside
                      << " IP(s) adicional(es) con ese mismo conteo." << std::endl;
        }
    }
}

void runSearchIPOption(const BST<uint32_t>& ipBST) {
    if (ipBST.empty()) {
        std::cout << "El BST de IPs esta vacio." << std::endl;
        return;
    }

    std::string ipInput;
    uint32_t ipNum = 0;
    std::string errorReason;

    while (true) {
        std::cout << "\nIngresa la direccion IPv4 a buscar (ej. 10.14.14.131): ";
        std::getline(std::cin, ipInput);
        ipInput = trim(ipInput);

        if (Registro::parseIPv4(ipInput, ipNum, errorReason)) {
            break;
        }
        std::cout << "IP invalida (" << errorReason << "). Intenta nuevamente." << std::endl;
    }

    std::pair<int, int> result = ipBST.search(ipNum);
    int occurrences = result.first;
    int comparisons = result.second;
    int actualHeight = ipBST.height();
    int nDistinct = ipBST.size();
    int optimalHeightCeil = (nDistinct > 0) ? static_cast<int>(std::ceil(std::log2(static_cast<double>(nDistinct)))) : 0;

    std::cout << "\nResultado de Busqueda en BST: " << std::endl;
    if (occurrences > 0) {
        std::cout << "IP encontrada:         " << ipInput << " (" << occurrences << " apariciones)" << std::endl;
    } else {
        std::cout << "IP no encontrada:      " << ipInput << " no existe en los registros validos." << std::endl;
    }
    std::cout << "Comparaciones hechas:  " << comparisons << std::endl;
    std::cout << "IPs distintas (n):     " << nDistinct << std::endl;
    std::cout << "Altura actual del BST: " << actualHeight << std::endl;
    std::cout << "Cota teorica ceil(log2(n)): " << optimalHeightCeil << std::endl;
    std::cout << "Diferencia respecto a altura balanceada: +" << (actualHeight - optimalHeightCeil) << " niveles" << std::endl;
}

int main() {
    const std::string inputFilename = "log607-3.json";

    std::vector<Registro> validRecords;
    BST<uint32_t> ipBST;
    std::vector<InvalidRecord> invalidRecords;
    int totalRead = 0;

    std::cout << "Cargando y validando '" << inputFilename << "'..." << std::endl;
    if (!loadLogs(inputFilename, validRecords, ipBST, invalidRecords, totalRead)) {
        return 1;
    }

    std::cout << "\nResumen de Lectura y Validacion" << std::endl;
    std::cout << "Total de registros leidos:    " << totalRead << std::endl;
    std::cout << "Total de registros validos:   " << validRecords.size() << std::endl;
    std::cout << "Total de registros invalidos: " << invalidRecords.size() << std::endl;
    std::cout << "IPs unicas cargadas en BST:   " << ipBST.size() << std::endl;

    if (!invalidRecords.empty()) {
        std::cout << "\nDetalle de registros invalidos" << std::endl;
        for (const auto& inv : invalidRecords) {
            std::cout << "Linea " << inv.lineNumber << " | Motivo: " << inv.reason
                      << " | Contenido: " << inv.rawSnippet << std::endl;
        }
    }

    int option = 0;
    while (option != 5) {
        std::cout << "\nMenu Principal" << std::endl;
        std::cout << "1. Ordenar registros de Mayor a Menor (MaxHeap -> output607-1.out)" << std::endl;
        std::cout << "2. Ordenar registros de Menor a Mayor (MinHeap -> output607-2.out)" << std::endl;
        std::cout << "3. Mostrar Top 10 IPs con mas apariciones" << std::endl;
        std::cout << "4. Buscar una IP en el BST" << std::endl;
        std::cout << "5. Salir" << std::endl;

        option = readValidatedInt("Selecciona una opcion (1-5): ", 1, 5);

        switch (option) {
            case 1:
                runHeapSortOption<std::less<Registro>>(
                    validRecords,
                    "output607-1.out",
                    "Mayor a Menor - MaxHeap"
                );
                break;
            case 2:
                runHeapSortOption<std::greater<Registro>>(
                    validRecords,
                    "output607-2.out",
                    "Menor a Mayor - MinHeap"
                );
                break;
            case 3:
                runTop10IPsOption(ipBST);
                break;
            case 4:
                runSearchIPOption(ipBST);
                break;
            case 5:
                std::cout << "Programa terminado" << std::endl;
                break;
        }
    }

    return 0;
}