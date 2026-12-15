#pragma once
#include <string>

// KOMPOSISI: bagian yang lahir & mati bersama RobotOtonom
// Rangka fisik robot (id dan massa)
class SasisRobot {
public:
    // Konstruktor berparameter; massa harus > 0 (Komposisi)
    SasisRobot(std::string idSasis, double massaKg);
    // Destruktor: mencatat bahwa sasis dihancurkan (dipanggil saat RobotOtonom dihancurkan)
    ~SasisRobot();
    SasisRobot(const SasisRobot&) = delete;
    SasisRobot& operator=(const SasisRobot&) = delete;

    static int getJumlahHidup() { return jumlahHidup; }
    const std::string& getIdSasis() const { return idSasis; }
    double getMassaKg() const { return massaKg; }

private:
    inline static int jumlahHidup = 0;

    const std::string idSasis;
    const double massaKg;
};
