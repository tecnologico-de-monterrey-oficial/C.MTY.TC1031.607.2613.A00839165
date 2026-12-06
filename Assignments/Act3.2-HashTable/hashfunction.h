#ifndef HASH_FUNCTIONS_H
#define HASH_FUNCTIONS_H

#include <string>

//Función original: número de la matrícula sin la 'A' mod m
inline int hashOriginal(const std::string& matricula, int m) {
    long long num = std::stoll(matricula.substr(1));
    return static_cast<int>(num % m);
}

//Polinomial base 31 (incluyendo la letra 'A')
inline int hashPolinomial31(const std::string& matricula, int m) {
    long long h = 0;
    for (char c : matricula) {
        h = (h * 31 + static_cast<int>(c)) % m;
    }
    return static_cast<int>((h % m + m) % m);
}

// Variante FNV-1a con mezcla de bits para evitar colisiones por prefijos
inline int hashPropia(const std::string& matricula, int m) {
    unsigned long long h = 2166136261u; 
    for (char c : matricula) {
        h ^= static_cast<unsigned long long>(c);
        h *= 16777619u; 
    }
    h ^= (h >> 16);
    return static_cast<int>(h % m);
}

#endif // HASH_FUNCTIONS_H