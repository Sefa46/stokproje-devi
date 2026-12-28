#include "TemizlikUrunu.hpp"

#include <sstream>
#include <utility>

namespace depo {

TemizlikUrunu::TemizlikUrunu(std::string barkod, std::string ad, Para fiyat, int stok,
                             int kritikEsik)
    : Urun(std::move(barkod), std::move(ad), fiyat, stok, kritikEsik) {}

bool TemizlikUrunu::satilabilirMi(const Tarih& bugun) const {
    return Urun::satilabilirMi(bugun);
}

std::string TemizlikUrunu::dosyayaYaz() const {
    std::ostringstream oss;
    oss << "TEMIZLIK;" << barkod_ << ';' << ad_ << ';' << fiyat_.kurus() << ';'
        << stok_ << ';' << kritikEsik_;
    return oss.str();
}

} // namespace depo
