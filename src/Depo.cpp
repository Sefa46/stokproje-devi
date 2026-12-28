#include "Depo.hpp"

#include "Algoritmalar.hpp"
#include "ElektronikUrun.hpp"
#include "GidaUrunu.hpp"
#include "Hatalar.hpp"
#include "IkiliAramaAgaci.hpp"
#include "Obek.hpp"
#include "TemizlikUrunu.hpp"

#include <fstream>
#include <sstream>
#include <utility>

namespace depo {

namespace {

std::vector<std::string> satiriBol(const std::string& satir, char ayrac) {
    std::vector<std::string> parcalar;
    std::stringstream ss(satir);
    std::string parca;
    while (std::getline(ss, parca, ayrac)) {
        parcalar.push_back(parca);
    }
    if (!satir.empty() && satir.back() == ayrac) {
        parcalar.emplace_back();
    }
    return parcalar;
}

int tamSayiCevir(const std::string& metin, const std::string& alanAdi) {
    try {
        std::size_t konum = 0;
        int deger = std::stoi(metin, &konum);
        if (konum != metin.size()) {
            throw GecersizVeri("Geçersiz tamsayı değeri: " + alanAdi);
        }
        return deger;
    } catch (const GecersizVeri&) {
        throw;
    } catch (...) {
        throw GecersizVeri("Geçersiz tamsayı değeri: " + alanAdi);
    }
}

long long uzunSayiCevir(const std::string& metin, const std::string& alanAdi) {
    try {
        std::size_t konum = 0;
        long long deger = std::stoll(metin, &konum);
        if (konum != metin.size()) {
            throw GecersizVeri("Geçersiz tutar değeri: " + alanAdi);
        }
        return deger;
    } catch (const GecersizVeri&) {
        throw;
    } catch (...) {
        throw GecersizVeri("Geçersiz tutar değeri: " + alanAdi);
    }
}

} // namespace

Depo::Depo(Tarih bugun) : bugun_(bugun) {
    if (!bugun_.gecerliMi()) {
        throw GecersizVeri("Geçersiz başlangıç tarihi.");
    }
}

void Depo::tarihAyarla(Tarih yeniTarih) {
    if (!yeniTarih.gecerliMi()) {
        throw GecersizVeri("Geçersiz tarih.");
    }
    bugun_ = yeniTarih;
}

void Depo::urunEkle(std::unique_ptr<Urun> urun) {
    if (!urun) {
        throw GecersizVeri("Boş ürün eklenemez.");
    }
    const std::string barkod = urun->barkod();
    if (barkodIndeksi_.varMi(barkod)) {
        throw GecersizVeri("Bu barkod zaten kayıtlı: " + barkod);
    }
    Urun* gozlemci = urun.get();
    urunler_.push_back(std::move(urun));
    barkodIndeksi_.ekle(barkod, gozlemci);
}

bool Depo::urunSil(const std::string& barkod) {
    if (!barkodIndeksi_.varMi(barkod)) {
        return false;
    }
    barkodIndeksi_.sil(barkod);
    for (std::size_t i = 0; i < urunler_.size(); ++i) {
        if (urunler_[i]->barkod() == barkod) {
            urunler_.erase(urunler_.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    }
    return false;
}

Urun* Depo::bul(const std::string& barkod) {
    Urun** bulunan = barkodIndeksi_.bul(barkod);
    return bulunan ? *bulunan : nullptr;
}

const Urun* Depo::bul(const std::string& barkod) const {
    Urun* const* bulunan = barkodIndeksi_.bul(barkod);
    return bulunan ? *bulunan : nullptr;
}

void Depo::stokGirisi(const std::string& barkod, int miktar) {
    Urun* urun = bul(barkod);
    if (!urun) {
        throw UrunBulunamadi(barkod);
    }
    if (miktar <= 0) {
        throw GecersizVeri("Stok giriş miktarı pozitif olmalıdır.");
    }
    StokHareketi kayit{urun->barkod(), urun->ad(), HareketTuru::Giris, miktar, bugun_};
    // Güçlü garanti: önce yığına eklenebilirlik/bellek, ardından stok artışı
    gecmis_.ekle(std::move(kayit));
    urun->stokArtir(miktar);
}

void Depo::stokCikisi(const std::string& barkod, int miktar) {
    Urun* urun = bul(barkod);
    if (!urun) {
        throw UrunBulunamadi(barkod);
    }
    if (miktar <= 0) {
        throw GecersizVeri("Stok çıkış miktarı pozitif olmalıdır.");
    }
    if (miktar > urun->stok()) {
        throw YetersizStok(urun->barkod(), urun->ad(), urun->stok(), miktar);
    }
    StokHareketi kayit{urun->barkod(), urun->ad(), HareketTuru::Cikis, miktar, bugun_};
    // Güçlü garanti: doğrulama tamamlandıktan sonra geçmişe ekle ve stoğu azalt
    gecmis_.ekle(std::move(kayit));
    urun->stokAzalt(miktar);
}

StokHareketi Depo::geriAl() {
    if (gecmis_.bosMu()) {
        throw GecersizVeri("Geri alınacak stok hareketi yok.");
    }
    const StokHareketi& son = gecmis_.tepe();
    Urun* urun = bul(son.barkod);
    if (!urun) {
        throw UrunBulunamadi(son.barkod);
    }

    // Güçlü garanti: ters işlemin uygulanabilirliğini yığından çıkarmadan kontrol et
    if (son.tur == HareketTuru::Giris && son.miktar > urun->stok()) {
        throw YetersizStok(urun->barkod(), urun->ad(), urun->stok(), son.miktar);
    }

    StokHareketi geriAlinan = son;
    if (geriAlinan.tur == HareketTuru::Giris) {
        urun->stokAzalt(geriAlinan.miktar);
    } else {
        urun->stokArtir(geriAlinan.miktar);
    }
    gecmis_.cikar();
    return geriAlinan;
}

void Depo::siparisVer(const std::string& barkod, int miktar,
                      const std::string& tedarikci) {
    const Urun* urun = bul(barkod);
    if (!urun) {
        throw UrunBulunamadi(barkod);
    }
    if (miktar <= 0) {
        throw GecersizVeri("Sipariş miktarı pozitif olmalıdır.");
    }
    if (tedarikci.find(';') != std::string::npos) {
        throw GecersizVeri("Tedarikçi adında ';' karakteri kullanılamaz.");
    }
    siparisler_.ekle(Siparis{barkod, miktar, tedarikci, bugun_});
}

Siparis Depo::siparisTeslimAl() {
    if (siparisler_.bosMu()) {
        throw GecersizVeri("Teslim alınacak bekleyen sipariş yok.");
    }
    const Siparis& onSiparis = siparisler_.on();
    Urun* urun = bul(onSiparis.barkod);
    if (!urun) {
        throw UrunBulunamadi(onSiparis.barkod);
    }

    Siparis teslimEdilen = onSiparis;
    // Güçlü garanti: stok girişi ve hareket kaydı başarılı olunca kuyruktan çıkar
    stokGirisi(teslimEdilen.barkod, teslimEdilen.miktar);
    siparisler_.cikar();
    return teslimEdilen;
}

std::vector<const Urun*> Depo::urunIsaretcileri() const {
    std::vector<const Urun*> sonuc;
    sonuc.reserve(urunler_.size());
    for (const auto& u : urunler_) {
        sonuc.push_back(u.get());
    }
    return sonuc;
}

std::vector<const Urun*> Depo::kritikStokRaporu() const {
    auto tumUrunler = urunIsaretcileri();
    return filtrele(tumUrunler, [](const Urun* u) {
        return u->kritikStoktaMi();
    });
}

std::vector<const GidaUrunu*> Depo::sktYaklasanlar(int gunEsigi) const {
    std::vector<const GidaUrunu*> gidalar;
    for (const auto& u : urunler_) {
        if (const auto* gida = dynamic_cast<const GidaUrunu*>(u.get())) {
            gidalar.push_back(gida);
        }
    }
    return filtrele(gidalar, [this, gunEsigi](const GidaUrunu* g) {
        int kalan = bugun_.gunFarki(g->skt());
        return kalan >= 0 && kalan <= gunEsigi;
    });
}

Para Depo::toplamEnvanterDegeri() const {
    auto tumUrunler = urunIsaretcileri();
    return topla(tumUrunler, Para(0), [](const Para& toplam, const Urun* u) {
        return toplam + u->toplamDeger();
    });
}

std::vector<const Urun*> Depo::degereGoreSiraliUrunler() const {
    auto sonuc = urunIsaretcileri();
    sirala(sonuc, [](const Urun* a, const Urun* b) {
        if (a->toplamDeger() != b->toplamDeger()) {
            return a->toplamDeger() > b->toplamDeger();
        }
        return a->barkod() < b->barkod();
    });
    return sonuc;
}

std::vector<const Urun*> Depo::acilSiparisOnceligi() const {
    auto oncelikKarsilastir = [](const Urun* a, const Urun* b) {
        // Max-heap: a < b ise b daha önceliklidir (açığı büyük olan önce çıkar)
        if (a->kritikAcik() != b->kritikAcik()) {
            return a->kritikAcik() < b->kritikAcik();
        }
        return a->stok() > b->stok();
    };

    Obek<const Urun*, decltype(oncelikKarsilastir)> obek(oncelikKarsilastir);
    for (const auto& u : urunler_) {
        if (u->kritikStoktaMi()) {
            obek.ekle(u.get());
        }
    }

    std::vector<const Urun*> sirali;
    sirali.reserve(obek.boyut());
    while (!obek.bosMu()) {
        sirali.push_back(obek.tepe());
        obek.cikar();
    }
    return sirali;
}

std::vector<const Urun*> Depo::alfabetikKatalog() const {
    auto adKarsilastir = [](const Urun* a, const Urun* b) {
        if (a->ad() != b->ad()) {
            return a->ad() < b->ad();
        }
        return a->barkod() < b->barkod();
    };

    IkiliAramaAgaci<const Urun*, decltype(adKarsilastir)> agac(adKarsilastir);
    for (const auto& u : urunler_) {
        agac.ekle(u.get());
    }
    return agac.siraliListe();
}

void Depo::dosyayaKaydet(const std::string& dosyaYolu) const {
    std::ofstream dosya(dosyaYolu);
    if (!dosya) {
        throw GecersizVeri("Dosya yazma için açılamadı: " + dosyaYolu);
    }

    dosya << "TARIH;" << bugun_.yil << ';' << bugun_.ay << ';' << bugun_.gun << '\n';
    for (const auto& u : urunler_) {
        dosya << u->dosyayaYaz() << '\n';
    }
    for (const auto& s : siparisler_) {
        dosya << "SIPARIS;" << s.barkod << ';' << s.miktar << ';'
              << s.tedarikci << ';' << s.tarih.yil << ';'
              << s.tarih.ay << ';' << s.tarih.gun << '\n';
    }
}

void Depo::dosyadanYukle(const std::string& dosyaYolu) {
    std::ifstream dosya(dosyaYolu);
    if (!dosya) {
        throw GecersizVeri("Dosya okuma için açılamadı: " + dosyaYolu);
    }

    // Güçlü garanti: geçici Depo nesnesine yükle, tamamı başarılıysa takas et
    Depo gecici(bugun_);
    std::string satir;
    int satirNo = 0;

    while (std::getline(dosya, satir)) {
        ++satirNo;
        if (!satir.empty() && satir.back() == '\r') {
            satir.pop_back();
        }
        if (satir.empty() || satir[0] == '#') {
            continue;
        }

        auto parcalar = satiriBol(satir, ';');
        const std::string& tur = parcalar[0];

        if (tur == "TARIH") {
            if (parcalar.size() != 4) {
                throw GecersizVeri("Satır " + std::to_string(satirNo) + ": TARIH biçimi hatalı.");
            }
            gecici.tarihAyarla(Tarih{
                tamSayiCevir(parcalar[1], "yıl"),
                tamSayiCevir(parcalar[2], "ay"),
                tamSayiCevir(parcalar[3], "gün")
            });
        } else if (tur == "GIDA") {
            // 9 alan: GIDA;barkod;ad;kurus;stok;kritikEsik;yil;ay;gun
            // 8 alan (PDF kısa formatı): GIDA;barkod;ad;kurus;stok;yil;ay;gun
            if (parcalar.size() == 9) {
                gecici.urunEkle(std::make_unique<GidaUrunu>(
                    parcalar[1], parcalar[2],
                    Para(uzunSayiCevir(parcalar[3], "fiyat")),
                    tamSayiCevir(parcalar[4], "stok"),
                    Tarih{
                        tamSayiCevir(parcalar[6], "SKT yıl"),
                        tamSayiCevir(parcalar[7], "SKT ay"),
                        tamSayiCevir(parcalar[8], "SKT gün")
                    },
                    tamSayiCevir(parcalar[5], "kritik eşik")
                ));
            } else if (parcalar.size() == 8) {
                gecici.urunEkle(std::make_unique<GidaUrunu>(
                    parcalar[1], parcalar[2],
                    Para(uzunSayiCevir(parcalar[3], "fiyat")),
                    tamSayiCevir(parcalar[4], "stok"),
                    Tarih{
                        tamSayiCevir(parcalar[5], "SKT yıl"),
                        tamSayiCevir(parcalar[6], "SKT ay"),
                        tamSayiCevir(parcalar[7], "SKT gün")
                    }
                ));
            } else {
                throw GecersizVeri("Satır " + std::to_string(satirNo) + ": GIDA biçimi hatalı.");
            }
        } else if (tur == "ELEKTRONIK") {
            if (parcalar.size() == 7) {
                gecici.urunEkle(std::make_unique<ElektronikUrun>(
                    parcalar[1], parcalar[2],
                    Para(uzunSayiCevir(parcalar[3], "fiyat")),
                    tamSayiCevir(parcalar[4], "stok"),
                    tamSayiCevir(parcalar[6], "garanti"),
                    tamSayiCevir(parcalar[5], "kritik eşik")
                ));
            } else if (parcalar.size() == 6) {
                gecici.urunEkle(std::make_unique<ElektronikUrun>(
                    parcalar[1], parcalar[2],
                    Para(uzunSayiCevir(parcalar[3], "fiyat")),
                    tamSayiCevir(parcalar[4], "stok"),
                    tamSayiCevir(parcalar[5], "garanti")
                ));
            } else {
                throw GecersizVeri("Satır " + std::to_string(satirNo) + ": ELEKTRONIK biçimi hatalı.");
            }
        } else if (tur == "TEMIZLIK") {
            if (parcalar.size() == 6) {
                gecici.urunEkle(std::make_unique<TemizlikUrunu>(
                    parcalar[1], parcalar[2],
                    Para(uzunSayiCevir(parcalar[3], "fiyat")),
                    tamSayiCevir(parcalar[4], "stok"),
                    tamSayiCevir(parcalar[5], "kritik eşik")
                ));
            } else if (parcalar.size() == 5) {
                gecici.urunEkle(std::make_unique<TemizlikUrunu>(
                    parcalar[1], parcalar[2],
                    Para(uzunSayiCevir(parcalar[3], "fiyat")),
                    tamSayiCevir(parcalar[4], "stok")
                ));
            } else {
                throw GecersizVeri("Satır " + std::to_string(satirNo) + ": TEMIZLIK biçimi hatalı.");
            }
        } else if (tur == "SIPARIS") {
            if (parcalar.size() == 7) {
                Tarih t{
                    tamSayiCevir(parcalar[4], "sipariş yıl"),
                    tamSayiCevir(parcalar[5], "sipariş ay"),
                    tamSayiCevir(parcalar[6], "sipariş gün")
                };
                if (!t.gecerliMi()) {
                    throw GecersizVeri("Satır " + std::to_string(satirNo) + ": geçersiz sipariş tarihi.");
                }
                if (!gecici.bul(parcalar[1])) {
                    throw UrunBulunamadi(parcalar[1]);
                }
                int miktar = tamSayiCevir(parcalar[2], "sipariş miktarı");
                if (miktar <= 0) {
                    throw GecersizVeri("Satır " + std::to_string(satirNo) + ": sipariş miktarı pozitif olmalıdır.");
                }
                gecici.siparisler_.ekle(Siparis{parcalar[1], miktar, parcalar[3], t});
            } else if (parcalar.size() == 4) {
                gecici.siparisVer(parcalar[1], tamSayiCevir(parcalar[2], "sipariş miktarı"), parcalar[3]);
            } else {
                throw GecersizVeri("Satır " + std::to_string(satirNo) + ": SIPARIS biçimi hatalı.");
            }
        } else {
            throw GecersizVeri("Satır " + std::to_string(satirNo) + ": bilinmeyen kayıt türü '" + tur + "'.");
        }
    }

    *this = std::move(gecici);
}

void Depo::ornekVeriEkle() {
    if (!bul("8690001")) {
        urunEkle(std::make_unique<GidaUrunu>(
            "8690001", "Süt 1 L", Para(3250), 12, Tarih{2026, 11, 26}, 5));
    }
    if (!bul("8690042")) {
        urunEkle(std::make_unique<ElektronikUrun>(
            "8690042", "AA Pil (4'lü)", Para(8990), 3, 24, 5));
    }
    if (!bul("8690077")) {
        urunEkle(std::make_unique<TemizlikUrunu>(
            "8690077", "Bulaşık Det.", Para(7400), 20, 5));
    }
}

} // namespace depo
