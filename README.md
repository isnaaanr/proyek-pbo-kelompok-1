# Simulasi Robot Beroda Otonom (AMR)

Proyek Akhir PBO menggunakan C++

Program ini menyimulasikan robot yang bergerak di grid 2D dari titik awal ke titik tujuan. Robot tidak tahu letak rintangan di awal. Ia baru mengetahuinya setelah sensor mendeteksi, lalu menghitung ulang jalurnya. Program dibuat untuk memperlihatkan konsep PBO: enkapsulasi, pewarisan, abstraksi, polimorfisme, serta relasi komposisi, agregasi, dan asosiasi.


## Fitur

- Robot mencari jalur terpendek dengan BFS dan menghindari rintangan yang sudah diketahui.
- Dua jenis sensor: ultrasonik (1 sinar, 1,5 m) dan LiDAR (3 sinar, 3 m).
- Dua jenis aktuator: motor roda DC dan lengan manipulator.
- Baterai berkurang tiap robot bergerak atau berputar. Peringatan muncul di 20% dan robot mati otomatis di 10%.
- Tiga skenario siap pakai, ditambah editor untuk menaruh rintangan sendiri.
- Hasil simulasi bisa dilihat di browser lewat berkas `simulasi.html`.

## Isi Folder

```
include/   deklarasi kelas
src/       isi method tiap kelas
test/      Main.cpp, program utama dan skenario
doc/       diagram kelas, urutan, alur, dan wireframe tampilan web
```

Setiap kelas punya satu pasang berkas dengan nama sama, misalnya `include/RobotOtonom.hpp`
dan `src/RobotOtonom.cpp`. Beberapa kelas pendek (`Aktuator`, `SensorUltrasonik`,
`SensorLiDAR`) hanya punya `.hpp`.

## Skenario

1. **Navigasi dan rintangan.** Robot menuju pojok grid 10 x 10 dengan 14 rintangan tersembunyi.
2. **Baterai lemah.** Baterai kecil membuat robot memberi peringatan, lalu mati sebelum sampai.
3. **Varian dan konfigurasi ulang.** Dua misi dengan susunan sensor dan aktuator berbeda.

Menu juga punya editor untuk menaruh rintangan sendiri lalu menjalankan robot.

## Konsep PBO di Kode

- **Komposisi:** `RobotOtonom` memiliki `SasisRobot` dan `ModulBaterai`. Keduanya dibuat di konstruktor robot dan ikut hancur bersama robot.
- **Agregasi:** sensor dan aktuator dibuat di luar robot dan hanya dipasang. Saat robot dihancurkan, keduanya tetap hidup.
- **Asosiasi:** `PetaGrid2D` dan `PerencanaJalur` diberikan ke robot lewat parameter, bukan dimiliki.
- **Pewarisan:** `SensorUltrasonik` dan `SensorLiDAR` mewarisi `SensorJarak`. `MotorPenggerakDC` dan `LenganManipulator` mewarisi `AktuatorDasar`.
- **Abstraksi:** `SensorJarak` dan `Aktuator` tidak bisa dibuat objeknya langsung, hanya jadi kontrak untuk turunannya.
- **Polimorfisme:** robot memanggil `pindai()` pada semua sensor lewat satu perulangan, dan tiap sensor menjawab dengan caranya sendiri.
- **Enkapsulasi:** atribut bersifat private, dan nilai yang tidak valid ditolak oleh setter, misalnya kecepatan motor di luar 0-300 rpm.

Siklus hidup objek bisa dilihat di terminal lewat pesan DICIPTAKAN dan DIHANCURKAN.
