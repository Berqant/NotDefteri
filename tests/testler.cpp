#include "not_defteri.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

namespace {
bool yakinMi(double a, double b, double eps = 1e-3) {
    return std::fabs(a - b) < eps;
}
} // namespace

int main() {
    okul::NotDefteri nd;
    nd.ornekVeriEkle();

    assert(nd.ogrenciler().boyut() == 3);
    assert(!nd.ogrenciEkle(okul::Ogrenci("202612345", "Tekrar", "Kayit")));
    assert(!nd.ogrenciEkle(okul::Ogrenci("ABC", "Hatali", "No")));

    const auto* karne = nd.karneBul("202612345");
    assert(karne != nullptr);
    const auto* bilb = karne->kayitBul("BILB2001");
    assert(bilb != nullptr);
    assert(bilb->agirlikTamMi());
    assert(yakinMi(bilb->ortalama(), 88.68));
    assert(okul::harfNotu(bilb->ortalama()) == "BA");

    const auto* fiz = karne->kayitBul("FIZ101");
    assert(fiz != nullptr);
    assert(yakinMi(fiz->ortalama(), 72.5));

    auto rapor = nd.dersRaporu("BILB2001");
    assert(rapor.dersVar);
    assert(rapor.kayitliSayisi == 3);
    assert(rapor.notuOlanSayisi == 3);
    assert(rapor.enYuksekOgrenci == "Zeynep Demir");

    okul::Odev gecikmeli("Odev", 100.0, 90.0, 2);
    assert(yakinMi(gecikmeli.puan(), 80.0));

    okul::Proje proje("Proje", 100.0, 100.0, 50.0);
    assert(yakinMi(proje.puan(), 80.0));

    std::cout << "Tum testler basarili!\n";
    return 0;
}
