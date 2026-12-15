#include "../include/MotorPenggerakDC.hpp"

#include "../include/Tampilan.hpp"

MotorPenggerakDC::MotorPenggerakDC(const std::string& nama, int kecepatanRpm) : AktuatorDasar(nama) {
    if (!setKecepatanRpm(kecepatanRpm)) {
        this->kecepatanRpm = 60;
    }
}

bool MotorPenggerakDC::setKecepatanRpm(int rpm) {
    if (rpm < 0 || rpm > 300) {
        Tampilan::validasi("Kecepatan " + std::to_string(rpm) + " rpm DITOLAK (batas 0-300)");
        return false;
    }
    this->kecepatanRpm = rpm;
    return true;
}

void MotorPenggerakDC::jalankanAksi() {
    Tampilan::info("Aktuator " + getNama() + ": roda berputar " + std::to_string(kecepatanRpm) + " rpm"
                   + (isAktif() ? "" : " (nonaktif)"));
}

void MotorPenggerakDC::aksiSampaiTujuan() {
    Tampilan::info("Aktuator " + getNama() + ": roda BERHENTI (0 rpm)");
}
