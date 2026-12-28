# NotDefteri - Ogrenci Not Yonetim Sistemi

Karadeniz Teknik Universitesi, Bilgisayar Bilimleri - Yazilim Gelistirme I (BILB2001) 2026-2027 Guz Donemi Proje 1.

## Derleme, Test ve Calistirma

cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/uygulama.exe
