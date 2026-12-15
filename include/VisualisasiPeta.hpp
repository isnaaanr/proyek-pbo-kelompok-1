#pragma once
#include <string>
#include <vector>

#include "PetaGrid2D.hpp"

class RobotOtonom;   // deklarasi maju: perekam hanya membaca keadaan robot (Asosiasi)

// Perekam frame simulasi dan penulis berkas simulasi.html
class VisualisasiPeta {
public:
    // Memulai rekaman skenario baru; skenario berjudul sama diganti (Asosiasi)
    void mulaiSkenario(const std::string& judul, const std::string& deskripsi, const PetaGrid2D& peta);
    // Menutup rekaman yang sedang berjalan (Asosiasi)
    void selesaiSkenario();
    // Rekam satu frame: posisi, arah, baterai, dan peta saat ini (Asosiasi)
    void rekam(const std::string& jenis, const std::string& pesan, int baru, const RobotOtonom& robot);
    // Menulis semua rekaman ke satu berkas simulasi.html mandiri
    bool simpan(const std::string& lokasi) const;

private:
    // Rekaman satu skenario: judul, ukuran peta, daftar frame JSON
    struct Rekaman {
        std::string judul;
        std::string deskripsi;
        int lebar;
        int tinggi;
        std::vector<std::string> frame;
    };

    std::vector<Rekaman> daftar;
    int aktif = -1;                       // indeks rekaman yang sedang berjalan
    const PetaGrid2D* peta = nullptr;     // ASOSIASI: peta skenario yang sedang direkam

    // Private: daftar koordinat menjadi JSON (Enkapsulasi)
    static std::string sel(const std::vector<Sel>& daftarSel);
    // Private: daftar teks menjadi JSON (Enkapsulasi)
    static std::string teks(const std::vector<std::string>& daftarTeks);
    // Private: escape string untuk JSON (Enkapsulasi)
    static std::string js(const std::string& s);
};
