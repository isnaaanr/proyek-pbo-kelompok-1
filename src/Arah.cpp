#include "../include/Arah.hpp"

#include <stdexcept>

#include "../include/Tampilan.hpp"

namespace {
struct DataArah { int dx; int dy; const char* uni; const char* ascii; const char* nama; };
const DataArah TABEL[4] = {
    {0, 1, "▲", "^", "UTARA"},
    {1, 0, "►", ">", "TIMUR"},
    {0, -1, "▼", "v", "SELATAN"},
    {-1, 0, "◄", "<", "BARAT"},
};
const DataArah& data(Arah a) { return TABEL[static_cast<int>(a)]; }
}  

int dxArah(Arah a) { return data(a).dx; }
int dyArah(Arah a) { return data(a).dy; }
std::string simbolArah(Arah a) { return Tampilan::s(data(a).uni, data(a).ascii); }
std::string namaArah(Arah a) { return data(a).nama; }
Arah kiriDari(Arah a) { return static_cast<Arah>((static_cast<int>(a) + 3) % 4); }
Arah kananDari(Arah a) { return static_cast<Arah>((static_cast<int>(a) + 1) % 4); }

Arah arahDari(int dx, int dy) {
    for (int i = 0; i < 4; i++) {
        if (TABEL[i].dx == dx && TABEL[i].dy == dy) return static_cast<Arah>(i);
    }
    throw std::invalid_argument("Selisih bukan sel bertetangga: " + std::to_string(dx) + "," + std::to_string(dy));
}
