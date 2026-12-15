#pragma once
#include <string>

#include "SensorJarak.hpp"

// Sensor konkret: satu sinar lurus, jangkauan 1,5 m, FOV 15 derajat
class SensorUltrasonik : public SensorJarak {
public:
    // SensorJarak(nama, 1.5, 15): spesifikasi ultrasonik dikirim ke induk (Inheritance)
    explicit SensorUltrasonik(const std::string& nama) : SensorJarak(nama, 1.5, 15) {}

    // Override: hanya satu sinar ke depan (Polimorfisme)
    void pindai(const PetaGrid2D& peta, int x, int y, Arah arah) override {
        resetPembacaan();
        setJarakTerakhir(tembakSinar(peta, x, y, arah));
    }
    // Override: mengembalikan jarak hasil pindai terakhir (Polimorfisme)
    double deteksiJarak() const override { return getJarakTerakhir(); }
    // Override: true bila ada sel terdeteksi (Polimorfisme)
    bool statusRintangan() const override { return !getSelTerdeteksi().empty(); }
    // Override: mengembalikan "Ultrasonik" (Polimorfisme)
    std::string getJenis() const override { return "Ultrasonik"; }
};
