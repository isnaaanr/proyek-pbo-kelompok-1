#pragma once
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#include "Arah.hpp"

// Koordinat satu sel grid (x, y)
using Sel = std::pair<int, int>;

// Model arena grid: menyimpan rintangan sebenarnya (ground truth) dan rintangan yang sudah dicatat robot
class PetaGrid2D {
public:
    static constexpr double UKURAN_SEL_M = 0.5;   // 1 sel = 0,5 meter

    // Konstruktor: dua larik rintangan (asli dan yang diketahui robot)
    PetaGrid2D(int lebar, int tinggi);

    int getLebar() const { return lebar; }
    int getTinggi() const { return tinggi; }
    int getTujuanX() const { return tujuanX; }
    int getTujuanY() const { return tujuanY; }

    // Validasi: apakah (x,y) berada di dalam grid (Enkapsulasi)
    bool dalamBatas(int x, int y) const;
    // Memasang rintangan nyata; ditolak bila di luar grid atau tepat di tujuan (Enkapsulasi)
    bool tambahRintangan(int x, int y);
    // Menghapus rintangan nyata (dan catatan robot di sel itu)
    bool hapusRintangan(int x, int y);
    // Mengosongkan semua rintangan nyata dan yang diketahui
    void bersihkanRintangan();
    // Mengubah tujuan; ditolak bila di luar grid atau di atas rintangan (Enkapsulasi)
    bool setTujuan(int x, int y);
    // Kenyataan fisik: dipakai sensor dan pengecekan tabrakan
    bool adaRintanganAsli(int x, int y) const;
    // Pengetahuan robot: dipakai planner BFS
    bool diketahuiRintangan(int x, int y) const;
    // Mencatat rintangan hasil temuan sensor; true bila baru dicatat
    bool catatRintangan(int x, int y);
    // Menghitung jumlah rintangan yang sudah diketahui
    int hitungRintanganDiketahui() const;
    // Mengembalikan salinan daftar koordinat rintangan nyata (untuk visualisasi web) (Enkapsulasi)
    std::vector<Sel> daftarRintanganAsli() const { return kumpulkan(rintanganAsli); }
    // Salinan daftar koordinat rintangan yang diketahui robot (Enkapsulasi)
    std::vector<Sel> daftarRintanganDiketahui() const { return kumpulkan(rintanganDiketahui); }

    // Mencetak peta lengkap dengan sumbu dan legenda
    void tampilkan(int robotX, int robotY, Arah arahRobot, const std::unordered_set<std::string>& jejak) const;
    // Versi singkat: peta awal tanpa jejak
    void tampilkan(int robotX, int robotY) const;

private:
    using Larik = std::vector<std::vector<bool>>;

    int lebar;
    int tinggi;
    Larik rintanganAsli;
    Larik rintanganDiketahui;
    int tujuanX;
    int tujuanY;

    // Method private pembantu: mengubah larik boolean menjadi daftar (x,y) (Enkapsulasi)
    std::vector<Sel> kumpulkan(const Larik& larik) const;
    // Private: pilih simbol satu sel (robot > tujuan > rintangan > jejak)
    std::string sel(int x, int y, int rx, int ry, Arah arahRobot, const std::unordered_set<std::string>& jejak) const;
};
