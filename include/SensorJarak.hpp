#pragma once
#include <string>
#include <vector>

#include "Arah.hpp"
#include "PetaGrid2D.hpp"

// Kelas abstrak sensor: menyimpan data dan logika umum (tembakSinar), menetapkan kontrak method untuk turunan
class SensorJarak {
public:
    // Destruktor virtual: mencatat sensor dihancurkan oleh pemiliknya (Agregasi)
    virtual ~SensorJarak();
    SensorJarak(const SensorJarak&) = delete;
    SensorJarak& operator=(const SensorJarak&) = delete;

    // Method abstract (pure virtual): cara memindai ditentukan masing-masing turunan (Abstraksi, Polimorfisme)
    virtual void pindai(const PetaGrid2D& peta, int x, int y, Arah arah) = 0;
    // Method abstract: jarak terdekat ke rintangan (meter) (Abstraksi)
    virtual double deteksiJarak() const = 0;
    // Method abstract: ada rintangan dalam jangkauan atau tidak (Abstraksi)
    virtual bool statusRintangan() const = 0;
    // Method abstract: nama jenis sensor (Abstraksi)
    virtual std::string getJenis() const = 0;

    // Salinan daftar sel terdeteksi (Enkapsulasi)
    std::vector<Sel> getSelTerdeteksi() const { return selTerdeteksi; }
    const std::string& getNama() const { return nama; }
    double getJangkauanMaks() const { return jangkauanMaks; }
    int getSudutPandang() const { return sudutPandang; }

    // Menyusun deskripsi dengan memanggil getJenis() yang abstrak (Polimorfisme)
    std::string getDeskripsi() const;

    static int getJumlahHidup() { return jumlahHidup; }

protected:
    // Konstruktor protected: memvalidasi jangkauan > 0 (Enkapsulasi)
    SensorJarak(std::string nama, double jangkauanMaks, int sudutPandang);

    // Logika umum: menembak satu sinar lurus (Inheritance)
    double tembakSinar(const PetaGrid2D& peta, int x, int y, Arah arah);
    // Method protected: mengosongkan hasil pindai sebelumnya (Enkapsulasi)
    void resetPembacaan() { selTerdeteksi.clear(); }
    // Method protected: menyimpan jarak hasil pindai (Enkapsulasi)
    void setJarakTerakhir(double jarak) { jarakTerakhir = jarak; }
    double getJarakTerakhir() const { return jarakTerakhir; }

private:
    inline static int jumlahHidup = 0;

    const std::string nama;
    const double jangkauanMaks;   // meter
    const int sudutPandang;       // derajat
    std::vector<Sel> selTerdeteksi;
    double jarakTerakhir;
};
