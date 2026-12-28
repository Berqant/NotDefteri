#include "ogrenci.hpp"

#include <cctype>

namespace okul {

Ogrenci::Ogrenci(std::string no, std::string ad, std::string soyad)
    : no_(std::move(no)), ad_(std::move(ad)), soyad_(std::move(soyad)) {}

bool Ogrenci::gecerliMi() const {
    if (no_.empty() || ad_.empty() || soyad_.empty()) {
        return false;
    }
    for (unsigned char ch : no_) {
        if (!std::isdigit(ch)) {
            return false;
        }
    }
    return true;
}

std::ostream& operator<<(std::ostream& os, const Ogrenci& o) {
    os << o.no_ << " - " << o.ad_ << " " << o.soyad_;
    return os;
}

} // namespace okul
