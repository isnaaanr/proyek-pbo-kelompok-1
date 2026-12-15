#pragma once
#include <string>

// PRESENTASI: kelas pembantu tampilan (SRP: hanya urusan keluaran konsol)
// Kelas utilitas pencetak konsol: warna ANSI, banner, label, bilah baterai, tabel objek
// hidup. Konsep: Static, SRP.
class Tampilan {
public:
    inline static const std::string RESET = "\033[0m";
    inline static const std::string TEBAL = "\033[1m";
    inline static const std::string ABU = "\033[90m";
    inline static const std::string MERAH = "\033[91m";
    inline static const std::string HIJAU = "\033[92m";
    inline static const std::string KUNING = "\033[93m";
    inline static const std::string BIRU = "\033[94m";
    inline static const std::string UNGU = "\033[95m";
    inline static const std::string CYAN = "\033[96m";
    inline static const std::string MERAH_TUA = "\033[31m";   // tema merah gelap (banner)

    // Konstruktor dihapus: kelas utilitas tidak boleh diinstansiasi
    Tampilan() = delete;

    // Mengatur mode warna ANSI dan mode simbol ASCII
    static void konfigurasi(bool warnaAktif, bool asciiAktif);
    // Membungkus teks dengan kode warna (diabaikan bila warna dimatikan)
    static std::string c(const std::string& kode, const std::string& teks);
    // Memilih simbol Unicode atau padanan ASCII
    static std::string s(const std::string& unicode, const std::string& asciiAlt);
    // Mengulang teks n kali (padanan String.repeat)
    static std::string ulang(const std::string& teks, int n);
    // Pemformat bergaya printf yang mengembalikan std::string
#if defined(__GNUC__)
    __attribute__((format(printf, 1, 2)))
#endif
    static std::string format(const char* fmt, ...);

    static void judul(const std::string& teks);
    static void bagian(const std::string& teks);
    static void info(const std::string& pesan);
    static void sukses(const std::string& pesan);
    static void peringatan(const std::string& pesan);
    static void bahaya(const std::string& pesan);
    static void validasi(const std::string& pesan);
    static void lifecycle(const std::string& pesan);
    static void hasil(bool ok, const std::string& pesan);
    static std::string bar(double persen, int lebar);
    static void tabelLifecycle();

private:
    inline static bool warna = true;
    inline static bool ascii = false;
    static void tag(const std::string& label, const std::string& kode, const std::string& pesan);
};
