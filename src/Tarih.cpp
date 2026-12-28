#include "Tarih.hpp"

namespace depo {

namespace {

bool artikYilMi(int yil) {
    return (yil % 4 == 0 && yil % 100 != 0) || (yil % 400 == 0);
}

int ayinGunSayisi(int yil, int ay) {
    switch (ay) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return artikYilMi(yil) ? 29 : 28;
        default:
            return 0;
    }
}

} // namespace

bool Tarih::gecerliMi() const {
    if (yil < 1900 || yil > 2999) {
        return false;
    }
    if (ay < 1 || ay > 12) {
        return false;
    }
    int maxGun = ayinGunSayisi(yil, ay);
    return gun >= 1 && gun <= maxGun;
}

long long Tarih::gunSayisi() const {
    // Howard Hinnant civil-to-days dönüşümü (artık yılları tam hesaplar)
    long long y = static_cast<long long>(yil) - (ay <= 2 ? 1 : 0);
    long long era = (y >= 0 ? y : y - 399) / 400;
    long long yoe = y - era * 400;
    long long m = static_cast<long long>(ay);
    long long d = static_cast<long long>(gun);
    long long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    long long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

int Tarih::gunFarki(const Tarih& hedef) const {
    return static_cast<int>(hedef.gunSayisi() - gunSayisi());
}

std::ostream& operator<<(std::ostream& os, const Tarih& t) {
    os << t.yil << '-'
       << (t.ay < 10 ? "0" : "") << t.ay << '-'
       << (t.gun < 10 ? "0" : "") << t.gun;
    return os;
}

std::istream& operator>>(std::istream& is, Tarih& t) {
    int y = 0;
    int a = 0;
    int g = 0;
    if (is >> y >> a >> g) {
        Tarih aday{y, a, g};
        if (aday.gecerliMi()) {
            t = aday;
        } else {
            is.setstate(std::ios::failbit);
        }
    }
    return is;
}

} // namespace depo
