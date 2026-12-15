#include "../include/SasisRobot.hpp"

#include <stdexcept>

#include "../include/Tampilan.hpp"

SasisRobot::SasisRobot(std::string idSasis, double massaKg)
    : idSasis(std::move(idSasis)), massaKg(massaKg) {
    if (massaKg <= 0) throw std::invalid_argument("Massa sasis harus > 0");
    jumlahHidup++;
    Tampilan::lifecycle("SasisRobot " + this->idSasis + " DICIPTAKAN");
}

SasisRobot::~SasisRobot() {
    jumlahHidup--;
    Tampilan::lifecycle("SasisRobot " + idSasis + " DIHANCURKAN");
}
