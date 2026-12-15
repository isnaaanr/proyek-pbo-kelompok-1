#include "../include/PerencanaJalur.hpp"

#include <algorithm>
#include <array>
#include <deque>

namespace {
constexpr std::array<std::array<int, 2>, 4> ARAH = {{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}};
}

std::optional<std::vector<Sel>> PerencanaJalur::cariJalur(const PetaGrid2D& peta, int awalX, int awalY) const {
    int w = peta.getLebar(), h = peta.getTinggi();
    std::vector<std::optional<Sel>> induk(static_cast<size_t>(w) * h);
    std::vector<std::vector<bool>> dikunjungi(static_cast<size_t>(w), std::vector<bool>(static_cast<size_t>(h), false));
    std::deque<Sel> antrean;
    antrean.emplace_back(awalX, awalY);
    dikunjungi[awalX][awalY] = true;

    while (!antrean.empty()) {
        Sel cur = antrean.front();
        antrean.pop_front();
        if (cur.first == peta.getTujuanX() && cur.second == peta.getTujuanY()) {
            return susunJalur(induk, cur, w, awalX, awalY);
        }
        for (const auto& d : ARAH) {
            int nx = cur.first + d[0], ny = cur.second + d[1];
            if (peta.dalamBatas(nx, ny) && !dikunjungi[nx][ny] && !peta.diketahuiRintangan(nx, ny)) {
                dikunjungi[nx][ny] = true;
                induk[static_cast<size_t>(ny) * w + nx] = cur;
                antrean.emplace_back(nx, ny);
            }
        }
    }
    return std::nullopt;
}

std::vector<Sel> PerencanaJalur::susunJalur(const std::vector<std::optional<Sel>>& induk, Sel akhir, int w,
                                            int awalX, int awalY) const {
    std::vector<Sel> jalur;
    std::optional<Sel> cur = akhir;
    while (cur) {
        jalur.push_back(*cur);
        if (cur->first == awalX && cur->second == awalY) break;
        cur = induk[static_cast<size_t>(cur->second) * w + cur->first];
    }
    std::reverse(jalur.begin(), jalur.end());
    return jalur;
}
