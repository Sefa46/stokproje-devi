#pragma once

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace depo {

template <typename Anahtar, typename Deger>
class HashTablosu {
    struct Girdi {
        Anahtar anahtar;
        Deger deger;
    };

public:
    explicit HashTablosu(std::size_t baslangicKova = 16)
        : kovalar_(baslangicKova > 0 ? baslangicKova : 16) {}

    void ekle(const Anahtar& anahtar, Deger deger) {
        if ((boyut_ + 1) * 4 > kovalar_.size() * 3) {
            yenidenHashle(kovalar_.size() * 2);
        }
        std::size_t indeks = kovaIndeksi(anahtar);
        for (auto& g : kovalar_[indeks]) {
            if (g.anahtar == anahtar) {
                g.deger = std::move(deger);
                return;
            }
        }
        kovalar_[indeks].push_back(Girdi{anahtar, std::move(deger)});
        ++boyut_;
    }

    Deger* bul(const Anahtar& anahtar) {
        std::size_t indeks = kovaIndeksi(anahtar);
        for (auto& g : kovalar_[indeks]) {
            if (g.anahtar == anahtar) {
                return &g.deger;
            }
        }
        return nullptr;
    }

    const Deger* bul(const Anahtar& anahtar) const {
        std::size_t indeks = kovaIndeksi(anahtar);
        for (const auto& g : kovalar_[indeks]) {
            if (g.anahtar == anahtar) {
                return &g.deger;
            }
        }
        return nullptr;
    }

    bool varMi(const Anahtar& anahtar) const {
        return bul(anahtar) != nullptr;
    }

    bool sil(const Anahtar& anahtar) {
        std::size_t indeks = kovaIndeksi(anahtar);
        auto& kova = kovalar_[indeks];
        for (std::size_t i = 0; i < kova.size(); ++i) {
            if (kova[i].anahtar == anahtar) {
                kova[i] = std::move(kova.back());
                kova.pop_back();
                --boyut_;
                return true;
            }
        }
        return false;
    }

    void temizle() {
        for (auto& kova : kovalar_) {
            kova.clear();
        }
        boyut_ = 0;
    }

    bool bosMu() const { return boyut_ == 0; }
    std::size_t boyut() const { return boyut_; }
    std::size_t kovaSayisi() const { return kovalar_.size(); }

private:
    std::size_t kovaIndeksi(const Anahtar& anahtar) const {
        return std::hash<Anahtar>{}(anahtar) % kovalar_.size();
    }

    void yenidenHashle(std::size_t yeniBoyut) {
        std::vector<std::vector<Girdi>> yeniKovalar(yeniBoyut);
        for (auto& kova : kovalar_) {
            for (auto& g : kova) {
                std::size_t idx = std::hash<Anahtar>{}(g.anahtar) % yeniBoyut;
                yeniKovalar[idx].push_back(std::move(g));
            }
        }
        kovalar_ = std::move(yeniKovalar);
    }

    std::vector<std::vector<Girdi>> kovalar_;
    std::size_t boyut_ = 0;
};

} // namespace depo
