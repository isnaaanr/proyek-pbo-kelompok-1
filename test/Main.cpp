#include <algorithm>
#include <array>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

#include "../include/Arah.hpp"
#include "../include/LenganManipulator.hpp"
#include "../include/MotorPenggerakDC.hpp"
#include "../include/PerencanaJalur.hpp"
#include "../include/PetaGrid2D.hpp"
#include "../include/RobotOtonom.hpp"
#include "../include/SensorJarak.hpp"
#include "../include/SensorLiDAR.hpp"
#include "../include/SensorUltrasonik.hpp"
#include "../include/Tampilan.hpp"
#include "../include/VisualisasiPeta.hpp"


namespace {

// Perekam untuk tampilan web (ASOSIASI: robot mengirim frame ke sini)
VisualisasiPeta web;
bool webAktif = true;

// Mulai merekam skenario untuk tampilan web (Asosiasi)
void mulaiWeb(const std::string& judul, const std::string& deskripsi, const PetaGrid2D& peta) {
    if (webAktif) web.mulaiSkenario(judul, deskripsi, peta);
}

// Memasang perekam ke robot (Asosiasi)
void pasangWeb(RobotOtonom& robot) {
    if (webAktif) robot.setPerekam(&web);
}

// Menyimpan semua rekaman ke simulasi.html
void simpanWeb() {
    if (!webAktif) return;
    web.selesaiSkenario();
    Tampilan::bagian("Tampilan web");
    if (web.simpan("simulasi.html")) {
        Tampilan::sukses("Visualisasi disimpan: simulasi.html (buka dengan klik dua kali di browser)");
    }
}

// Mengubah teks menjadi bilangan bulat; melempar std::invalid_argument / std::out_of_range
int keInt(const std::string& s) {
    size_t pos = 0;
    int v = std::stoi(s, &pos);
    if (pos != s.size()) throw std::invalid_argument(s);
    return v;
}

// Memecah satu baris menjadi token huruf kecil 
std::vector<std::string> bagi(const std::string& baris) {
    std::istringstream iss(baris);
    std::vector<std::string> t;
    std::string kata;
    while (iss >> kata) {
        std::transform(kata.begin(), kata.end(), kata.begin(), [](unsigned char ch) { return std::tolower(ch); });
        t.push_back(kata);
    }
    return t;
}

// SKENARIO 1: navigasi + enkapsulasi + polimorfisme + lifecycle
void skenario1() {
    Tampilan::judul("SKENARIO 1: Navigasi & Deteksi Rintangan");
    PetaGrid2D peta(10, 10);
    for (int yy = 0; yy <= 6; yy++) peta.tambahRintangan(3, yy);
    for (int yy = 3; yy <= 9; yy++) peta.tambahRintangan(6, yy);
    peta.setTujuan(9, 9);
    mulaiWeb("Skenario 1: Navigasi & Rintangan", "Robot AMR-01 menuju (9,9) dengan 14 rintangan tersembunyi; ultrasonik + LiDAR memindai secara polimorfik.", peta);
    Tampilan::bagian("Peta awal (rintangan belum diketahui robot)");
    peta.tampilkan(0, 0);

    // AGREGASI: komponen dibuat DI LUAR robot -> siklus hidup independen (dimiliki Main).
    Tampilan::bagian("Membuat komponen (agregasi: dimiliki Main, bukan robot)");
    auto ultra = std::make_unique<SensorUltrasonik>("US-01");
    auto lidar = std::make_unique<SensorLiDAR>("LIDAR-01");
    auto motor = std::make_unique<MotorPenggerakDC>("Motor-DC", 120);
    auto lengan = std::make_unique<LenganManipulator>("Lengan-1");
    PerencanaJalur planner;

    // ENKAPSULASI: setter menolak nilai di luar batas.
    Tampilan::bagian("Uji validasi enkapsulasi");
    motor->setKecepatanRpm(999);
    lengan->setSudutSendi(250);

    // Blok lingkup: destruktor robot dipanggil otomatis di akhir blok (RAII).
    {
        RobotOtonom robot("AMR-01", 0, 0, 100);
        pasangWeb(robot);
        robot.tambahSensor(ultra.get());
        robot.tambahSensor(lidar.get());
        robot.tambahAktuator(motor.get());
        robot.tambahAktuator(lengan.get());
        robot.setIntervalSnapshot(15);

        Tampilan::bagian("Uji gerak keluar batas grid");
        robot.bergerak(Arah::BARAT, peta);
        robot.bergerak(Arah::SELATAN, peta);

        Tampilan::bagian("Navigasi");
        bool ok = robot.navigasiKeTujuan(peta, planner);
        Tampilan::hasil(ok, std::string("Hasil navigasi: ") + (ok ? "BERHASIL" : "GAGAL"));
        Tampilan::bagian("Peta akhir");
        peta.tampilkan(robot.getX(), robot.getY(), robot.getArah(), robot.getJejak());
        robot.cetakLaporan();

        Tampilan::bagian("Uji pencopotan sensor (agregasi dinamis)");
        robot.copotSensor(ultra.get());
        Tampilan::info("Jumlah sensor terpasang: " + std::to_string(robot.getJumlahSensor()));
    }

    Tampilan::bagian("Bukti siklus hidup: robot sudah keluar scope");
    Tampilan::tabelLifecycle();
    Tampilan::info("Sasis & baterai (KOMPOSISI) ikut hancur; sensor & aktuator (AGREGASI) masih hidup.");

    Tampilan::bagian("Bukti dynamic binding: satu loop, perilaku berbeda");
    std::vector<SensorJarak*> uji{ultra.get(), lidar.get()};   // koleksi heterogen
    for (SensorJarak* s : uji) {
        s->pindai(peta, 4, 6, Arah::UTARA);   // metode yang sama
        Tampilan::info(Tampilan::format("%-9s %-36s jarak=%.1f m rintangan=%s", s->getNama().c_str(),
                s->getDeskripsi().c_str(), s->deteksiJarak(), s->statusRintangan() ? "ya" : "tidak"));   // respons beda
    }

    Tampilan::bagian("Pemilik (Main) membuang komponen agregasi");
    ultra.reset(); lidar.reset(); motor.reset(); lengan.reset();
    Tampilan::tabelLifecycle();
}

// Menampilkan daftar perintah editor
void bantuanEditor() {
    Tampilan::bagian("Perintah editor (peta 10 x 10, koordinat x y mulai dari 0)");
    std::cout << "   tambah x y            pasang rintangan      (singkat: + x y)\n";
    std::cout << "   hapus x y             hapus rintangan       (singkat: - x y)\n";
    std::cout << "   garis x1 y1 x2 y2     pasang deretan rintangan lurus\n";
    std::cout << "   bersih                hapus semua rintangan\n";
    std::cout << "   tujuan x y | mulai x y   ubah tujuan / posisi awal robot\n";
    std::cout << "   sensor ultrasonik|lidar|keduanya\n";
    std::cout << "   jalan                 jalankan robot di peta ini\n";
    std::cout << "   peta | bantuan | selesai\n";
}

// Menyalin peta lalu menjalankan robot kustom (Agregasi)
void jalankanKustom(const PetaGrid2D& peta, const std::array<int, 2>& awal, const std::string& sensor) {
    // Salin rintangan ke peta baru agar pengetahuan robot selalu mulai kosong pada tiap run.
    PetaGrid2D uji(peta.getLebar(), peta.getTinggi());
    for (const auto& [cx, cy] : peta.daftarRintanganAsli()) uji.tambahRintangan(cx, cy);
    uji.setTujuan(peta.getTujuanX(), peta.getTujuanY());
    mulaiWeb("Skenario Kustom (editor manual)", "Rintangan disusun manual oleh pengguna: "
            + std::to_string(uji.daftarRintanganAsli().size()) + " rintangan, sensor " + sensor + ".", uji);
    auto ultra = std::make_unique<SensorUltrasonik>("US-KUSTOM");
    auto lidar = std::make_unique<SensorLiDAR>("LIDAR-KUSTOM");
    auto motor = std::make_unique<MotorPenggerakDC>("Motor-Kustom", 120);
    PerencanaJalur planner;
    {
        RobotOtonom robot("AMR-KUSTOM", awal[0], awal[1], 100);
        pasangWeb(robot);
        if (sensor != "lidar") robot.tambahSensor(ultra.get());
        if (sensor != "ultrasonik") robot.tambahSensor(lidar.get());
        robot.tambahAktuator(motor.get());
        bool ok = robot.navigasiKeTujuan(uji, planner);
        Tampilan::hasil(ok, std::string("Hasil navigasi: ") + (ok ? "BERHASIL" : "GAGAL"));
        uji.tampilkan(robot.getX(), robot.getY(), robot.getArah(), robot.getJejak());
        robot.cetakLaporan();
    }
    ultra.reset(); lidar.reset(); motor.reset();
}

// SKENARIO KUSTOM: rintangan ditambah/dihapus manual oleh pengguna
void skenarioKustom(std::istream& in) {
    Tampilan::judul("EDITOR RINTANGAN MANUAL");
    PetaGrid2D peta(10, 10);
    std::array<int, 2> awal{0, 0};
    std::string sensor = "keduanya";
    bantuanEditor();
    peta.tampilkan(awal[0], awal[1]);
    while (true) {
        std::cout << Tampilan::c(Tampilan::KUNING, " editor > ") << std::flush;
        std::string baris;
        if (!std::getline(in, baris)) return;
        std::vector<std::string> t = bagi(baris);
        if (t.empty()) continue;
        try {
            const std::string& perintah = t[0];
            if (perintah == "tambah" || perintah == "+") {
                bool ok = peta.tambahRintangan(keInt(t.at(1)), keInt(t.at(2)))
                          && !(keInt(t.at(1)) == awal[0] && keInt(t.at(2)) == awal[1]);
                if (ok) Tampilan::sukses("Rintangan dipasang di (" + t[1] + "," + t[2] + ")");
                else Tampilan::validasi("Ditolak: di luar grid, di tujuan, atau di posisi awal robot");
                if (peta.adaRintanganAsli(awal[0], awal[1])) peta.hapusRintangan(awal[0], awal[1]);
            } else if (perintah == "hapus" || perintah == "-") {
                bool ok = peta.hapusRintangan(keInt(t.at(1)), keInt(t.at(2)));
                if (ok) Tampilan::sukses("Rintangan di (" + t[1] + "," + t[2] + ") dihapus");
                else Tampilan::validasi("Tidak ada rintangan di (" + t[1] + "," + t[2] + ")");
            } else if (perintah == "garis") {   // garis horizontal/vertikal: garis x1 y1 x2 y2
                int x1 = keInt(t.at(1)), y1 = keInt(t.at(2));
                int x2 = keInt(t.at(3)), y2 = keInt(t.at(4));
                if (x1 != x2 && y1 != y2) {
                    Tampilan::validasi("Garis harus lurus (x sama atau y sama)");
                } else {
                    int n = 0;
                    for (int xx = std::min(x1, x2); xx <= std::max(x1, x2); xx++)
                        for (int yy = std::min(y1, y2); yy <= std::max(y1, y2); yy++)
                            if ((xx != awal[0] || yy != awal[1]) && peta.tambahRintangan(xx, yy)) n++;
                    Tampilan::sukses(std::to_string(n) + " rintangan dipasang");
                }
            } else if (perintah == "bersih") {
                peta.bersihkanRintangan();
                Tampilan::sukses("Semua rintangan dihapus");
            } else if (perintah == "tujuan") {
                if (peta.setTujuan(keInt(t.at(1)), keInt(t.at(2)))) Tampilan::sukses("Tujuan: (" + t[1] + "," + t[2] + ")");
                else Tampilan::validasi("Tujuan ditolak (di luar grid atau di atas rintangan)");
            } else if (perintah == "mulai") {
                int mx = keInt(t.at(1)), my = keInt(t.at(2));
                if (peta.dalamBatas(mx, my) && !peta.adaRintanganAsli(mx, my)) {
                    awal = {mx, my};
                    Tampilan::sukses("Posisi awal: (" + std::to_string(mx) + "," + std::to_string(my) + ")");
                } else {
                    Tampilan::validasi("Posisi awal ditolak (di luar grid atau di atas rintangan)");
                }
            } else if (perintah == "sensor") {
                const std::string& pilihan = t.at(1);
                if (pilihan == "ultrasonik" || pilihan == "lidar" || pilihan == "keduanya") {
                    sensor = pilihan;
                    Tampilan::sukses("Sensor: " + sensor);
                } else {
                    Tampilan::validasi("Pilihan: ultrasonik | lidar | keduanya");
                }
            } else if (perintah == "peta") {
                peta.tampilkan(awal[0], awal[1]);
            } else if (perintah == "bantuan") {
                bantuanEditor();
            } else if (perintah == "jalan") {
                jalankanKustom(peta, awal, sensor);
            } else if (perintah == "selesai") {
                return;
            } else {
                Tampilan::peringatan("Perintah tidak dikenal. Ketik 'bantuan'.");
            }
        } catch (const std::invalid_argument&) {
            Tampilan::validasi("Format salah. Ketik 'bantuan' untuk contoh.");
        } catch (const std::out_of_range&) {
            Tampilan::validasi("Format salah. Ketik 'bantuan' untuk contoh.");
        }
        if (t[0] != "jalan" && t[0] != "bantuan" && t[0] != "peta") peta.tampilkan(awal[0], awal[1]);
    }
}

// SKENARIO 2: low battery & cut-off
void skenario2() {
    Tampilan::judul("SKENARIO 2: Low Battery & Cut-Off");
    PetaGrid2D peta(10, 10);
    peta.tambahRintangan(2, 2);
    mulaiWeb("Skenario 2: Low Battery & Cut-Off", "Baterai sengaja kecil (15 unit): peringatan low battery pada 20%, robot mati otomatis pada 10%.", peta);
    auto lidar = std::make_unique<SensorLiDAR>("LIDAR-02");
    auto motor = std::make_unique<MotorPenggerakDC>("Motor-DC2", 120);
    PerencanaJalur planner;

    {
        RobotOtonom robot("AMR-02", 0, 0, 15);   // baterai sengaja kecil
        pasangWeb(robot);
        robot.tambahSensor(lidar.get());
        robot.tambahAktuator(motor.get());
        bool ok = robot.navigasiKeTujuan(peta, planner);
        Tampilan::hasil(ok, std::string("Hasil navigasi: ") + (ok ? "BERHASIL" : "GAGAL (baterai habis)"));
        robot.cetakLaporan();
    }
    Tampilan::bagian("Bukti siklus hidup");
    lidar.reset(); motor.reset();
    Tampilan::tabelLifecycle();
}

// SKENARIO 3: varian robot & konfigurasi ulang saat runtime
void skenario3() {
    Tampilan::judul("SKENARIO 3: Varian Robot & Konfigurasi Ulang");
    PetaGrid2D peta(8, 8);
    for (int xx = 0; xx <= 5; xx++) peta.tambahRintangan(xx, 3);   // tembok horizontal, celah di kanan
    peta.setTujuan(7, 7);
    mulaiWeb("Skenario 3: Varian & Konfigurasi Ulang", "Misi 1 dengan sensor ultrasonik saja, lalu sensor/aktuator diganti saat runtime untuk misi 2.", peta);

    auto ultra = std::make_unique<SensorUltrasonik>("US-LITE");
    auto lidar = std::make_unique<SensorLiDAR>("LIDAR-PRO");
    auto motor = std::make_unique<MotorPenggerakDC>("Motor-Lite", 90);
    auto lengan = std::make_unique<LenganManipulator>("Lengan-Pro");
    PerencanaJalur planner;

    {
        RobotOtonom robot("AMR-LITE", 0, 0, 100);
        pasangWeb(robot);
        Tampilan::bagian("Misi 1: varian ringan (ultrasonik saja, tanpa lengan)");
        robot.tambahSensor(ultra.get());
        robot.tambahAktuator(motor.get());
        bool ok1 = robot.navigasiKeTujuan(peta, planner);
        Tampilan::hasil(ok1, std::string("Misi 1: ") + (ok1 ? "BERHASIL" : "GAGAL"));

        Tampilan::bagian("Konfigurasi ulang -> varian PRO (copot ultrasonik, pasang LiDAR + lengan)");
        robot.copotSensor(ultra.get());
        robot.tambahSensor(lidar.get());
        robot.tambahAktuator(lengan.get());
        peta.setTujuan(0, 7);
        for (int yy = 5; yy <= 7; yy++) peta.tambahRintangan(4, yy);   // rintangan baru di jalur misi 2

        Tampilan::bagian("Misi 2: tujuan baru (0,7) dengan konfigurasi baru");
        bool ok2 = robot.navigasiKeTujuan(peta, planner);
        Tampilan::hasil(ok2, std::string("Misi 2: ") + (ok2 ? "BERHASIL" : "GAGAL"));
        peta.tampilkan(robot.getX(), robot.getY(), robot.getArah(), robot.getJejak());
        robot.cetakLaporan();
    }
    Tampilan::bagian("Pemilik membuang komponen");
    ultra.reset(); lidar.reset(); motor.reset(); lengan.reset();
    Tampilan::tabelLifecycle();
}

// Menjalankan skenario 1, 2, 3 berurutan
void jalankanSemua() {
    skenario1();
    skenario2();
    skenario3();
    simpanWeb();
    Tampilan::judul("SELESAI");
}

// Menu interaktif konsol 
void jalankanMenu() {
    while (true) {
        std::cout << '\n';
        std::cout << Tampilan::c(Tampilan::TEBAL, " MENU UTAMA") << '\n';
        std::cout << "  1) Skenario 1 - Navigasi, deteksi rintangan polimorfik, manuver\n";
        std::cout << "  2) Skenario 2 - Low battery & cut-off\n";
        std::cout << "  3) Skenario 3 - Konfigurasi ulang varian robot (agregasi dinamis)\n";
        std::cout << "  4) Jalankan semua skenario\n";
        std::cout << "  5) Editor rintangan manual (tambah/hapus rintangan, lalu jalankan robot)\n";
        std::cout << "  0) Keluar\n";
        std::cout << Tampilan::c(Tampilan::ABU, "  (setiap skenario juga menyimpan simulasi.html untuk dibuka di browser)") << '\n';
        std::cout << Tampilan::c(Tampilan::KUNING, " Pilih > ") << std::flush;
        std::string baris;
        if (!std::getline(std::cin, baris)) return;
        // padanan trim(): buang spasi di awal dan akhir baris
        size_t awalTeks = baris.find_first_not_of(" \t\r\n");
        size_t akhirTeks = baris.find_last_not_of(" \t\r\n");
        std::string pilihan = awalTeks == std::string::npos ? "" : baris.substr(awalTeks, akhirTeks - awalTeks + 1);
        if (pilihan == "1") { skenario1(); simpanWeb(); }
        else if (pilihan == "2") { skenario2(); simpanWeb(); }
        else if (pilihan == "3") { skenario3(); simpanWeb(); }
        else if (pilihan == "4") { jalankanSemua(); }
        else if (pilihan == "5") { skenarioKustom(std::cin); simpanWeb(); }
        else if (pilihan == "0") { std::cout << " Sampai jumpa!\n"; return; }
        else Tampilan::peringatan("Pilihan tidak dikenal.");
    }
}

}  

// Titik masuk: atur tampilan
int main(int argc, char* argv[]) {
    std::vector<std::string> opsi(argv + 1, argv + argc);
    auto ada = [&opsi](const std::string& s) { return std::find(opsi.begin(), opsi.end(), s) != opsi.end(); };
    bool ascii = ada("--ascii");
    bool warna = !ascii && !ada("--no-color") && std::getenv("NO_COLOR") == nullptr;
    Tampilan::konfigurasi(warna, ascii);
    webAktif = !ada("--no-web");
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode)) SetConsoleMode(h, mode | 0x0004);
#endif

    Tampilan::judul("SISTEM NAVIGASI & KENDALI ROBOT OTONOM (AMR)");
    if (ada("semua")) {
        jalankanSemua();
    } else {
        jalankanMenu();
    }
    return 0;
}
