#pragma once

#include "Tarih.hpp"

#include <ostream>
#include <string>

namespace depo {

enum class HareketTuru {
    Giris,
    Cikis
};

struct StokHareketi {
    std::string barkod;
    std::string urunAdi;
    HareketTuru tur = HareketTuru::Giris;
    int miktar = 0;
    Tarih tarih;

    friend std::ostream& operator<<(std::ostream& os, const StokHareketi& h) {
        os << '[' << h.tarih << "] "
           << (h.tur == HareketTuru::Giris ? "GİRİŞ" : "ÇIKIŞ")
           << " | " << h.barkod << " (" << h.urunAdi << ") : "
           << (h.tur == HareketTuru::Giris ? "+" : "-") << h.miktar << " adet";
        return os;
    }
};

struct Siparis {
    std::string barkod;
    int miktar = 0;
    std::string tedarikci;
    Tarih tarih;

    friend std::ostream& operator<<(std::ostream& os, const Siparis& s) {
        os << '[' << s.tarih << "] Barkod: " << s.barkod
           << " | Miktar: " << s.miktar << " adet";
        if (!s.tedarikci.empty()) {
            os << " | Tedarikçi: " << s.tedarikci;
        }
        return os;
    }
};

} // namespace depo
