#pragma once

#include "Urun.hpp"

namespace depo {

class ElektronikUrun : public Urun {
public:
    ElektronikUrun(std::string barkod, std::string ad, Para fiyat, int stok,
                   int garantiAy, int kritikEsik = 5);

    std::string kategori() const override { return "Elektronik"; }
    int kdvYuzde() const override { return 20; }
    bool satilabilirMi(const Tarih& bugun) const override;
    std::string detayMetni() const override;
    std::string dosyayaYaz() const override;

    int garantiAy() const { return garantiAy_; }

private:
    int garantiAy_;
};

} // namespace depo
