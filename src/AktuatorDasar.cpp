#include "../include/AktuatorDasar.hpp"

#include "../include/Tampilan.hpp"

AktuatorDasar::AktuatorDasar(std::string nama) : nama(std::move(nama)) {
    jumlahHidup++;
    Tampilan::lifecycle("Aktuator " + this->nama + " DICIPTAKAN");
}

AktuatorDasar::~AktuatorDasar() {
    jumlahHidup--;
    Tampilan::lifecycle("Aktuator " + nama + " DIHANCURKAN");
}
