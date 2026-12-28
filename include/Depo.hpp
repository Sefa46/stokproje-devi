#pragma once

#include "GidaUrunu.hpp"
#include "HashTablosu.hpp"
#include "Kayitlar.hpp"
#include "Kuyruk.hpp"
#include "Para.hpp"
#include "Tarih.hpp"
#include "Urun.hpp"
#include "Yigin.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace depo {

class Depo {
public:
    explicit Depo(Tarih bugun = Tarih{2026, 11, 23});

    Depo(const Depo&) = delete;
    Depo& operator=(const Depo&) = delete;
    Depo(Depo&&) noexcept = default;
    Depo& operator=(Depo&&) noexcept = default;
    ~Depo() = default;

    const Tarih& bugun() const { return bugun_; }
    void tarihAyarla(Tarih yeniTarih);

    void urunEkle(std::unique_ptr<Urun> urun);
    bool urunSil(const std::string& barkod);

    Urun* bul(const std::string& barkod);
    const Urun* bul(const std::string& barkod) const;

    const std::vector<std::unique_ptr<Urun>>& urunler() const { return urunler_; }
    std::size_t urunSayisi() const { return urunler_.size(); }

    void stokGirisi(const std::string& barkod, int miktar);
    void stokCikisi(const std::string& barkod, int miktar);
    StokHareketi geriAl();

    const Yigin<StokHareketi>& gecmis() const { return gecmis_; }

    void siparisVer(const std::string& barkod, int miktar,
                    const std::string& tedarikci = "Genel Tedarikçi");
    Siparis siparisTeslimAl();

    const Kuyruk<Siparis>& bekleyenSiparisler() const { return siparisler_; }

    // Raporlar (Z4, E2, E3, E5)
    std::vector<const Urun*> kritikStokRaporu() const;
    std::vector<const GidaUrunu*> sktYaklasanlar(int gunEsigi = 7) const;
    Para toplamEnvanterDegeri() const;
    std::vector<const Urun*> degereGoreSiraliUrunler() const;
    std::vector<const Urun*> acilSiparisOnceligi() const;
    std::vector<const Urun*> alfabetikKatalog() const;

    // Dosya akışları (E6)
    void dosyayaKaydet(const std::string& dosyaYolu) const;
    void dosyadanYukle(const std::string& dosyaYolu);

    // Örnek veri (Z7)
    void ornekVeriEkle();

private:
    std::vector<const Urun*> urunIsaretcileri() const;

    Tarih bugun_;
    std::vector<std::unique_ptr<Urun>> urunler_;
    HashTablosu<std::string, Urun*> barkodIndeksi_; // Gözlemci işaretçiler (E1)
    Yigin<StokHareketi> gecmis_;                    // Hareket geçmişi (Z5)
    Kuyruk<Siparis> siparisler_;                    // Bekleyen siparişler (Z6)
};

} // namespace depo
