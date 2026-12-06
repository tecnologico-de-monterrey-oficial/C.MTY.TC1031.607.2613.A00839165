#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include "hashfunction.h"
#include "TablaEncadenamiento.h"
#include "TablaSondeoLineal.h"

using namespace std;

void logAmbos(ostream& file, const string& texto) {
    cout << texto;
    file << texto;
}

int main() {
    ifstream csv("Students.csv");
    if (!csv.is_open()) {
        cerr << "Error: No se pudo abrir Students.csv\n";
        return 1;
    }

    vector<string> matriculas;
    string linea;
    while (getline(csv, linea)) {
        linea.erase(remove_if(linea.begin(), linea.end(), ::isspace), linea.end());
        if (!linea.empty()) {
            matriculas.push_back(linea);
        }
    }
    csv.close();

    ofstream outEnc("encadenamiento.out");
    ofstream outSon("sondeo.out");

    // 1: Cargar Students.csv con m = 31
    TablaEncadenamiento tEnc(31, hashOriginal);
    TablaSondeoLineal tSon(31, hashOriginal);
    TablaSondeoLineal tSonSinLapidas(31, hashOriginal);

    for (const string& mat : matriculas) {
        tEnc.insertar(mat);
        tSon.insertar(mat);
        tSonSinLapidas.insertar(mat);
    }

    stringstream ss1Enc, ss1Son;
    ss1Enc << "1: CARGA INICIAL (m = 31)\n";
    tEnc.imprimir(ss1Enc);
    tEnc.imprimirEstadisticas(ss1Enc);
    logAmbos(outEnc, ss1Enc.str());

    ss1Son << "1: CARGA INICIAL (m = 31)\n";
    tSon.imprimir(ss1Son);
    tSon.imprimirEstadisticas(ss1Son);
    logAmbos(outSon, ss1Son.str());

    // 2: Bajas: A01287161, A01287044, A00844802
    vector<string> bajas = {"A01287161", "A01287044", "A00844802"};
    for (const string& b : bajas) {
        tEnc.eliminar(b);
        tSon.eliminar(b, false);          // Con lápidas
        tSonSinLapidas.eliminar(b, true); // Sin lápidas
    }

    stringstream ss2Enc, ss2Son;
    ss2Enc << "2: DESPUES DE BAJAS\n";
    tEnc.imprimir(ss2Enc);
    ss2Enc << "\n";
    logAmbos(outEnc, ss2Enc.str());

    ss2Son << "2: DESPUES DE BAJAS (CON LAPIDAS)\n";
    tSon.imprimir(ss2Son);
    ss2Son << "\n";
    logAmbos(outSon, ss2Son.str());

    // 3: Búsquedas
    vector<string> busquedas = {
        "A01724225", "A00846007", "A00844457",
        "A00845422", "A00843645", "A01287161"
    };

    stringstream ss3Enc, ss3Son;
    ss3Enc << "3: BUSQUEDAS\n";
    for (const string& q : busquedas) {
        auto [enc, comp] = tEnc.buscar(q);
        ss3Enc << q << " -> " << (enc ? "ENCONTRADA" : "NO ENCONTRADA")
               << " | Comparaciones: " << comp << "\n";
    }
    ss3Enc << "\n";
    logAmbos(outEnc, ss3Enc.str());

    ss3Son << "3: BUSQUEDAS (CON LAPIDAS vs SIN LAPIDAS)\n";
    for (const string& q : busquedas) {
        auto [pos1, son1] = tSon.buscar(q);
        auto [pos2, son2] = tSonSinLapidas.buscar(q);
        ss3Son << q << " -> [Con Lapidas] " << (pos1 != -1 ? "Casilla " + to_string(pos1) : "NO ENCONTRADA")
               << " (Sondeos: " << son1 << ") | [Sin Lapidas] "
               << (pos2 != -1 ? "Casilla " + to_string(pos2) : "NO ENCONTRADA")
               << " (Sondeos: " << son2 << ")\n";
    }
    ss3Son << "\n";
    logAmbos(outSon, ss3Son.str());

    // 4: Altas: A00846007, A01700026, A01287161, A01700009
    vector<string> altas = {"A00846007", "A01700026", "A01287161", "A01700009"};

    stringstream ss4Enc, ss4Son;
    ss4Enc << "4: ALTAS\n";
    for (const string& a : altas) {
        auto [ok, casilla, comp] = tEnc.insertar(a);
        ss4Enc << a << " -> " << (ok ? "INSERTADA" : "RECHAZADA (duplicada)")
               << " | Casilla: " << casilla << " | Comparaciones: " << comp << "\n";
    }
    ss4Enc << "\n";
    logAmbos(outEnc, ss4Enc.str());

    ss4Son << "4: ALTAS (CON LAPIDAS)\n";
    for (const string& a : altas) {
        auto [ok, casilla, sondeos] = tSon.insertar(a);
        ss4Son << a << " -> " << (ok ? "INSERTADA" : "RECHAZADA (duplicada)")
               << " | Casilla: " << casilla << " | Sondeos: " << sondeos << "\n";
    }
    ss4Son << "\n";
    logAmbos(outSon, ss4Son.str());

    // 5: Estadísticas post-altas (mismo n = 28)
    stringstream ss5Enc, ss5Son;
    ss5Enc << "5: ESTADISTICAS DESPUES DE ALTAS (n = 28)\n";
    tEnc.imprimirEstadisticas(ss5Enc);
    logAmbos(outEnc, ss5Enc.str());

    ss5Son << "5: ESTADISTICAS DESPUES DE ALTAS (n = 28)\n";
    tSon.imprimirEstadisticas(ss5Son);
    logAmbos(outSon, ss5Son.str());

    // 6: Rehash a m = 67
    tSon.rehash(67);
    //SIX SEVEEEEEEEEEEEEEEEEEEN

    stringstream ss6Enc, ss6Son;
    ss6Enc << "6: REHASH A m = 67\n";
    tEnc.imprimir(ss6Enc);
    tEnc.imprimirEstadisticas(ss6Enc);
    logAmbos(outEnc, ss6Enc.str());

    ss6Son << "6: REHASH A m = 67\n";
    tSon.imprimir(ss6Son);
    tSon.imprimirEstadisticas(ss6Son);
    logAmbos(outSon, ss6Son.str());

    outEnc.close();
    outSon.close();

    // TABLA COMPARATIVA DE FUNCIONES HASH (Para el README)
    cout << "RESUMEN PARA TABLA COMPARATIVA DE FUNCIONES HASH (SIN BAJAS)\n";
    cout << left << setw(28) << "Funcion" << setw(6) << "m"
         << setw(14) << "Vacias(Enc)" << setw(14) << "Vacias(Son)"
         << setw(16) << "Lista + Larga" << "Bloque + Largo\n";

    vector<pair<string, int (*)(const string&, int)>> funcs = {
        {"h(k) = numero mod m", hashOriginal},
        {"Polinomial base 31 (con A)", hashPolinomial31},
        {"Propia (FNV-1a / Mezcla)", hashPropia}
    };
    vector<int> ms = {31, 67};

    for (auto& [nombre, f] : funcs) {
        for (int mVal : ms) {
            TablaEncadenamiento te(mVal, f);
            TablaSondeoLineal ts(mVal, f);
            for (const string& mat : matriculas) {
                te.insertar(mat);
                ts.insertar(mat);
            }
            cout << left << setw(28) << nombre << setw(6) << mVal
                 << setw(14) << te.getVacias() << setw(14) << ts.getVacias()
                 << setw(16) << te.getListaMasLarga() << ts.getBloqueMasLargo() << "\n";
        }
    }

    return 0;
}