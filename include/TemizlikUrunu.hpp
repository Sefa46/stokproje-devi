#pragma once

#include "Urun.hpp"

namespace depo {

class TemizlikUrunu : public Urun {
public:
    TemizlikUrunu(std::string barkod, std::string ad, Para fiyat, int stok,
                  int kritikEsik = 5);

    std::string kategori() const override { return "Temizlik"; }
    int kdvYuzde() const override { return 20; }
    bool satilabilirMi(const Tarih& bugun) const override;
    std::string dosyayaYaz() const override;
};

} // namespace depo
