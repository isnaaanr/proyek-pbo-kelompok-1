#pragma once
#include <algorithm>
#include <string>

#include "SensorJarak.hpp"

// Sensor konkret: tiga sinar (depan, kiri, kanan), jangkauan 3 m, FOV 180 derajat
class SensorLiDAR : public SensorJarak {
public:
    // SensorJarak(nama, 3.0, 180): spesifikasi LiDAR dikirim ke induk (Inheritance)
    explicit SensorLiDAR(const std::string& nama) : SensorJarak(nama, 3.0, 180) {}

    // Override: tembak tiga sinar (depan, kiri, kanan), ambil yang terdekat (Polimorfisme)
    void pindai(const PetaGrid2D& peta, int x, int y, Arah arah) override {
        resetPembacaan();
        double depan = tembakSinar(peta, x, y, arah);
        double kiri = tembakSinar(peta, x, y, kiriDari(arah));
        double kanan = tembakSinar(peta, x, y, kananDari(arah));
        setJarakTerakhir(std::min(depan, std::min(kiri, kanan)));
    }
    // Override: jarak hasil pindai terakhir (Polimorfisme)
    double deteksiJarak() const override { return getJarakTerakhir(); }
    // Override: true bila ada sel terdeteksi (Polimorfisme)
    bool statusRintangan() const override { return !getSelTerdeteksi().empty(); }
    // Override: mengembalikan "LiDAR" (Polimorfisme)
    std::string getJenis() const override { return "LiDAR"; }
};
