#pragma once
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

#include "Aktuator.hpp"
#include "Arah.hpp"
#include "ModulBaterai.hpp"
#include "PerencanaJalur.hpp"
#include "PetaGrid2D.hpp"
#include "SasisRobot.hpp"
#include "SensorJarak.hpp"

class VisualisasiPeta;   // deklarasi maju: robot hanya memakai pointer (Asosiasi)


// Pengontrol utama: menggabungkan sasis, baterai, sensor, aktuator, peta, dan planner menjadi satu siklus navigasi
class RobotOtonom {
public:
    // Membuat SasisRobot dan ModulBaterai di dalam konstruktor (Komposisi)
    RobotOtonom(const std::string& nama, int awalX, int awalY, double kapasitasBaterai);
    // Destruktor: sasis & baterai ikut hancur, sensor/aktuator hanya dilepas (Komposisi, Agregasi)
    ~RobotOtonom();
    RobotOtonom(const RobotOtonom&) = delete;
    RobotOtonom& operator=(const RobotOtonom&) = delete;

    // Memasang sensor: hanya menyimpan pointer bertipe SensorJarak* (tipe induk) (Agregasi, Polimorfisme)
    void tambahSensor(SensorJarak* s);
    // Membuang pointer sensor dari daftar; objek sensor tetap hidup (Agregasi)
    bool copotSensor(SensorJarak* s);
    // Memasang aktuator lewat tipe interface Aktuator* (Agregasi, Polimorfisme)
    void tambahAktuator(Aktuator* a);
    // Mengatur seberapa sering peta dicetak saat navigasi
    void setIntervalSnapshot(int n) { intervalSnapshot = n < 0 ? 0 : n; }
    // Memasang perekam simulasi (opsional, boleh nullptr) (Asosiasi)
    void setPerekam(VisualisasiPeta* p) { perekam = p; }

    int getX() const { return x; }
    int getY() const { return y; }
    Arah getArah() const { return arah; }
    bool isMenyala() const { return menyala; }
    double getPersentaseBaterai() const { return baterai->getPersentase(); }
    int getJumlahSensor() const { return static_cast<int>(daftarSensor.size()); }
    // Mengembalikan salinan himpunan jejak (Enkapsulasi)
    std::unordered_set<std::string> getJejak() const { return jejak; }
    static int getJumlahHidup() { return jumlahHidup; }
    const std::string& getNama() const { return nama; }
    bool isDitutup() const { return !hidup; }
    // Daftar nama sensor terpasang, dengan memanggil getNama() pada tiap SensorJarak (Polimorfisme)
    std::vector<std::string> getNamaSensor() const;
    // Daftar nama aktuator terpasang lewat interface (Polimorfisme)
    std::vector<std::string> getNamaAktuator() const;

    // Memutar badan menghadap arah tujuan
    void putarKe(Arah tujuan);
    // Bergerak satu sel; ditolak bila keluar grid atau menabrak (Enkapsulasi)
    bool bergerak(Arah a, const PetaGrid2D& peta);
    // Memanggil pindai() pada semua sensor lewat tipe SensorJarak (Polimorfisme, Asosiasi)
    int pindaiSemua(PetaGrid2D& peta);
    // Siklus utama: rencanakan jalur, putar, pindai, maju (Polimorfisme, Asosiasi)
    bool navigasiKeTujuan(PetaGrid2D& peta, const PerencanaJalur& planner);
    // Cetak ringkasan hasil misi
    void cetakLaporan() const;

private:
    inline static int jumlahHidup = 0;
    static constexpr double BIAYA_MAJU = 1.5;
    static constexpr double BIAYA_PUTAR = 0.5;

    std::string nama;
    std::unique_ptr<SasisRobot> sasis;       // KOMPOSISI (kepemilikan eksklusif)
    std::unique_ptr<ModulBaterai> baterai;   // KOMPOSISI (kepemilikan eksklusif)
    std::vector<SensorJarak*> daftarSensor;  // AGREGASI (koleksi heterogen, pointer tak memiliki)
    std::vector<Aktuator*> daftarAktuator;   // AGREGASI (koleksi heterogen, pointer tak memiliki)
    std::unordered_set<std::string> jejak;

    int x;
    int y;
    Arah arah = Arah::UTARA;
    bool menyala = true;
    bool peringatanLow = false;
    bool hidup = true;
    VisualisasiPeta* perekam = nullptr;      // ASOSIASI (opsional): perekam untuk tampilan web

    // statistik misi
    int langkah = 0;
    int putaran = 0;
    int jumlahReplan = 0;
    int rintanganDitemukan = 0;
    int intervalSnapshot = 0;

    // Method private: mengirim satu frame keadaan ke perekam bila terpasang (Asosiasi)
    void rekam(const std::string& jenis, const std::string& pesan, int baru);
    // Method private: mencetak status ringkas dan peta saat ini (Enkapsulasi)
    void cetakSnapshot(const PetaGrid2D& peta) const;
    // Method private: memanggil isCutOff()/isLow() pada baterai (Komposisi, Enkapsulasi)
    void periksaBaterai();
};
