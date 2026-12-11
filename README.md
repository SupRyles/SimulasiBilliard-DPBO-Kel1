# SIMULASI BILLIARD

Dikerjakan oleh:
- Beryl Happiness (1313625054)
- Naufal Siddiq Aprianto (1313625074)
- Muhammad Rizky Aditya (1313625072)

### Proyek Pemrograman C++ Menggunakan SFML

## 1. Deskripsi Proyek

Simulasi Billiard merupakan aplikasi permainan billiard berbasis desktop yang dikembangkan menggunakan bahasa pemrograman C++ dan library Simple and Fast Multimedia Library (SFML).
Aplikasi ini dirancang untuk mensimulasikan permainan billiard dengan menghadirkan mekanisme pergerakan bola, tumbukan antarb bola, pantulan pada bantalan meja, serta sistem pengaturan arah dan kekuatan pukulan.
Permainan menyediakan dua mode, yaitu Mode 2 Pemain dan Mode Latihan. Selain itu, terdapat tampilan antarmuka berupa menu utama, scoreboard, indikator kekuatan pukulan, petunjuk permainan, serta popup hasil pertandingan.

## 2. Fitur Utama

### 2.1 Menu Utama
Menu utama menyediakan beberapa pilihan:
- Main 2 Pemain: Memulai pertandingan antara dua pemain.
- Mode Latihan: Memulai permainan untuk berlatih secara individual.
- Petunjuk: Menampilkan informasi mengenai kontrol permainan.
- Keluar: Menutup aplikasi.

### 2.2 Mode Permainan

**Mode 2 Pemain**

Mode permainan yang memungkinkan dua pemain bertanding menggunakan aturan dasar 8-Ball Pool. Pemain menggunakan kelompok bola Solid (1–7) dan Stripe (9–15), dengan bola 8 sebagai bola terakhir yang harus dimasukkan untuk memenangkan pertandingan.

Fitur yang tersedia:
- Pergantian giliran pemain.
- Penentuan kelompok bola pemain.
- Sistem pencatatan bola yang masuk.
- Deteksi pelanggaran (foul).
- Mekanisme Ball in Hand.
- Penentuan pemenang pertandingan.

**Mode Latihan**

Mode permainan yang memungkinkan pemain mencoba berbagai arah dan kekuatan pukulan tanpa pertandingan melawan pemain lain.

Fitur yang tersedia:
- Pengaturan arah bidikan.
- Pengaturan kekuatan pukulan.
- Simulasi tumbukan dan pantulan bola.
- Latihan memasukkan bola ke dalam lubang.

### 2.3 Sistem Fisika Bola

Permainan menggunakan sistem simulasi fisika untuk mengatur pergerakan bola.

Beberapa mekanisme yang diterapkan:
- Pergerakan bola berdasarkan kecepatan dan waktu.
- Gesekan permukaan meja.
- Tumbukan antarb bola.
- Pantulan bola terhadap bantalan meja.
- Deteksi bola yang masuk ke lubang.
- Penghentian bola ketika kecepatannya berada di bawah ambang tertentu.

Parameter fisika yang digunakan:
- Koefisien gesekan: 0.991 per frame pada 60 FPS.
- Ambang kecepatan berhenti: 8 piksel/detik.
- Batas delta time: 0.05 detik.

### 2.4 Sistem Bidikan (Aiming System)

Sistem bidikan digunakan untuk membantu pemain menentukan arah pukulan.

Fitur yang tersedia:
- Arah bidikan mengikuti posisi mouse.
- Garis bidik utama menggunakan garis putus-putus.
- Prediksi titik pertemuan bola putih dengan bola objek.
- Ghost Ball untuk menunjukkan posisi pusat bola putih ketika terjadi tumbukan.
- Marker untuk menunjukkan titik kontak.
- Prediksi arah pantulan ketika bola putih menuju bantalan.

### 2.5 Sistem Shot Power

Pemain dapat mengatur kekuatan pukulan secara manual melalui tiga metode:
- Slider Shot Power.
- Scroll mouse.
- Tombol panah atas dan bawah.

Kekuatan pukulan memiliki rentang 0% hingga 100%, dengan nilai awal 5%.

Semakin besar nilai Shot Power, semakin besar kecepatan awal bola putih ketika dipukul.

### 2.6 Sistem Ball in Hand

Ball in Hand merupakan mekanisme untuk menempatkan kembali bola putih setelah terjadi pelanggaran atau bola putih masuk ke lubang.

Pemain dapat:
- Menggerakkan mouse untuk menentukan posisi bola putih.
- Melihat indikator validitas posisi.
- Memilih posisi kosong di dalam area meja.
- Menempatkan bola putih melalui klik kiri.

Sistem memvalidasi posisi agar bola putih tidak ditempatkan di luar meja.

### 2.7 HUD dan Scoreboard

Antarmuka permainan menyediakan informasi:
- Nama pemain.
- Kelompok bola Solid atau Stripe.
- Jumlah bola yang sudah masuk.
- Jumlah bola yang masih tersisa.
- Indikator Shot Power.
- Status permainan.
- Informasi giliran pemain.

### 2.8 Fitur Tambahan
- Pause dan Resume permainan.
- Pengaturan suara melalui tombol M.
- Panel petunjuk permainan.
- Popup kemenangan.
- Fitur memulai kembali permainan.
- Kembali ke menu utama.

## 3. Kontrol Permainan

| Input | Fungsi |
|---|---|
| Mouse bergerak di atas meja | Mengatur arah bidikan |
| Klik kiri pada meja | Melakukan pukulan |
| Klik kiri pada slider | Mengatur Shot Power |
| Geser slider | Mengubah kekuatan pukulan |
| Scroll mouse | Menaikkan atau menurunkan Shot Power |
| Arrow Up | Menaikkan Shot Power sebesar 5% |
| Arrow Down | Menurunkan Shot Power sebesar 5% |
| Klik kanan | Mengunci atau membuka kunci bidikan |
| L | Mengunci atau membuka kunci bidikan |
| Space | Melakukan pukulan |
| P | Pause / Resume |
| M | Mengaktifkan / menonaktifkan suara |
| H | Menampilkan / menyembunyikan petunjuk |
| ESC | Kembali ke menu utama |

**Catatan:** Ketika pemain mengatur Shot Power melalui slider, scroll mouse, atau tombol panah, arah bidikan otomatis dikunci agar tidak berubah akibat pergerakan pointer.

## 4. Teknologi dan Library

Proyek ini menggunakan beberapa teknologi berikut:

| Teknologi | Kegunaan |
|---|---|
| C++ | Bahasa pemrograman utama |
| SFML 2.4.2 | Pengolahan grafis, input, window, dan audio |
| Dev-C++ | IDE untuk pengembangan dan kompilasi |
| MinGW / GCC | Compiler C++ |

## 5. Struktur Folder Proyek

```text
SimulasiBilliard_FINAL/
│
├── assets/
│   └── fonts/
│       └── arialbd.ttf
│
├── include/
│   ├── core/
│   │   ├── Game.hpp
│   │   ├── PlayState.hpp
│   │   ├── ResourceManager.hpp
│   │   └── SharedTypes.hpp
│   │
│   ├── entities/
│   │   ├── Ball.hpp
│   │   ├── BallManager.hpp
│   │   └── Table.hpp
│   │
│   └── interface/
│       ├── CueStick.hpp
│       ├── HUD.hpp
│       ├── main.cpp
│       └── Player.hpp
│
├── src/
│   ├── core/
│   │   ├── Game.cpp
│   │   ├── PlayState.cpp
│   │   └── ResourceManager.cpp
│   │
│   ├── entities/
│   │   ├── Ball.cpp
│   │   ├── BallManager.cpp
│   │   └── Table.cpp
│   │
│   └── interface/
│       ├── CueStick.cpp
│       ├── HUD.cpp
│       └── Player.cpp
│
├── main.cpp
├── Makefile.win
├── SimulasiBilliard_FINAL.dev
```

### Penjelasan Komponen

**Core**
- Game: Mengelola window, game loop, dan perpindahan state.
- PlayState: Mengatur mekanisme permainan, input, dan alur pertandingan.
- ResourceManager: Mengelola pemuatan resource seperti font.
- SharedTypes: Menyimpan tipe data dan struktur umum yang digunakan antarkomponen.

**Entities**
- Ball: Mengatur karakteristik, pergerakan, dan tampilan bola.
- BallManager: Mengelola kumpulan bola, susunan awal, dan validasi posisi bola putih.
- Table: Mengatur tampilan, batas meja, dan posisi lubang.

**Interface**
- CueStick: Mengatur arah bidikan, Shot Power, dan tampilan garis prediksi.
- HUD: Mengatur tampilan informasi permainan dan scoreboard.
- Player: Mengelola informasi pemain dan kelompok bola.

## 6. Spesifikasi Tampilan dan Permainan

| Komponen | Spesifikasi |
|---|---|
| Resolusi window | 1200 × 760 piksel |
| Posisi meja | (105, 150) |
| Ukuran meja | 990 × 470 piksel |
| Jumlah lubang | 6 |
| Jumlah bola | 16 |
| Radius bola putih | 11 piksel |
| Radius bola objek | 10.8 piksel |
| Shot Power | 0–100% |
| Shot Power awal | 5% |
| Frame rate | 60 FPS |

## 7. Cara Menjalankan Program

### Persyaratan
- Sistem operasi Windows.
- Dev-C++ dengan compiler MinGW yang kompatibel.
- SFML versi 2.4.2.

### Langkah Menjalankan

1. Pastikan SFML 2.4.2 telah terpasang.
2. Pastikan konfigurasi compiler dan library SFML sudah sesuai.
3. Buka folder proyek SimulasiBilliard_Minggu14.
4. Buka file `SimulasiBilliard_Minggu14.dev` menggunakan Dev-C++.
5. Periksa konfigurasi direktori include dan library SFML.
6. Pilih menu Compile & Run.
7. Tunggu hingga proses kompilasi selesai.
8. Aplikasi akan menampilkan menu utama permainan.

### Konfigurasi SFML

Konfigurasi proyek saat ini menggunakan direktori:

```text
C:\SFML-2.4.2\include
C:\SFML-2.4.2\lib
```

Jika SFML terpasang di direktori lain, sesuaikan lokasi include dan library melalui pengaturan proyek Dev-C++.

Pastikan file DLL SFML yang sesuai dengan versi compiler tersedia ketika menjalankan aplikasi.

## 9. Penutup

Simulasi Billiard merupakan proyek pengembangan aplikasi permainan desktop menggunakan bahasa C++ dan library SFML. Proyek ini mengimplementasikan konsep pemrograman berorientasi objek melalui pemisahan komponen permainan menjadi beberapa class dengan tanggung jawab masing-masing.

Melalui proyek ini, diterapkan berbagai konsep pemrograman seperti pengelolaan objek, struktur data, event handling, game loop, simulasi fisika sederhana, serta pengembangan antarmuka grafis interaktif.
