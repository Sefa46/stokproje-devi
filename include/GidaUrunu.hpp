#pragma once

#include "Urun.hpp"

namespace depo {

class GidaUrunu : public Urun {
public:
    GidaUrunu(std::string barkod, std::string ad, Para fiyat, int stok,
              Tarih skt, int kritikEsik = 5);

    std::string kategori() const override { return "Gıda"; }
    int kdvYuzde() const override { return 10; }
    bool satilabilirMi(const Tarih& bugun) const override;
    std::string detayMetni() const override;
    std::string dosyayaYaz() const override;

    const Tarih& skt() const { return skt_; }

private:
    Tarih skt_;
};

} // namespace depo
