#include "../include/VisualisasiPeta.hpp"

#include <fstream>

#include "../include/RobotOtonom.hpp"
#include "../include/TemplateHalaman.hpp"
#include "../include/Tampilan.hpp"

void VisualisasiPeta::mulaiSkenario(const std::string& judul, const std::string& deskripsi, const PetaGrid2D& petaBaru) {
    Rekaman baru{judul, deskripsi, petaBaru.getLebar(), petaBaru.getTinggi(), {}};
    int idx = -1;
    for (int i = 0; i < static_cast<int>(daftar.size()); i++) if (daftar[i].judul == judul) idx = i;
    if (idx >= 0) {
        daftar[idx] = std::move(baru);
    } else {
        daftar.push_back(std::move(baru));
        idx = static_cast<int>(daftar.size()) - 1;
    }
    aktif = idx;
    peta = &petaBaru;
}

void VisualisasiPeta::selesaiSkenario() {
    aktif = -1;
    peta = nullptr;
}

void VisualisasiPeta::rekam(const std::string& jenis, const std::string& pesan, int baru, const RobotOtonom& robot) {
    if (aktif < 0 || peta == nullptr) return;
    std::string sb = "{";
    sb += "\"t\":" + js(jenis);
    sb += ",\"m\":" + js(pesan);
    sb += ",\"x\":" + std::to_string(robot.getX());
    sb += ",\"y\":" + std::to_string(robot.getY());
    sb += ",\"d\":" + std::to_string(static_cast<int>(robot.getArah()));
    sb += ",\"b\":" + Tampilan::format("%.1f", robot.getPersentaseBaterai());
    sb += ",\"n\":" + std::to_string(baru);
    sb += ",\"c\":" + std::string(robot.isDitutup() ? "0" : "1");
    sb += ",\"g\":[" + std::to_string(peta->getTujuanX()) + "," + std::to_string(peta->getTujuanY()) + "]";
    sb += ",\"k\":" + sel(peta->daftarRintanganDiketahui());
    sb += ",\"a\":" + sel(peta->daftarRintanganAsli());
    sb += ",\"s\":" + teks(robot.getNamaSensor());
    sb += ",\"ac\":" + teks(robot.getNamaAktuator());
    sb += "}";
    daftar[aktif].frame.push_back(sb);
}

bool VisualisasiPeta::simpan(const std::string& lokasi) const {
    std::string data = "[";
    for (size_t i = 0; i < daftar.size(); i++) {
        const Rekaman& r = daftar[i];
        if (i > 0) data += ',';
        data += "{\"judul\":" + js(r.judul);
        data += ",\"deskripsi\":" + js(r.deskripsi);
        data += ",\"w\":" + std::to_string(r.lebar) + ",\"h\":" + std::to_string(r.tinggi);
        data += ",\"frames\":[";
        for (size_t k = 0; k < r.frame.size(); k++) {
            if (k > 0) data += ',';
            data += r.frame[k];
        }
        data += "]}";
    }
    data += ']';
    std::string html = TemplateHalaman::html();
    const std::string penanda = "/*DATA*/";
    for (size_t pos = html.find(penanda); pos != std::string::npos; pos = html.find(penanda, pos + data.size())) {
        html.replace(pos, penanda.size(), data);
    }
    std::ofstream out(lokasi, std::ios::binary);
    if (!out || !(out << html)) {
        Tampilan::peringatan("Gagal menulis " + lokasi);
        return false;
    }
    return true;
}

std::string VisualisasiPeta::sel(const std::vector<Sel>& daftarSel) {
    std::string sb = "[";
    for (size_t i = 0; i < daftarSel.size(); i++) {
        if (i > 0) sb += ',';
        sb += "[" + std::to_string(daftarSel[i].first) + "," + std::to_string(daftarSel[i].second) + "]";
    }
    return sb + "]";
}

std::string VisualisasiPeta::teks(const std::vector<std::string>& daftarTeks) {
    std::string sb = "[";
    for (size_t i = 0; i < daftarTeks.size(); i++) {
        if (i > 0) sb += ',';
        sb += js(daftarTeks[i]);
    }
    return sb + "]";
}

std::string VisualisasiPeta::js(const std::string& s) {
    std::string sb = "\"";
    for (char ch : s) {
        switch (ch) {
            case '"': sb += "\\\""; break;
            case '\\': sb += "\\\\"; break;
            case '\n': sb += "\\n"; break;
            case '\r': break;
            case '<': sb += "\\u003c"; break;
            default: sb += ch;
        }
    }
    return sb + "\"";
}
