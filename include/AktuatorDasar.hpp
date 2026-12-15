#pragma once
#include <string>

#include "Aktuator.hpp"

// Kelas abstrak penampung logika umum aktuator (nama, status aktif, siklus hidup) agar tidak diulang di Motor dan Lengan
class AktuatorDasar : public Aktuator {
public:
    // Destruktor: dipanggil saat pemilik (Main) melepas objek
    ~AktuatorDasar() override;
    AktuatorDasar(const AktuatorDasar&) = delete;
    AktuatorDasar& operator=(const AktuatorDasar&) = delete;

    // Mengembalikan nama (atribut private const) (Enkapsulasi)
    const std::string& getNama() const override { return nama; }
    // Mengubah status aktif menjadi true
    void aktifkan() override { aktif = true; }
    // Mengubah status aktif menjadi false
    void nonaktifkan() override { aktif = false; }
    // Membaca status aktif
    bool isAktif() const override { return aktif; }

    static int getJumlahHidup() { return jumlahHidup; }

protected:
    // Konstruktor protected: hanya bisa dipanggil turunan lewat AktuatorDasar(nama)
    explicit AktuatorDasar(std::string nama);

private:
    inline static int jumlahHidup = 0;

    const std::string nama;
    bool aktif = false;
};
