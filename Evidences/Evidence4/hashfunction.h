#ifndef HASH_FUNCTIONS_H
#define HASH_FUNCTIONS_H

#include <string>
#include <cctype>

// Normaliza nombres en UTF-8: convierte a minúsculas y quita acentos/diéresis comunes
inline std::string normalizarNombre(const std::string& nombre) {
    std::string res;
    for (size_t i = 0; i < nombre.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(nombre[i]);
        // Caracteres ASCII estándar
        if (c < 128) {
            res.push_back(static_cast<char>(std::tolower(c)));
        } 
        // Caracteres UTF-8 de 2 bytes (empiezan con 0xC3 en Latin-1 Supplement)
        else if (c == 0xC3 && i + 1 < nombre.size()) {
            unsigned char next = static_cast<unsigned char>(nombre[i + 1]);
            switch (next) {
                case 0x80: case 0x81: case 0x82: case 0x83: case 0x84: case 0x85: // À-Å
                case 0xA0: case 0xA1: case 0xA2: case 0xA3: case 0xA4: case 0xA5: // à-å
                    res.push_back('a'); break;
                case 0x87: case 0xA7: // Ç, ç
                    res.push_back('c'); break;
                case 0x88: case 0x89: case 0x8A: case 0x8B: // È-Ë
                case 0xA8: case 0xA9: case 0xAA: case 0xAB: // è-ë
                    res.push_back('e'); break;
                case 0x8C: case 0x8D: case 0x8E: case 0x8F: // Ì-Ï
                case 0xAC: case 0xAD: case 0xAE: case 0xAF: // ì-ï
                    res.push_back('i'); break;
                case 0x91: case 0xB1: // Ñ, ñ
                    res.push_back('n'); break;
                case 0x92: case 0x93: case 0x94: case 0x95: case 0x96: case 0x98: // Ò-Ö, Ø
                case 0xB2: case 0xB3: case 0xB4: case 0xB5: case 0xB6: case 0xB8: // ò-ö, ø
                    res.push_back('o'); break;
                case 0x99: case 0x9A: case 0x9B: case 0x9C: // Ù-Ü
                case 0xB9: case 0xBA: case 0xBB: case 0xBC: // ù-ü
                    res.push_back('u'); break;
                case 0x9D: case 0xBD: case 0xBF: // Ý, ý, ÿ
                    res.push_back('y'); break;
                default:
                    break;
            }
            ++i; // Avanzar el segundo byte del carácter UTF-8
        }
    }
    return res;
}

// Función hash polinomial base 31 con método de Horner
inline int hashPolinomial31(const std::string& clave, int m) {
    long long h = 0;
    for (unsigned char c : clave) {
        h = (h * 31 + static_cast<int>(c)) % m;
    }
    return static_cast<int>((h % m + m) % m);
}

// Función hash para el Experimento B.3: código del primer carácter mod m
inline int hashPrimerCaracter(const std::string& clave, int m) {
    if (clave.empty()) return 0;
    unsigned char c = static_cast<unsigned char>(clave[0]);
    return static_cast<int>(c % m);
}

#endif // HASH_FUNCTIONS_H