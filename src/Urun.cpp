#include "Urun.hpp"
#include "Hatalar.hpp"

#include <iomanip>
#include <utility>

namespace depo {

Urun::Urun(std::string barkod, std::string ad, Para fiyat, int stok, int kritikEsik)
    : barkod_(std::move(barkod)),
      ad_(std::move(ad)),
      fiyat_(fiyat),
      stok_(stok),
      kritikEsik_(kritikEsik) {
    if (barkod_.empty()) {
        throw GecersizVeri("Barkod boş olamaz.");
    }
    if (ad_.empty()) {
        throw GecersizVeri("Ürün adı boş olamaz.");
    }
    if (barkod_.find(';') != std::string::npos || ad_.find(';') != std::string::npos) {
        throw GecersizVeri("Barkod ve ürün adında ';' karakteri kullanılamaz.");
    }
    if (fiyat_.kurus() < 0) {
        throw GecersizVeri("Birim fiyat negatif olamaz.");
    }
    if (stok_ < 0) {
        throw GecersizVeri("Stok miktarı negatif olamaz.");
    }
    if (kritikEsik_ < 0) {
        throw GecersizVeri("Kritik stok eşiği negatif olamaz.");
    }
}

Para Urun::kdvDahilFiyat() const {
    long long kurus = (fiyat_.kurus() * (100 + kdvYuzde()) + 50) / 100;
    return Para(kurus);
}

void Urun::stokArtir(int miktar) {
    if (miktar <= 0) {
        throw GecersizVeri("Stok giriş miktarı pozitif olmalıdır.");
    }
    stok_ += miktar;
}

void Urun::stokAzalt(int miktar) {
    if (miktar <= 0) {
        throw GecersizVeri("Stok çıkış miktarı pozitif olmalıdır.");
    }
    if (miktar > stok_) {
        throw YetersizStok(barkod_, ad_, stok_, miktar);
    }
    stok_ -= miktar;
}

std::ostream& operator<<(std::ostream& os, const Urun& u) {
    os << '[' << u.kategori() << "] "
       << u.barkod_ << "  "
       << u.ad_ << "  "
       << u.fiyat_ << "  stok " << u.stok_;
    std::string detay = u.detayMetni();
    if (!detay.empty()) {
        os << ' ' << detay;
    }
    return os;
}

} // namespace depo
