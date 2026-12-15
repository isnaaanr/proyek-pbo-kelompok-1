#pragma once
#include <string>

// Enum arah hadap robot (utara, timur, selatan, barat) beserta vektor geraknya.
// Konsep: Enkapsulasi 
enum class Arah { UTARA = 0, TIMUR = 1, SELATAN = 2, BARAT = 3 };

// Komponen vektor gerak tiap arah
int dxArah(Arah a);
int dyArah(Arah a);
// Simbol panah Unicode atau ASCII sesuai mode tampilan
std::string simbolArah(Arah a);
// Nama enum ("UTARA", dst.) untuk laporan
std::string namaArah(Arah a);
// Arah setelah berbelok 90 derajat ke kiri: (nilai + 3) mod 4
Arah kiriDari(Arah a);
// Arah setelah berbelok 90 derajat ke kanan: (nilai + 1) mod 4
Arah kananDari(Arah a);
// Mengubah selisih koordinat dua sel bertetangga menjadi Arah (melempar std::invalid_argument)
Arah arahDari(int dx, int dy);
