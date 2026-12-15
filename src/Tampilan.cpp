#include "../include/Tampilan.hpp"

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <iostream>

#include "../include/AktuatorDasar.hpp"
#include "../include/ModulBaterai.hpp"
#include "../include/RobotOtonom.hpp"
#include "../include/SasisRobot.hpp"
#include "../include/SensorJarak.hpp"

void Tampilan::konfigurasi(bool warnaAktif, bool asciiAktif) {
    warna = warnaAktif;
    ascii = asciiAktif;
}

std::string Tampilan::c(const std::string& kode, const std::string& teks) {
    return warna ? kode + teks + RESET : teks;
}

std::string Tampilan::s(const std::string& unicode, const std::string& asciiAlt) {
    return ascii ? asciiAlt : unicode;
}

std::string Tampilan::ulang(const std::string& teks, int n) {
    std::string hasil;
    for (int i = 0; i < n; i++) hasil += teks;
    return hasil;
}

std::string Tampilan::format(const char* fmt, ...) {
    va_list a1, a2;
    va_start(a1, fmt);
    va_copy(a2, a1);
    int n = std::vsnprintf(nullptr, 0, fmt, a1);
    va_end(a1);
    std::string out(n > 0 ? static_cast<size_t>(n) : 0, '\0');
    if (n > 0) std::vsnprintf(out.data(), static_cast<size_t>(n) + 1, fmt, a2);
    va_end(a2);
    return out;
}

// Mencetak banner judul berbingkai (merah gelap)
void Tampilan::judul(const std::string& teks) {
    int lebar = 66;
    int panjang = static_cast<int>(teks.size());
    int kiri = std::max(0, (lebar - panjang) / 2);
    int kanan = std::max(0, lebar - panjang - kiri);
    std::string sisi = s("║", "|");
    std::cout << '\n';
    std::cout << c(TEBAL + MERAH_TUA, s("╔" + ulang("═", lebar) + "╗", "+" + ulang("=", lebar) + "+")) << '\n';
    std::cout << c(TEBAL + MERAH_TUA, sisi + ulang(" ", kiri) + teks + ulang(" ", kanan) + sisi) << '\n';
    std::cout << c(TEBAL + MERAH_TUA, s("╚" + ulang("═", lebar) + "╝", "+" + ulang("=", lebar) + "+")) << '\n';
}

// Mencetak judul sub-bagian
void Tampilan::bagian(const std::string& teks) {
    std::cout << '\n' << c(TEBAL + BIRU, s("▶ ", ">> ") + teks) << '\n';
}

// Private: pencetak berlabel yang dipakai info/sukses/peringatan/bahaya
void Tampilan::tag(const std::string& label, const std::string& kode, const std::string& pesan) {
    std::cout << "   " << c(kode, "[" + label + "]") << ' ' << pesan << '\n';
}

void Tampilan::info(const std::string& pesan) { tag("INFO", BIRU, pesan); }
void Tampilan::sukses(const std::string& pesan) { tag("OK", HIJAU, pesan); }
void Tampilan::peringatan(const std::string& pesan) { tag("PERINGATAN", KUNING, pesan); }
void Tampilan::bahaya(const std::string& pesan) { tag("BAHAYA", MERAH, pesan); }
void Tampilan::validasi(const std::string& pesan) { tag("Validasi", UNGU, pesan); }
void Tampilan::lifecycle(const std::string& pesan) { tag("Lifecycle", ABU, c(ABU, pesan)); }
void Tampilan::hasil(bool ok, const std::string& pesan) { if (ok) sukses(pesan); else bahaya(pesan); }

// Bilah baterai berwarna: hijau, kuning (low), merah (kritis)
std::string Tampilan::bar(double persen, int lebar) {
    int isi = static_cast<int>(std::lround(std::clamp(persen, 0.0, 100.0) / 100.0 * lebar));
    const std::string& kode = persen > 40 ? HIJAU : (persen > 20 ? KUNING : MERAH);
    std::string batang = ulang(s("█", "#"), isi) + ulang(s("░", "-"), lebar - isi);
    return "[" + c(kode, batang) + "] " + c(kode, format("%5.1f%%", persen));
}

// Mencetak jumlah objek yang masih hidup per kelas
void Tampilan::tabelLifecycle() {
    std::string g = s("│", "|");
    std::cout << "   " << c(TEBAL, "Objek hidup di memori") << '\n';
    std::cout << "   " << g << " RobotOtonom  : " << RobotOtonom::getJumlahHidup() << '\n';
    std::cout << "   " << g << " SasisRobot   : " << SasisRobot::getJumlahHidup() << "   (komposisi)\n";
    std::cout << "   " << g << " ModulBaterai : " << ModulBaterai::getJumlahHidup() << "   (komposisi)\n";
    std::cout << "   " << g << " SensorJarak  : " << SensorJarak::getJumlahHidup() << "   (agregasi)\n";
    std::cout << "   " << g << " Aktuator     : " << AktuatorDasar::getJumlahHidup() << "   (agregasi)\n";
}
