#pragma once

#include <compare>
#include <istream>
#include <ostream>

namespace depo {

struct Tarih {
    int yil = 2026; // SIRA ÖNEMLİ: <=> önce yılı,
    int ay = 1;     // sonra ayı, en son günü
    int gun = 1;    // karşılaştırır

    bool operator==(const Tarih&) const = default;
    auto operator<=>(const Tarih&) const = default;

    bool gecerliMi() const;
    long long gunSayisi() const;
    int gunFarki(const Tarih& hedef) const;
};

std::ostream& operator<<(std::ostream& os, const Tarih& t);
std::istream& operator>>(std::istream& is, Tarih& t);

} // namespace depo
