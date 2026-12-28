#pragma once

#include "ders_kaydi.hpp"

#include <memory>
#include <string>
#include <vector>

namespace okul {

std::string harfNotu(double ortalama);
double harfKatsayisi(const std::string& harf);

class Karne {
public:
    explicit Karne(std::string ogrenciNo);

    const std::string& ogrenciNo() const { return ogrenciNo_; }
    const std::vector<DersKaydi>& kayitlar() const { return kayitlar_; }

    DersKaydi& kayitEkle(std::shared_ptr<const DersTanimi> ders);
    DersKaydi* kayitBul(const std::string& dersKod);
    const DersKaydi* kayitBul(const std::string& dersKod) const;

    double gano() const;

private:
    std::string ogrenciNo_;
    std::vector<DersKaydi> kayitlar_;
};

} // namespace okul
