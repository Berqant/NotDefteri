#pragma once

#include "ders.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "ogrenci.hpp"

#include <memory>
#include <string>
#include <vector>

namespace okul {

struct DersRaporu {
    bool dersVar = false;
    std::string dersKod;
    std::string dersAd;
    int kayitliSayisi = 0;
    int notuOlanSayisi = 0;
    double ortalama = 0.0;
    double enYuksek = 0.0;
    double enDusuk = 0.0;
    std::string enYuksekOgrenci;
    std::string enDusukOgrenci;
};

class NotDefteri {
public:
    bool ogrenciEkle(const Ogrenci& ogrenci);
    const Ogrenci* ogrenciBul(const std::string& no) const;
    const Liste<Ogrenci>& ogrenciler() const { return ogrenciler_; }

    std::shared_ptr<const DersTanimi> dersEkle(const std::string& kod,
                                               const std::string& ad,
                                               int kredi);
    std::shared_ptr<const DersTanimi> dersBul(const std::string& kod) const;
    const std::vector<std::shared_ptr<const DersTanimi>>& dersler() const { return dersler_; }

    DersKaydi* derseKaydet(const std::string& ogrenciNo,
                           const std::shared_ptr<const DersTanimi>& ders);

    Karne* karneBul(const std::string& ogrenciNo);
    const Karne* karneBul(const std::string& ogrenciNo) const;

    DersRaporu dersRaporu(const std::string& dersKod) const;
    void ornekVeriEkle();

private:
    Liste<Ogrenci> ogrenciler_;
    std::vector<std::shared_ptr<const DersTanimi>> dersler_;
    std::vector<Karne> karneler_;
};

} // namespace okul
