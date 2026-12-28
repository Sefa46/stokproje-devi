#include "Para.hpp"

namespace depo {

Para operator*(int adet, const Para& p) {
    return p * adet;
}

std::ostream& operator<<(std::ostream& os, const Para& p) {
    long long deger = p.kurus_;
    if (deger < 0) {
        os << '-';
        deger = -deger;
    }
    long long lira = deger / 100;
    long long kurus = deger % 100;
    os << lira << ',' << (kurus < 10 ? "0" : "") << kurus << " TL";
    return os;
}

} // namespace depo
