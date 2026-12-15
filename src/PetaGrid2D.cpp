#include "../include/PetaGrid2D.hpp"

#include <iostream>
#include <stdexcept>

#include "../include/Tampilan.hpp"

PetaGrid2D::PetaGrid2D(int lebar, int tinggi)
    : lebar(lebar), tinggi(tinggi),
      rintanganAsli(static_cast<size_t>(lebar > 0 ? lebar : 0), std::vector<bool>(static_cast<size_t>(tinggi > 0 ? tinggi : 0), false)),
      rintanganDiketahui(static_cast<size_t>(lebar > 0 ? lebar : 0), std::vector<bool>(static_cast<size_t>(tinggi > 0 ? tinggi : 0), false)),
      tujuanX(lebar - 1), tujuanY(tinggi - 1) {
    if (lebar < 2 || tinggi < 2) {
        throw std::invalid_argument("Ukuran grid minimal 2 x 2");
    }
}

bool PetaGrid2D::dalamBatas(int x, int y) const {
    return x >= 0 && x < lebar && y >= 0 && y < tinggi;
}

bool PetaGrid2D::tambahRintangan(int x, int y) {
    if (!dalamBatas(x, y) || (x == tujuanX && y == tujuanY)) return false;
    rintanganAsli[x][y] = true;
    return true;
}

bool PetaGrid2D::hapusRintangan(int x, int y) {
    if (!dalamBatas(x, y) || !rintanganAsli[x][y]) return false;
    rintanganAsli[x][y] = false;
    rintanganDiketahui[x][y] = false;
    return true;
}

void PetaGrid2D::bersihkanRintangan() {
    for (int xx = 0; xx < lebar; xx++) {
        for (int yy = 0; yy < tinggi; yy++) {
            rintanganAsli[xx][yy] = false;
            rintanganDiketahui[xx][yy] = false;
        }
    }
}

bool PetaGrid2D::setTujuan(int x, int y) {
    if (!dalamBatas(x, y) || rintanganAsli[x][y]) return false;
    tujuanX = x;
    tujuanY = y;
    return true;
}

bool PetaGrid2D::adaRintanganAsli(int x, int y) const {
    return dalamBatas(x, y) && rintanganAsli[x][y];
}

bool PetaGrid2D::diketahuiRintangan(int x, int y) const {
    return dalamBatas(x, y) && rintanganDiketahui[x][y];
}

bool PetaGrid2D::catatRintangan(int x, int y) {
    if (!dalamBatas(x, y) || rintanganDiketahui[x][y]) return false;
    rintanganDiketahui[x][y] = true;
    return true;
}

int PetaGrid2D::hitungRintanganDiketahui() const {
    int n = 0;
    for (const auto& kol : rintanganDiketahui) for (bool b : kol) if (b) n++;
    return n;
}

std::vector<Sel> PetaGrid2D::kumpulkan(const Larik& larik) const {
    std::vector<Sel> hasil;
    for (int xx = 0; xx < lebar; xx++)
        for (int yy = 0; yy < tinggi; yy++)
            if (larik[xx][yy]) hasil.emplace_back(xx, yy);
    return hasil;
}

std::string PetaGrid2D::sel(int x, int y, int rx, int ry, Arah arahRobot,
                            const std::unordered_set<std::string>& jejak) const {
    if (x == rx && y == ry) return Tampilan::c(Tampilan::TEBAL + Tampilan::HIJAU, simbolArah(arahRobot));
    if (x == tujuanX && y == tujuanY) return Tampilan::c(Tampilan::TEBAL + Tampilan::KUNING, Tampilan::s("◆", "G"));
    if (rintanganDiketahui[x][y]) return Tampilan::c(Tampilan::MERAH, Tampilan::s("█", "#"));
    if (rintanganAsli[x][y]) return Tampilan::c(Tampilan::UNGU, Tampilan::s("▒", "?"));
    if (jejak.count(std::to_string(x) + "," + std::to_string(y)) > 0) return Tampilan::c(Tampilan::CYAN, Tampilan::s("•", "*"));
    return Tampilan::c(Tampilan::ABU, Tampilan::s("·", "."));
}

void PetaGrid2D::tampilkan(int robotX, int robotY, Arah arahRobot, const std::unordered_set<std::string>& jejak) const {
    for (int y = tinggi - 1; y >= 0; y--) {
        std::string sb = "   " + Tampilan::c(Tampilan::ABU, Tampilan::format("%2d ", y));
        for (int x = 0; x < lebar; x++) {
            sb += sel(x, y, robotX, robotY, arahRobot, jejak) + ' ';
        }
        std::cout << sb << '\n';
    }
    std::string sumbu = "      ";
    for (int x = 0; x < lebar; x++) sumbu += std::to_string(x % 10) + ' ';
    std::cout << Tampilan::c(Tampilan::ABU, sumbu) << '\n';
    std::cout << "   " << Tampilan::c(Tampilan::HIJAU, simbolArah(arahRobot)) << " robot  "
              << Tampilan::c(Tampilan::KUNING, Tampilan::s("◆", "G")) << " tujuan  "
              << Tampilan::c(Tampilan::MERAH, Tampilan::s("█", "#")) << " rintangan diketahui  "
              << Tampilan::c(Tampilan::UNGU, Tampilan::s("▒", "?")) << " belum diketahui  "
              << Tampilan::c(Tampilan::CYAN, Tampilan::s("•", "*")) << " jejak\n";
}

void PetaGrid2D::tampilkan(int robotX, int robotY) const {
    tampilkan(robotX, robotY, Arah::UTARA, {});
}
