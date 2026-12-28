#include "GidaUrunu.hpp"
#include "Hatalar.hpp"

#include <sstream>
#include <utility>

namespace depo {

GidaUrunu::GidaUrunu(std::string barkod, std::string ad, Para fiyat, int stok,
                     Tarih skt, int kritikEsik)
    : Urun(std::move(barkod), std::move(ad), fiyat, stok, kritikEsik),
      skt_(skt) {
    if (!skt_.gecerliMi()) {
        throw GecersizVeri("Geçersiz son kullanma tarihi.");
    }
}

bool GidaUrunu::satilabilirMi(const Tarih& bugun) const {
    return Urun::satilabilirMi(bugun) && bugun <= skt_;
}

std::string GidaUrunu::detayMetni() const {
    std::ostringstream oss;
    oss << "(SKT " << skt_ << ')';
    return oss.str();
}

std::string GidaUrunu::dosyayaYaz() const {
    std::ostringstream oss;
    oss << "GIDA;" << barkod_ << ';' << ad_ << ';' << fiyat_.kurus() << ';'
        << stok_ << ';' << kritikEsik_ << ';'
        << skt_.yil << ';' << skt_.ay << ';' << skt_.gun;
    return oss.str();
}

} // namespace depo
