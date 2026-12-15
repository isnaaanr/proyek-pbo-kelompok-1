#pragma once
#include <string>

class Aktuator {
public:
    // Destruktor virtual: objek turunan dihancurkan dengan benar lewat pointer Aktuator
    virtual ~Aktuator() = default;
    // Kontrak: mengambil nama aktuator (Abstraksi)
    virtual const std::string& getNama() const = 0;
    // Kontrak: menyalakan aktuator (Abstraksi)
    virtual void aktifkan() = 0;
    // Kontrak: mematikan aktuator (dipanggil saat cut-off baterai) (Abstraksi)
    virtual void nonaktifkan() = 0;
    // Kontrak: menanyakan status aktif (Abstraksi)
    virtual bool isAktif() const = 0;
    // Kontrak aksi rutin; isinya berbeda: motor memutar roda, lengan siaga (Abstraksi, Polimorfisme)
    virtual void jalankanAksi() = 0;
    // Kontrak aksi saat robot tiba di tujuan (Abstraksi, Polimorfisme)
    virtual void aksiSampaiTujuan() = 0;
};
