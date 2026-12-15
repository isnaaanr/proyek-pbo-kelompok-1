#include "../include/SensorJarak.hpp"

#include <cmath>
#include <stdexcept>

#include "../include/Tampilan.hpp"

SensorJarak::SensorJarak(std::string nama, double jangkauanMaks, int sudutPandang)
    : nama(std::move(nama)), jangkauanMaks(jangkauanMaks), sudutPandang(sudutPandang),
      jarakTerakhir(jangkauanMaks) {
    if (jangkauanMaks <= 0) throw std::invalid_argument("Jangkauan sensor harus > 0");
    if (sudutPandang <= 0 || sudutPandang > 360) throw std::invalid_argument("Sudut pandang 1-360 derajat");
    jumlahHidup++;
    Tampilan::lifecycle("Sensor " + this->nama + " DICIPTAKAN");
}

SensorJarak::~SensorJarak() {
    jumlahHidup--;
    Tampilan::lifecycle("Sensor " + nama + " DIHANCURKAN");
}

double SensorJarak::tembakSinar(const PetaGrid2D& peta, int x, int y, Arah arah) {
    int maksSel = static_cast<int>(std::floor(jangkauanMaks / PetaGrid2D::UKURAN_SEL_M + 1e-9));
    for (int k = 1; k <= maksSel; k++) {
        int cx = x + dxArah(arah) * k;
        int cy = y + dyArah(arah) * k;
        if (!peta.dalamBatas(cx, cy)) break;
        if (peta.adaRintanganAsli(cx, cy)) {
            selTerdeteksi.emplace_back(cx, cy);
            return k * PetaGrid2D::UKURAN_SEL_M;
        }
    }
    return jangkauanMaks;
}

std::string SensorJarak::getDeskripsi() const {
    return getJenis() + " (FOV " + std::to_string(sudutPandang) + " deg, "
           + Tampilan::format("%.1f", jangkauanMaks) + " m)";
}
