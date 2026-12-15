#pragma once
#include <string>

#include "AktuatorDasar.hpp"

// Aktuator konkret: motor roda DC dengan kecepatan 0-300 rpm
class MotorPenggerakDC : public AktuatorDasar {
public:
    // Memanggil AktuatorDasar(nama), lalu menyetel rpm (Inheritance)
    MotorPenggerakDC(const std::string& nama, int kecepatanRpm);

    // Setter bervalidasi: hanya menerima 0-300 rpm (Enkapsulasi)
    bool setKecepatanRpm(int rpm);
    int getKecepatanRpm() const { return kecepatanRpm; }

    // Override: roda berputar pada rpm yang diatur (Polimorfisme)
    void jalankanAksi() override;
    // Override: roda berhenti saat tiba di tujuan (Polimorfisme)
    void aksiSampaiTujuan() override;

private:
    int kecepatanRpm = 0;
};
