#pragma once
#include <string>

// Kerangka halaman web simulasi (HTML + CSS + JavaScript)
class TemplateHalaman {
public:
    // Konstruktor dihapus: kelas utilitas tidak boleh diinstansiasi
    TemplateHalaman() = delete;

    // Mengembalikan teks HTML lengkap
    static std::string html();
};
