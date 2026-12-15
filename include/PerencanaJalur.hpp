#pragma once
#include <optional>
#include <vector>

#include "PetaGrid2D.hpp"

// Path planner BFS: mencari jalur terpendek 4 arah dengan menghindari rintangan yang sudah diketahui
class PerencanaJalur {
public:
    // BFS dari posisi robot ke tujuan peta; std::nullopt bila tidak ada jalur (Asosiasi)
    std::optional<std::vector<Sel>> cariJalur(const PetaGrid2D& peta, int awalX, int awalY) const;

private:
    // Method private: menelusuri larik induk dari tujuan ke awal (Enkapsulasi)
    std::vector<Sel> susunJalur(const std::vector<std::optional<Sel>>& induk, Sel akhir, int w,
                                int awalX, int awalY) const;
};
