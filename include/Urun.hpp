#pragma once

#include "Para.hpp"
#include "Tarih.hpp"

#include <ostream>
#include <string>

namespace depo {

class Urun {
public:
    Urun(std::string barkod, std::string ad, Para fiyat, int stok, int kritikEsik = 5);
    virtual ~Urun() = default;

    Urun(const Urun&) = delete;
    Urun& operator=(const Urun&) = delete;
    Urun(Urun&&) = delete;
    Urun& operator=(Urun&&) = delete;

    virtual std::string kategori() const = 0;
    virtual int kdvYuzde() const = 0;
    virtual bool satilabilirMi(const Tarih&) const { return stok_ > 0; }
    virtual std::string detayMetni() const { return ""; }
    virtual std::string dosyayaYaz() const = 0;

    const std::string& barkod() const { return barkod_; }
    const std::string& ad() const { return ad_; }
    Para birimFiyat() const { return fiyat_; }
    int stok() const { return stok_; }
    int kritikEsik() const { return kritikEsik_; }

    Para toplamDeger() const { return fiyat_ * stok_; }
    Para kdvDahilFiyat() const;
    bool kritikStoktaMi() const { return stok_ < kritikEsik_; }
    int kritikAcik() const { return kritikEsik_ - stok_; }

    void stokArtir(int miktar);
    void stokAzalt(int miktar);

    friend std::ostream& operator<<(std::ostream& os, const Urun& u);

protected:
    std::string barkod_;
    std::string ad_;
    Para fiyat_;
    int stok_;
    int kritikEsik_;
};

} // namespace depo
