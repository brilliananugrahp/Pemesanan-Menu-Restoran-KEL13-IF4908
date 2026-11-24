# Aplikasi Management Menu Cafe (Kelompok 8 IF-49-08)
1. Javier Rayhan Aqila 103012500089
2. Bagas Pratama 103012500404

## Deskripsi Aplikasi
Aplikasi Management Menu Cafe adalah program berbasis CLI (Command Line Interface) yang ditulis dalam bahasa pemrograman Go (Golang). Aplikasi ini dirancang untuk mengelola data menu di sebuah kafe dengan menyediakan dua peran utama, yaitu Admin dan Pelanggan. Fitur-fitur di dalamnya mencakup manajemen data menu (CRUD), perhitungan statistik menu, serta pencarian dan pengurutan data menggunakan berbagai algoritma pemrograman (Sequential Search, Binary Search, Selection Sort, dan Insertion Sort).

---

## Struktur Data Utama
1. **Menu**: Sebuah `struct` yang menyimpan informasi detail mengenai suatu menu, meliputi:
   - `id` (int): Identifikasi unik dari menu.
   - `nama` (string): Nama menu.
   - `kategori` (string): Kategori menu (`food`, `coffe`, atau `noncoffe`).
   - `harga` (int): Harga menu.
   - `komposisi` (string): Bahan-bahan penyusun menu.
   - `ketersediaan` (bool): Status ketersediaan menu (tersedia atau habis).
2. **arrMenu**: Array statis dengan kapasitas maksimum 300 elemen (`NMAX = 300`) berorientasi pada tipe data `Menu`.

---

## Daftar Fungsi dan Kegunaannya

Berikut adalah daftar seluruh fungsi yang terdapat di dalam kode program beserta penjelasan kegunaannya:

### 1. main()
Fungsi utama (entry point) dari program. Berfungsi untuk menginisialisasi data awal menu (6 menu bawaan), mendeklarasikan variabel utama, dan menjalankan loop menu utama yang menjembatani pengguna untuk masuk ke Mode Admin, Mode Pelanggan, atau keluar dari aplikasi.

### 2. adminMode(menu *arrMenu, a *int)
Fungsi yang menangani antarmuka dan logika di dalam Mode Admin. Menyediakan menu pilihan untuk melakukan operasi penambahan data, pengubahan data, penghapusan data, melihat seluruh data, dan melihat statistik kafe.

### 3. userMode(menu *arrMenu, a *int)
Fungsi yang menangani antarmuka dan logika di dalam Mode Pelanggan. Menyediakan menu pilihan untuk melihat daftar menu lengkap, mencari menu berdasarkan kategori tertentu, atau mengurutkan menu berdasarkan harga.

### 4. tambahData(m *arrMenu, a *int)
Fungsi untuk menambahkan menu baru ke dalam array data. Fungsi ini memiliki validasi agar tidak terjadi duplikasi ID dan memastikan ID yang dimasukkan sesuai dengan range kategori yang ditentukan:
- Kategori `food`: ID 1 sampai 99
- Kategori `noncoffe`: ID 100 sampai 199
- Kategori `coffe`: ID 200 sampai 299

### 5. lihatData(m *arrMenu, a *int)
Fungsi untuk menampilkan seluruh data menu yang tersimpan saat ini ke layar dalam format tabel yang rapi. Jika data kosong, fungsi akan menampilkan pesan peringatan bahwa data kosong.

### 6. ubahData(m *arrMenu, a *int)
Fungsi untuk mengubah informasi dari menu yang sudah ada berdasarkan ID yang dicari. Admin dapat memilih secara spesifik field mana yang ingin diubah, seperti Nama Menu, Kategori, Harga, Komposisi, atau Ketersediaan.

### 7. hapusData(m *arrMenu, a *int)
Fungsi untuk menghapus data menu tertentu berdasarkan ID yang diinputkan. Setelah data pada indeks tertentu dihapus, fungsi akan menggeser elemen-elemen array di belakangnya ke depan agar susunan data di dalam array tetap padat dan kontinu.

### 8. StatistikCafe(m *arrMenu, a *int)
Fungsi untuk menghitung dan menampilkan statistik data kafe. Fungsi ini menyediakan dua pilihan:
- Menghitung jumlah total semua menu dan rata-rata harga dari seluruh menu yang ada.
- Menghitung jumlah total menu dan rata-rata harga menu secara spesifik berdasarkan kategori tertentu (`food`, `coffe`, atau `noncoffe`).

### 9. lihatDataByCategory(m *arrMenu, a *int)
Fungsi antarmuka bagi pelanggan untuk mencari menu berdasarkan kategori. Fungsi ini menawarkan dua metode algoritma pencarian, yaitu Sequential Search atau Binary Search.

### 10. categoryBinarySearch(m *arrMenu, a *int)
Fungsi pencarian spesifik menggunakan algoritma **Binary Search** untuk menemukan menu berdasarkan kategori. Sebelum melakukan pencarian, fungsi ini memanggil `sortBinarySearch` untuk memastikan data terurut berdasarkan kategori, kemudian menampilkan seluruh menu yang memiliki kategori yang sesuai.

### 11. sortBinarySearch(m *arrMenu, a *int)
Fungsi pembantu (helper function) yang mengurutkan data menu berdasarkan kategori secara alfabetis menggunakan algoritma **Selection Sort**. Fungsi ini wajib dijalankan sebelum proses pencarian kategori menggunakan Binary Search dilakukan agar hasilnya akurat.

### 12. lihatDataByPrice(m *arrMenu, a *int)
Fungsi antarmuka bagi pelanggan untuk melihat data menu yang terurut berdasarkan harga. Pengguna dapat memilih metode pengurutan yang diinginkan, yaitu menggunakan Selection Sort atau Insertion Sort.

### 13. hargaSelectionSort(m *arrMenu, a *int)
Fungsi untuk mengurutkan dan menampilkan data menu berdasarkan harga dari yang termurah hingga termahal (ascending) menggunakan algoritma **Selection Sort**.

### 14. hargaInsertionSort(m *arrMenu, a *int)
Fungsi untuk mengurutkan dan menampilkan data menu berdasarkan harga dari yang termurah hingga termahal (ascending) menggunakan algoritma **Insertion Sort**.
