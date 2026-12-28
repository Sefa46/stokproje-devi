#pragma once

#include "Hatalar.hpp"

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace depo {

// Varsayılan olarak max-heap: karsilastir(a, b) doğruysa b daha önceliklidir.
template <typename T, typename Karsilastir = std::less<T>>
class Obek {
public:
    explicit Obek(Karsilastir karsilastir = Karsilastir{})
        : karsilastir_(std::move(karsilastir)) {}

    void ekle(T deger) {
        veriler_.push_back(std::move(deger));
        yukariTasi(veriler_.size() - 1);
    }

    void cikar() {
        if (bosMu()) {
            throw GecersizVeri("Boş öbekten eleman çıkarılamaz.");
        }
        veriler_.front() = std::move(veriler_.back());
        veriler_.pop_back();
        if (!veriler_.empty()) {
            asagiTasi(0);
        }
    }

    const T& tepe() const {
        if (bosMu()) {
            throw GecersizVeri("Boş öbeğin tepe elemanı yok.");
        }
        return veriler_.front();
    }

    bool bosMu() const { return veriler_.empty(); }
    std::size_t boyut() const { return veriler_.size(); }

    void temizle() { veriler_.clear(); }

private:
    void yukariTasi(std::size_t indeks) {
        while (indeks > 0) {
            std::size_t ebeveyn = (indeks - 1) / 2;
            if (karsilastir_(veriler_[ebeveyn], veriler_[indeks])) {
                std::swap(veriler_[ebeveyn], veriler_[indeks]);
                indeks = ebeveyn;
            } else {
                break;
            }
        }
    }

    void asagiTasi(std::size_t indeks) {
        std::size_t n = veriler_.size();
        while (true) {
            std::size_t sol = 2 * indeks + 1;
            std::size_t sag = 2 * indeks + 2;
            std::size_t enIyi = indeks;

            if (sol < n && karsilastir_(veriler_[enIyi], veriler_[sol])) {
                enIyi = sol;
            }
            if (sag < n && karsilastir_(veriler_[enIyi], veriler_[sag])) {
                enIyi = sag;
            }
            if (enIyi != indeks) {
                std::swap(veriler_[indeks], veriler_[enIyi]);
                indeks = enIyi;
            } else {
                break;
            }
        }
    }

    std::vector<T> veriler_;
    Karsilastir karsilastir_;
};

} // namespace depo
