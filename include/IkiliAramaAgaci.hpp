#pragma once

#include <cstddef>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

namespace depo {

template <typename T, typename Karsilastir = std::less<T>>
class IkiliAramaAgaci {
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum> sol;
        std::unique_ptr<Dugum> sag;
    };

public:
    explicit IkiliAramaAgaci(Karsilastir karsilastir = Karsilastir{})
        : karsilastir_(std::move(karsilastir)) {}

    IkiliAramaAgaci(const IkiliAramaAgaci&) = delete;
    IkiliAramaAgaci& operator=(const IkiliAramaAgaci&) = delete;
    IkiliAramaAgaci(IkiliAramaAgaci&&) noexcept = default;
    IkiliAramaAgaci& operator=(IkiliAramaAgaci&&) noexcept = default;
    ~IkiliAramaAgaci() = default;

    void ekle(T deger) {
        auto yeni = std::make_unique<Dugum>(Dugum{std::move(deger), nullptr, nullptr});
        if (!kok_) {
            kok_ = std::move(yeni);
            ++boyut_;
            return;
        }
        Dugum* guncel = kok_.get();
        while (true) {
            if (karsilastir_(yeni->deger, guncel->deger)) {
                if (!guncel->sol) {
                    guncel->sol = std::move(yeni);
                    break;
                }
                guncel = guncel->sol.get();
            } else {
                if (!guncel->sag) {
                    guncel->sag = std::move(yeni);
                    break;
                }
                guncel = guncel->sag.get();
            }
        }
        ++boyut_;
    }

    template <typename Ziyaretci>
    void icSiraGez(Ziyaretci&& ziyaret) const {
        icSiraYardimci(kok_.get(), ziyaret);
    }

    std::vector<T> siraliListe() const {
        std::vector<T> sonuc;
        sonuc.reserve(boyut_);
        icSiraGez([&sonuc](const T& eleman) {
            sonuc.push_back(eleman);
        });
        return sonuc;
    }

    bool bosMu() const { return boyut_ == 0; }
    std::size_t boyut() const { return boyut_; }

    void temizle() {
        kok_.reset();
        boyut_ = 0;
    }

private:
    template <typename Ziyaretci>
    static void icSiraYardimci(const Dugum* dugum, Ziyaretci&& ziyaret) {
        if (!dugum) {
            return;
        }
        icSiraYardimci(dugum->sol.get(), ziyaret);
        ziyaret(dugum->deger);
        icSiraYardimci(dugum->sag.get(), ziyaret);
    }

    std::unique_ptr<Dugum> kok_;
    Karsilastir karsilastir_;
    std::size_t boyut_ = 0;
};

} // namespace depo
