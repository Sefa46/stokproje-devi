#pragma once

#include <cstddef>
#include <type_traits>
#include <utility>
#include <vector>

namespace depo {

template <typename Kap, typename Kosul>
auto filtrele(const Kap& kap, Kosul kosul) {
    using ElemanTipi = std::remove_cvref_t<decltype(*kap.begin())>;
    std::vector<ElemanTipi> sonuc;
    for (const auto& eleman : kap) {
        if (kosul(eleman)) {
            sonuc.push_back(eleman);
        }
    }
    return sonuc;
}

template <typename Kap, typename Sonuc, typename Islem>
Sonuc topla(const Kap& kap, Sonuc baslangic, Islem islem) {
    Sonuc biriken = std::move(baslangic);
    for (const auto& eleman : kap) {
        biriken = islem(biriken, eleman);
    }
    return biriken;
}

namespace detay {

template <typename T, typename Karsilastir>
void birlestir(std::vector<T>& dizi, std::vector<T>& tampon,
               std::size_t sol, std::size_t orta, std::size_t sag,
               Karsilastir& karsilastir) {
    std::size_t i = sol;
    std::size_t j = orta;
    std::size_t k = sol;

    while (i < orta && j < sag) {
        if (!karsilastir(dizi[j], dizi[i])) {
            tampon[k++] = std::move(dizi[i++]);
        } else {
            tampon[k++] = std::move(dizi[j++]);
        }
    }
    while (i < orta) {
        tampon[k++] = std::move(dizi[i++]);
    }
    while (j < sag) {
        tampon[k++] = std::move(dizi[j++]);
    }
    for (std::size_t idx = sol; idx < sag; ++idx) {
        dizi[idx] = std::move(tampon[idx]);
    }
}

template <typename T, typename Karsilastir>
void birlestirmeSirala(std::vector<T>& dizi, std::vector<T>& tampon,
                       std::size_t sol, std::size_t sag,
                       Karsilastir& karsilastir) {
    if (sag - sol <= 1) {
        return;
    }
    std::size_t orta = sol + (sag - sol) / 2;
    birlestirmeSirala(dizi, tampon, sol, orta, karsilastir);
    birlestirmeSirala(dizi, tampon, orta, sag, karsilastir);
    birlestir(dizi, tampon, sol, orta, sag, karsilastir);
}

} // namespace detay

// Kararlı (stable) O(n log n) birleştirme sıralaması
template <typename T, typename Karsilastir>
void sirala(std::vector<T>& dizi, Karsilastir karsilastir) {
    if (dizi.size() <= 1) {
        return;
    }
    std::vector<T> tampon(dizi.size());
    detay::birlestirmeSirala(dizi, tampon, 0, dizi.size(), karsilastir);
}

} // namespace depo
