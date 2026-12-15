#pragma once

// Penyimpan daya: level, persentase, status low (<=20%) dan cut-off (<=10%)
class ModulBaterai {
public:
    static constexpr double BATAS_LOW_PERSEN = 20.0;
    static constexpr double BATAS_CUTOFF_PERSEN = 10.0;

    // Membuat baterai penuh; kapasitas harus > 0 (Komposisi)
    explicit ModulBaterai(double kapasitas);
    // Destruktor: dipanggil saat RobotOtonom dihancurkan (Komposisi)
    ~ModulBaterai();
    ModulBaterai(const ModulBaterai&) = delete;
    ModulBaterai& operator=(const ModulBaterai&) = delete;

    // Mengurangi daya: jumlah negatif ditolak (Enkapsulasi)
    bool gunakan(double jumlah);

    double getPersentase() const { return level / kapasitas * 100.0; }
    double getEnergiTerpakai() const { return energiTerpakai; }
    bool isLow() const { return getPersentase() <= BATAS_LOW_PERSEN; }
    bool isCutOff() const { return getPersentase() <= BATAS_CUTOFF_PERSEN; }

    static int getJumlahHidup() { return jumlahHidup; }

private:
    inline static int jumlahHidup = 0;

    const double kapasitas;
    double level;
    double energiTerpakai = 0;
};
