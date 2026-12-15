#pragma once
#include <string>

#include "AktuatorDasar.hpp"

// Aktuator konkret: lengan dengan sudut sendi 0-180 derajat
class LenganManipulator : public AktuatorDasar {
public:
    // Memanggil AktuatorDasar(nama) untuk konstruktor induk (Inheritance)
    explicit LenganManipulator(const std::string& nama);

    // Setter bervalidasi: hanya menerima 0-180 derajat (Enkapsulasi)
    bool setSudutSendi(int sudut);
    int getSudutSendi() const { return sudutSendi; }

    // Override: lengan siaga pada sudut sekarang (Polimorfisme)
    void jalankanAksi() override;
    // Override: lengan turun ke 90 derajat untuk meletakkan muatan (Polimorfisme)
    void aksiSampaiTujuan() override;

private:
    int sudutSendi = 0;
};
