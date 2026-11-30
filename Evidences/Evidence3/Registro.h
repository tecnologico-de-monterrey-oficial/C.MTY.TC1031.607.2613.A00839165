#ifndef REGISTRO_H
#define REGISTRO_H

#include <string>
#include <cstdint>
#include <sstream>
#include <iostream>
#include <cctype>

struct Registro {
    std::string monthStr;
    int month;
    int day;
    int year;
    std::string timeStr;
    int hour;
    int minute;
    int second;
    std::string ipStr;
    uint32_t ipNum;
    std::string message;

    Registro() : month(0), day(0), year(0), hour(0), minute(0), second(0), ipNum(0) {}

    // Convierte y valida una IPv4 en entero de 32 bits
    static bool parseIPv4(const std::string& ip, uint32_t& outIpNum, std::string& errorReason) {
        if (ip.empty()) {
            errorReason = "IP vacia";
            return false;
        }

        int octets[4] = {0, 0, 0, 0};
        int octetIdx = 0;
        size_t start = 0;

        for (size_t i = 0; i <= ip.size(); i++) {
            if (i == ip.size() || ip[i] == '.') {
                if (octetIdx >= 4) {
                    errorReason = "IP con mas de 4 octetos";
                    return false;
                }
                std::string part = ip.substr(start, i - start);
                if (part.empty() || part.size() > 3) {
                    errorReason = "Octeto de IP vacio o con longitud invalida";
                    return false;
                }
                if (part.size() > 1 && part[0] == '0') {
                    errorReason = "Octeto de IP con ceros a la izquierda";
                    return false;
                }
                for (char c : part) {
                    if (!std::isdigit(static_cast<unsigned char>(c))) {
                        errorReason = "IP contiene caracteres no numericos";
                        return false;
                    }
                }
                int val = std::stoi(part);
                if (val < 0 || val > 255) {
                    errorReason = "Octeto de IP fuera de rango (0-255)";
                    return false;
                }
                octets[octetIdx++] = val;
                start = i + 1;
            }
        }

        if (octetIdx != 4) {
            errorReason = "IP con menos de 4 octetos";
            return false;
        }

        outIpNum = (static_cast<uint32_t>(octets[0]) << 24) |
                   (static_cast<uint32_t>(octets[1]) << 16) |
                   (static_cast<uint32_t>(octets[2]) << 8)  |
                   (static_cast<uint32_t>(octets[3]));
        return true;
    }

    static int monthToInt(const std::string& m) {
        if (m == "Jan") return 1;
        if (m == "Feb") return 2;
        if (m == "Mar") return 3;
        if (m == "Apr") return 4;
        if (m == "May") return 5;
        if (m == "Jun") return 6;
        if (m == "Jul") return 7;
        if (m == "Aug") return 8;
        if (m == "Sep") return 9;
        if (m == "Oct") return 10;
        if (m == "Nov") return 11;
        if (m == "Dec") return 12;
        return -1;
    }

    static bool isLeapYear(int y) {
        return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    }

    static int daysInMonth(int m, int y) {
        switch (m) {
            case 1: case 3: case 5: case 7: case 8: case 10: case 12:
                return 31;
            case 4: case 6: case 9: case 11:
                return 30;
            case 2:
                return isLeapYear(y) ? 29 : 28;
            default:
                return -1;
        }
    }

    static bool parseTime(const std::string& t, int& h, int& min, int& sec, std::string& errorReason) {
        if (t.size() != 8 || t[2] != ':' || t[5] != ':') {
            errorReason = "Formato de hora invalido (esperado HH:MM:SS)";
            return false;
        }
        for (int i : {0, 1, 3, 4, 6, 7}) {
            if (!std::isdigit(static_cast<unsigned char>(t[i]))) {
                errorReason = "Hora contiene caracteres no numericos";
                return false;
            }
        }
        h = std::stoi(t.substr(0, 2));
        min = std::stoi(t.substr(3, 2));
        sec = std::stoi(t.substr(6, 2));

        if (h < 0 || h > 23 || min < 0 || min > 59 || sec < 0 || sec > 59) {
            errorReason = "Hora fuera de rango valido";
            return false;
        }
        return true;
    }

    // Valida y construye el Registro completo
    static bool createValidated(
        const std::string& mStr,
        int d,
        int y,
        const std::string& tStr,
        const std::string& ip,
        const std::string& msg,
        Registro& outReg,
        std::string& errorReason
    ) {
        int mNum = monthToInt(mStr);
        if (mNum == -1) {
            errorReason = "Mes invalido (" + mStr + ")";
            return false;
        }
        if (y < 1970 || y > 2100) {
            errorReason = "Anio fuera de rango razonable";
            return false;
        }
        int maxDays = daysInMonth(mNum, y);
        if (d < 1 || d > maxDays) {
            errorReason = "Dia invalido para el mes/anio indicado";
            return false;
        }

        int h = 0, min = 0, sec = 0;
        if (!parseTime(tStr, h, min, sec, errorReason)) {
            return false;
        }

        uint32_t ipVal = 0;
        if (!parseIPv4(ip, ipVal, errorReason)) {
            return false;
        }

        if (msg.empty()) {
            errorReason = "Mensaje vacio";
            return false;
        }

        outReg.monthStr = mStr;
        outReg.month = mNum;
        outReg.day = d;
        outReg.year = y;
        outReg.timeStr = tStr;
        outReg.hour = h;
        outReg.minute = min;
        outReg.second = sec;
        outReg.ipStr = ip;
        outReg.ipNum = ipVal;
        outReg.message = msg;
        return true;
    }

    // Formato requerido: Nov 13 2024 04:46:01 10.14.14.131 SQL Injection Attempt
    std::string toString() const {
        std::ostringstream oss;
        oss << monthStr << " " << day << " " << year << " "
            << timeStr << " " << ipStr << " " << message;
        return oss.str();
    }

    // Criterio global: IP (numerica) -> Fecha (ano, mes, dia) -> Hora -> Mensaje
    bool operator<(const Registro& other) const {
        if (ipNum != other.ipNum) return ipNum < other.ipNum;
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        if (day != other.day) return day < other.day;
        if (hour != other.hour) return hour < other.hour;
        if (minute != other.minute) return minute < other.minute;
        if (second != other.second) return second < other.second;
        return message < other.message;
    }

    bool operator>(const Registro& other) const {
        return other < *this;
    }

    bool operator==(const Registro& other) const {
        return ipNum == other.ipNum &&
               year == other.year &&
               month == other.month &&
               day == other.day &&
               hour == other.hour &&
               minute == other.minute &&
               second == other.second &&
               message == other.message;
    }

    bool operator!=(const Registro& other) const {
        return !(*this == other);
    }
};

inline std::ostream& operator<<(std::ostream& os, const Registro& reg) {
    os << reg.toString();
    return os;
}

#endif // REGISTRO_H