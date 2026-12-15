#include "../include/LenganManipulator.hpp"

#include "../include/Tampilan.hpp"

LenganManipulator::LenganManipulator(const std::string& nama) : AktuatorDasar(nama) {}

bool LenganManipulator::setSudutSendi(int sudut) {
    if (sudut < 0 || sudut > 180) {
        Tampilan::validasi("Sudut " + std::to_string(sudut) + " DITOLAK (batas 0-180)");
        return false;
    }
    this->sudutSendi = sudut;
    return true;
}

void LenganManipulator::jalankanAksi() {
    Tampilan::info("Aktuator " + getNama() + ": lengan siaga pada sudut " + std::to_string(sudutSendi) + " deg");
}

void LenganManipulator::aksiSampaiTujuan() {
    setSudutSendi(90);
    Tampilan::info("Aktuator " + getNama() + ": lengan turun ke " + std::to_string(sudutSendi)
                   + " deg, muatan diletakkan");
}
