#include "../include/RobotOtonom.hpp"

#include <algorithm>
#include <iostream>

#include "../include/Tampilan.hpp"
#include "../include/VisualisasiPeta.hpp"

RobotOtonom::RobotOtonom(const std::string& nama, int awalX, int awalY, double kapasitasBaterai)
    : nama(nama), x(awalX), y(awalY) {
    jumlahHidup++;
    Tampilan::lifecycle("RobotOtonom " + nama + " DICIPTAKAN");
    this->sasis = std::make_unique<SasisRobot>("SAS-" + nama, 12.5);
    this->baterai = std::make_unique<ModulBaterai>(kapasitasBaterai);
    jejak.insert(std::to_string(x) + "," + std::to_string(y));
}

RobotOtonom::~RobotOtonom() {
    hidup = false;
    jumlahHidup--;
    Tampilan::lifecycle("RobotOtonom " + nama + " DIHANCURKAN");
    rekam("tutup", "Robot dihancurkan: sasis & baterai (komposisi) ikut hancur; "
                   + std::to_string(daftarSensor.size()) + " sensor dan " + std::to_string(daftarAktuator.size())
                   + " aktuator (agregasi) hanya dilepas, tetap hidup", 0);
    sasis.reset();            // komposisi: sasis dihancurkan bersama robot
    baterai.reset();          // komposisi: baterai dihancurkan bersama robot
    daftarSensor.clear();     // hanya melepas pointer
    daftarAktuator.clear();
}

void RobotOtonom::tambahSensor(SensorJarak* s) {
    if (s == nullptr) return;
    daftarSensor.push_back(s);
    rekam("konfig", "Sensor " + s->getNama() + " dipasang (agregasi)", 0);
}

bool RobotOtonom::copotSensor(SensorJarak* s) {
    auto it = std::find(daftarSensor.begin(), daftarSensor.end(), s);
    bool ok = it != daftarSensor.end();
    if (ok) {
        daftarSensor.erase(it);
        Tampilan::info("Sensor " + s->getNama() + " dicopot (objek sensor tetap hidup)");
        rekam("konfig", "Sensor " + s->getNama() + " dicopot (objek tetap hidup)", 0);
    }
    return ok;
}

void RobotOtonom::tambahAktuator(Aktuator* a) {
    if (a == nullptr) return;
    daftarAktuator.push_back(a);
    rekam("konfig", "Aktuator " + a->getNama() + " dipasang (agregasi)", 0);
}

std::vector<std::string> RobotOtonom::getNamaSensor() const {
    std::vector<std::string> n;
    for (const SensorJarak* s : daftarSensor) n.push_back(s->getNama());
    return n;
}

std::vector<std::string> RobotOtonom::getNamaAktuator() const {
    std::vector<std::string> n;
    for (const Aktuator* a : daftarAktuator) n.push_back(a->getNama());
    return n;
}

void RobotOtonom::rekam(const std::string& jenis, const std::string& pesan, int baru) {
    if (perekam != nullptr) perekam->rekam(jenis, pesan, baru, *this);
}

void RobotOtonom::putarKe(Arah tujuan) {
    if (!menyala || tujuan == arah) return;
    arah = tujuan;
    putaran++;
    baterai->gunakan(BIAYA_PUTAR);
    rekam("putar", "Putar menghadap " + namaArah(tujuan), 0);
    periksaBaterai();
}

bool RobotOtonom::bergerak(Arah a, const PetaGrid2D& peta) {
    if (!menyala) return false;
    int nx = x + dxArah(a), ny = y + dyArah(a);
    std::string koordinat = "(" + std::to_string(nx) + "," + std::to_string(ny) + ")";
    if (!peta.dalamBatas(nx, ny)) {
        Tampilan::validasi("Gerak ke " + koordinat + " DITOLAK: di luar batas grid");
        rekam("tolak", "Gerak ke " + koordinat + " ditolak: di luar batas grid", 0);
        return false;
    }
    if (peta.adaRintanganAsli(nx, ny)) {
        Tampilan::validasi("Gerak ke " + koordinat + " DITOLAK: ada rintangan");
        rekam("tolak", "Gerak ke " + koordinat + " ditolak: ada rintangan", 0);
        return false;
    }
    x = nx;
    y = ny;
    langkah++;
    baterai->gunakan(BIAYA_MAJU);
    jejak.insert(std::to_string(x) + "," + std::to_string(y));
    rekam("maju", "Maju ke (" + std::to_string(x) + "," + std::to_string(y) + ")", 0);
    periksaBaterai();
    return true;
}

int RobotOtonom::pindaiSemua(PetaGrid2D& peta) {
    int baru = 0;
    std::vector<std::string> barisSensor;
    std::vector<std::string> barisTemuan;
    for (SensorJarak* s : daftarSensor) {
        s->pindai(peta, x, y, arah);   // dynamic binding
        barisSensor.push_back(Tampilan::format("%-9s %-34s jarak=%.1f m  rintangan=%s",
                s->getNama().c_str(), s->getDeskripsi().c_str(), s->deteksiJarak(),
                s->statusRintangan() ? "ya" : "tidak"));
        if (s->statusRintangan()) {
            for (const auto& [cx, cy] : s->getSelTerdeteksi()) {
                if (peta.catatRintangan(cx, cy)) {
                    baru++;
                    barisTemuan.push_back("rintangan baru dicatat di (" + std::to_string(cx) + ","
                                          + std::to_string(cy) + ") oleh " + s->getNama());
                }
            }
        }
    }
    if (baru > 0) {
        std::string g = Tampilan::s("│", "|");
        Tampilan::peringatan("Pindai di (" + std::to_string(x) + "," + std::to_string(y) + ") menghadap " + simbolArah(arah));
        for (const auto& b : barisSensor) std::cout << "      " << g << ' ' << b << '\n';
        for (const auto& b : barisTemuan) std::cout << "      " << g << ' ' << Tampilan::c(Tampilan::MERAH, b) << '\n';
        std::string gabung;
        for (size_t i = 0; i < barisTemuan.size(); i++) gabung += (i ? "; " : "") + barisTemuan[i];
        rekam("temuan", gabung, baru);
    }
    return baru;
}

bool RobotOtonom::navigasiKeTujuan(PetaGrid2D& peta, const PerencanaJalur& planner) {
    Tampilan::info(nama + " mulai navigasi dari (" + std::to_string(x) + "," + std::to_string(y) + ") ke ("
                   + std::to_string(peta.getTujuanX()) + "," + std::to_string(peta.getTujuanY()) + ")");
    if (daftarSensor.empty()) {
        Tampilan::peringatan("Tidak ada sensor terpasang: robot buta terhadap rintangan");
    }
    for (Aktuator* a : daftarAktuator) {   // polimorfik
        a->aktifkan();
        a->jalankanAksi();
    }
    rekam("mulai", nama + " mulai navigasi ke (" + std::to_string(peta.getTujuanX()) + ","
                   + std::to_string(peta.getTujuanY()) + ")", 0);
    int iterasi = 0;
    int macet = 0;
    while (!(x == peta.getTujuanX() && y == peta.getTujuanY())) {
        if (!menyala) {
            Tampilan::bahaya("Navigasi dihentikan: robot mati (low battery cut-off)");
            rekam("gagal", "Navigasi dihentikan: baterai habis (cut-off)", 0);
            return false;
        }
        if (++iterasi > 500) {
            Tampilan::bahaya("Navigasi dibatalkan: iterasi melebihi batas");
            rekam("gagal", "Navigasi dibatalkan: iterasi melebihi batas", 0);
            return false;
        }
        std::optional<std::vector<Sel>> jalur = planner.cariJalur(peta, x, y);
        if (!jalur || jalur->size() < 2) {
            Tampilan::bahaya("Tidak ada jalur menuju tujuan");
            rekam("gagal", "Tidak ada jalur menuju tujuan", 0);
            return false;
        }
        const Sel next = (*jalur)[1];
        putarKe(arahDari(next.first - x, next.second - y));
        if (!menyala) continue;
        int baru = pindaiSemua(peta);
        if (baru > 0) {
            jumlahReplan++;
            rintanganDitemukan += baru;
            Tampilan::info("Rintangan ditemukan, menghitung ulang jalur (manuver menghindar)");
            if (jumlahReplan == 1) cetakSnapshot(peta);
            continue;
        }
        if (bergerak(arah, peta)) {
            macet = 0;
            if (intervalSnapshot > 0 && langkah % intervalSnapshot == 0) cetakSnapshot(peta);
        } else if (++macet >= 3) {
            Tampilan::bahaya("Robot macet: rintangan tidak terdeteksi sensor");
            rekam("gagal", "Robot macet: rintangan tidak terdeteksi sensor", 0);
            return false;
        }
    }
    for (Aktuator* a : daftarAktuator) a->aksiSampaiTujuan();   // polimorfik
    Tampilan::sukses("Tujuan tercapai di (" + std::to_string(x) + "," + std::to_string(y) + ")");
    rekam("tiba", "Tujuan tercapai di (" + std::to_string(x) + "," + std::to_string(y) + ")", 0);
    return true;
}

void RobotOtonom::cetakSnapshot(const PetaGrid2D& peta) const {
    Tampilan::info("Snapshot | langkah " + std::to_string(langkah) + " | posisi (" + std::to_string(x) + ","
                   + std::to_string(y) + ") " + simbolArah(arah) + " | baterai "
                   + Tampilan::bar(baterai->getPersentase(), 16));
    peta.tampilkan(x, y, arah, jejak);
}

void RobotOtonom::cetakLaporan() const {
    std::string g = Tampilan::s("│", "|");
    std::cout << '\n';
    std::cout << "   " << Tampilan::c(Tampilan::TEBAL, "Laporan misi " + nama) << '\n';
    std::cout << "   " << g << " Posisi akhir        : (" << x << "," << y << ") menghadap " << namaArah(arah) << '\n';
    std::cout << "   " << g << " Langkah / putaran   : " << langkah << " / " << putaran << '\n';
    std::cout << "   " << g << " Replan jalur        : " << jumlahReplan << "x\n";
    std::cout << "   " << g << " Rintangan ditemukan : " << rintanganDitemukan << '\n';
    std::cout << "   " << g << " Energi terpakai     : " << Tampilan::format("%.1f", baterai->getEnergiTerpakai()) << " unit\n";
    std::cout << "   " << g << " Baterai             : " << Tampilan::bar(baterai->getPersentase(), 20) << '\n';
    std::cout << "   " << g << " Status              : "
              << (menyala ? Tampilan::c(Tampilan::HIJAU, "MENYALA") : Tampilan::c(Tampilan::MERAH, "MATI (cut-off)")) << '\n';
}

void RobotOtonom::periksaBaterai() {
    if (baterai->isCutOff() && menyala) {
        menyala = false;
        for (Aktuator* a : daftarAktuator) a->nonaktifkan();   // polimorfik
        Tampilan::bahaya("CUT-OFF! Robot dimatikan pada " + Tampilan::format("%.1f", baterai->getPersentase()) + "%");
        rekam("cutoff", "CUT-OFF! Robot dimatikan pada " + Tampilan::format("%.1f", baterai->getPersentase()) + "%", 0);
    } else if (baterai->isLow() && !peringatanLow) {
        peringatanLow = true;
        Tampilan::peringatan("LOW BATTERY: " + Tampilan::format("%.1f", baterai->getPersentase()) + "%");
        rekam("low", "Peringatan low battery: " + Tampilan::format("%.1f", baterai->getPersentase()) + "%", 0);
    }
}
