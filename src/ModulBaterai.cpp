#include "../include/ModulBaterai.hpp"

#include <algorithm>
#include <stdexcept>

#include "../include/Tampilan.hpp"

ModulBaterai::ModulBaterai(double kapasitas) : kapasitas(kapasitas), level(kapasitas) {
    if (kapasitas <= 0) throw std::invalid_argument("Kapasitas harus > 0");
    jumlahHidup++;
    Tampilan::lifecycle("ModulBaterai (" + Tampilan::format("%.1f", kapasitas) + " unit) DICIPTAKAN");
}

ModulBaterai::~ModulBaterai() {
    jumlahHidup--;
    Tampilan::lifecycle("ModulBaterai DIHANCURKAN");
}

bool ModulBaterai::gunakan(double jumlah) {
    if (jumlah < 0) return false;
    double sebelum = level;
    level = std::max(0.0, level - jumlah);
    energiTerpakai += sebelum - level;
    return true;
}
