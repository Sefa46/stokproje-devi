#pragma once

#include <stdexcept>
#include <string>

namespace depo {

class DepoHatasi : public std::runtime_error {
public:
    explicit DepoHatasi(const std::string& mesaj) : std::runtime_error(mesaj) {}
};

class UrunBulunamadi : public DepoHatasi {
public:
    explicit UrunBulunamadi(const std::string& barkod)
        : DepoHatasi("Ürün bulunamadı (barkod: " + barkod + ")."),
          barkod_(barkod) {}

    const std::string& barkod() const { return barkod_; }

private:
    std::string barkod_;
};

class YetersizStok : public DepoHatasi {
public:
    YetersizStok(const std::string& barkod, const std::string& urunAdi,
                 int mevcutStok, int istenenMiktar)
        : DepoHatasi("Yetersiz stok: " + urunAdi + " için en çok " +
                     std::to_string(mevcutStok) + " adet çıkılabilir."),
          barkod_(barkod),
          urunAdi_(urunAdi),
          mevcutStok_(mevcutStok),
          istenenMiktar_(istenenMiktar) {}

    const std::string& barkod() const { return barkod_; }
    const std::string& urunAdi() const { return urunAdi_; }
    int mevcutStok() const { return mevcutStok_; }
    int istenenMiktar() const { return istenenMiktar_; }

private:
    std::string barkod_;
    std::string urunAdi_;
    int mevcutStok_;
    int istenenMiktar_;
};

class GecersizVeri : public DepoHatasi {
public:
    explicit GecersizVeri(const std::string& mesaj) : DepoHatasi(mesaj) {}
};

} // namespace depo
