#include "ElektronikUrun.hpp"
#include "Hatalar.hpp"

#include <sstream>
#include <utility>

namespace depo {

ElektronikUrun::ElektronikUrun(std::string barkod, std::string ad, Para fiyat, int stok,
                               int garantiAy, int kritikEsik)
    : Urun(std::move(barkod), std::move(ad), fiyat, stok, kritikEsik),
      garantiAy_(garantiAy) {
    if (garantiAy_ < 0) {
        throw GecersizVeri("Garanti süresi negatif olamaz.");
    }
}

bool ElektronikUrun::satilabilirMi(const Tarih& bugun) const {
    return Urun::satilabilirMi(bugun);
}

std::string ElektronikUrun::detayMetni() const {
    return "(garanti " + std::to_string(garantiAy_) + " ay)";
}

std::string ElektronikUrun::dosyayaYaz() const {
    std::ostringstream oss;
    oss << "ELEKTRONIK;" << barkod_ << ';' << ad_ << ';' << fiyat_.kurus() << ';'
        << stok_ << ';' << kritikEsik_ << ';' << garantiAy_;
    return oss.str();
}

} // namespace depo
