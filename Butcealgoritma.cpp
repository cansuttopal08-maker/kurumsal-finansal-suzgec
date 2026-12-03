#include <iostream>
#include <iomanip>
#include <string>
#include <ctime>
#include <limits>

using namespace std;

// Sistem Kapasite ve Boyut Sabitleri
const int MAX_FIS = 100;
const int DEPARTMAN_SAYISI = 3;
const int KATEGORI_SAYISI = 3;

// Tampon temizleme ve hatali giris kontrol yardimcisi
void girisTamponunuTemizle() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    // Departman ve kategori etiketleri
    string departmanlar[DEPARTMAN_SAYISI] = { "Pazarlama", "BT", "IK" };
    string kategoriler[KATEGORI_SAYISI] = { "Yol", "Konaklama", "Yazilim/Egitim" };

    // Departman butce dizileri (Tek boyutlu)
    double baslangicButceleri[DEPARTMAN_SAYISI] = { 0.0, 0.0, 0.0 };
    double guncelButceler[DEPARTMAN_SAYISI] = { 0.0, 0.0, 0.0 };

    // Departman x Kategori harcama matrisi (Iki boyutlu)
    double kategoriHarcamalari[DEPARTMAN_SAYISI][KATEGORI_SAYISI] = {
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0}
    };

    // Fis kayitlari icin 8 paralel dizi (Indeks = Kalici Fis ID)
    int fisDepartman[MAX_FIS];
    int fisKategori[MAX_FIS];
    double fisTutar[MAX_FIS];
    int fisTur[MAX_FIS];          // 1: Sirket Masrafi, 2: Sahsi Hatali Harcama
    time_t fisKayitTarihi[MAX_FIS];
    int fisVadeGun[MAX_FIS];
    bool fisOdendi[MAX_FIS];
    bool fisIptal[MAX_FIS];       // false: Aktif Kayit, true: Cikarilan / Iptal Edilen Fis

    for (int i = 0; i < MAX_FIS; i++) {
        fisOdendi[i] = false;
        fisIptal[i] = false;
    }

    // Genel sayac ve personel mahsuplasma degiskenleri
    int fisSayaci = 0;
    double maasaEklenecek = 0.0;
    double maastanKesilecek = 0.0;

    cout << fixed << setprecision(2);
    cout << "====================================================================\n";
    cout << "   KURUMSAL FINANSAL SUZGEC: BUTCE, ONAY VE MASRAF TAKIP SISTEMI\n";
    cout << "====================================================================\n\n";

    // 1. ASAMA: Yonetici Aylik Departman Butce Kurulumu
    cout << "[1. ASAMA] Departman Aylik Baslangic Butcelerini Tanimlayiniz:\n";
    for (int i = 0; i < DEPARTMAN_SAYISI; i++) {
        double girilenButce = 0.0;
        bool gecerli = false;
        do {
            cout << " -> " << departmanlar[i] << " departmani aylik butcesi (TL): ";
            cin >> girilenButce;
            if (cin.fail() || girilenButce <= 0.0) {
                cout << "    [HATA] Lutfen 0'dan buyuk gecerli bir sayisal tutar giriniz!\n";
                girisTamponunuTemizle();
            }
            else {
                gecerli = true;
            }
        } while (!gecerli);

        baslangicButceleri[i] = girilenButce;
        guncelButceler[i] = girilenButce;
    }

    // 2. ASAMA: Ana Islem Dongusu
    int secim = -1;
    do {
        cout << "\n--------------------------------------------------------------------\n";
        cout << "ANA MENU (Kayitli Fis Sayisi: " << fisSayaci << "/" << MAX_FIS << ")\n";
        cout << "--------------------------------------------------------------------\n";
        cout << "1. Yeni Masraf Fisi Girisi (Fis Ekleme)\n";
        cout << "2. Fis Odeme Tamamlama\n";
        cout << "3. Gecikme Analizi ve Aciliyet Siralamasi (Cift Kriterli Bubble Sort)\n";
        cout << "4. Departman ve Kategori Bazli Harcama Dashboard Ozeti\n";
        cout << "5. Ay Sonu Personel Alacak / Borc (Maas Mahsuplasma) Ozeti\n";
        cout << "6. Fis Cikarma (Iptal Etme ve Finansal Bakiye Iadesi)\n";
        cout << "7. Genel Fis Raporu Dokumu\n";
        cout << "8. Kabul Testi / Sunum Icin Ornek Gecmis Tarihli Kayit Yukle\n";
        cout << "0. Cikis\n";
        cout << "Seciminiz: ";
        cin >> secim;

        if (cin.fail()) {
            cout << "[HATA] Gecersiz secim! Lutfen menudeki rakamlardan birini giriniz.\n";
            girisTamponunuTemizle();
            secim = -1;
            continue;
        }

        if (secim == 1) {
            // Kapasite kontrolu
            if (fisSayaci >= MAX_FIS) {
                cout << "\n[UYARI] Maksimum fis kapasitesine (" << MAX_FIS << ") ulasildi! Yeni kayit eklenemez.\n";
                continue;
            }

            cout << "\n--- YENI MASRAF FISI GIRISI (Fis ID: #" << fisSayaci << ") ---\n";

            // Departman secimi (0-2)
            int dept = -1;
            do {
                cout << "Departman Seciniz (0: Pazarlama, 1: BT, 2: IK): ";
                cin >> dept;
                if (cin.fail() || dept < 0 || dept >= DEPARTMAN_SAYISI) {
                    cout << "[HATA] Gecersiz departman kodu! 0, 1 veya 2 giriniz.\n";
                    girisTamponunuTemizle();
                    dept = -1;
                }
            } while (dept < 0 || dept >= DEPARTMAN_SAYISI);

            // Kategori secimi (0-2)
            int kat = -1;
            do {
                cout << "Kategori Seciniz (0: Yol, 1: Konaklama, 2: Yazilim/Egitim): ";
                cin >> kat;
                if (cin.fail() || kat < 0 || kat >= KATEGORI_SAYISI) {
                    cout << "[HATA] Gecersiz kategori kodu! 0, 1 veya 2 giriniz.\n";
                    girisTamponunuTemizle();
                    kat = -1;
                }
            } while (kat < 0 || kat >= KATEGORI_SAYISI);

            // Harcama tutari (> 0)
            double tutar = 0.0;
            do {
                cout << "Harcama Tutari (TL): ";
                cin >> tutar;
                if (cin.fail() || tutar <= 0.0) {
                    cout << "[HATA] Harcama tutari 0'dan buyuk bir sayi olmalidir!\n";
                    girisTamponunuTemizle();
                    tutar = 0.0;
                }
            } while (tutar <= 0.0);

            // Fis turu secimi (1 veya 2)
            int tur = 0;
            do {
                cout << "Fis Turu (1: Sirket Masrafi, 2: Sahsi Hatali Harcama): ";
                cin >> tur;
                if (cin.fail() || (tur != 1 && tur != 2)) {
                    cout << "[HATA] Gecersiz fis turu! 1 veya 2 giriniz.\n";
                    girisTamponunuTemizle();
                    tur = 0;
                }
            } while (tur != 1 && tur != 2);

            if (tur == 1) {
                // Sirket masrafi icin odeme vadesi (>= 0 gun)
                int vade = -1;
                do {
                    cout << "Odeme Vade Suresi (Gun, 0 veya pozitif tam sayi): ";
                    cin >> vade;
                    if (cin.fail() || vade < 0) {
                        cout << "[HATA] Vade suresi negatif olamaz! 0 veya pozitif tam sayi giriniz.\n";
                        girisTamponunuTemizle();
                        vade = -1;
                    }
                } while (vade < 0);

                // Bakiye ve limit kontrolu
                if (tutar > guncelButceler[dept]) {
                    double eksikTutar = tutar - guncelButceler[dept];
                    cout << "\n[BUTCE ASIMI TESPIT EDILDI]\n";
                    cout << "Departman       : " << departmanlar[dept] << "\n";
                    cout << "Kalan Bakiye    : " << guncelButceler[dept] << " TL\n";
                    cout << "Talep Edilen    : " << tutar << " TL\n";
                    cout << "Eksik Bakiye    : " << eksikTutar << " TL\n";

                    int yoneticiKarar = 0;
                    do {
                        cout << "Yonetici Onay Ekrani -> (1: Ek Butce Tanimla ve Onayla, 2: Reddet): ";
                        cin >> yoneticiKarar;
                        if (cin.fail() || (yoneticiKarar != 1 && yoneticiKarar != 2)) {
                            cout << "[HATA] Lutfen 1 veya 2 giriniz!\n";
                            girisTamponunuTemizle();
                            yoneticiKarar = 0;
                        }
                    } while (yoneticiKarar != 1 && yoneticiKarar != 2);

                    if (yoneticiKarar == 2) {
                        cout << "[REDDEDILDI] Fis yonetici tarafindan reddedildi. Kayit yapilmadi, bakiye degismedi.\n";
                        continue;
                    }
                    else {
                        double ekButce = 0.0;
                        do {
                            cout << "Tanimlanacak Ek Butce Tutari (En az " << eksikTutar << " TL): ";
                            cin >> ekButce;
                            if (cin.fail() || ekButce <= 0.0) {
                                cout << "[HATA] Gecerli bir pozitif ek butce tutari giriniz!\n";
                                girisTamponunuTemizle();
                                ekButce = 0.0;
                            }
                        } while (ekButce <= 0.0);

                        if (guncelButceler[dept] + ekButce < tutar) {
                            cout << "[IPTAL] Tanimlanan ek butce harcamayi karsilamaya yetmiyor. Islem iptal edildi.\n";
                            continue;
                        }

                        baslangicButceleri[dept] += ekButce;
                        guncelButceler[dept] += ekButce;
                        cout << "[ONAYLANDI] " << departmanlar[dept] << " departmanina " << ekButce
                            << " TL ek butce tanimlandi. Yeni Limit: " << baslangicButceleri[dept] << " TL\n";
                    }
                }

                // Onaylanan sirket masrafini 8 paralel diziye kaydet
                fisDepartman[fisSayaci] = dept;
                fisKategori[fisSayaci] = kat;
                fisTutar[fisSayaci] = tutar;
                fisTur[fisSayaci] = 1;
                fisKayitTarihi[fisSayaci] = time(0);
                fisVadeGun[fisSayaci] = vade;
                fisOdendi[fisSayaci] = false;
                fisIptal[fisSayaci] = false;

                // Butce dusumu, 2D matris guncellemesi ve personel alacagi
                guncelButceler[dept] -= tutar;
                kategoriHarcamalari[dept][kat] += tutar;
                maasaEklenecek += tutar;

                cout << "[KAYIT BASARILI] Sirket masrafi Fis #" << fisSayaci << " olarak kaydedildi.\n";
                cout << " -> " << departmanlar[dept] << " Kalan Butce: " << guncelButceler[dept] << " TL\n";

                // %20 kritik butce esik kontrolu
                if (guncelButceler[dept] < baslangicButceleri[dept] * 0.20) {
                    cout << " [KRITIK UYARI] " << departmanlar[dept]
                        << " departmani butcesi %20 kritik sinirinin altina dustu!\n";
                }

                fisSayaci++;

            }
            else {
                // Tur 2: Sahsi hatali harcama (Butceyi etkilemez, vade sorulmaz, maastan kesilir)
                fisDepartman[fisSayaci] = dept;
                fisKategori[fisSayaci] = kat;
                fisTutar[fisSayaci] = tutar;
                fisTur[fisSayaci] = 2;
                fisKayitTarihi[fisSayaci] = time(0);
                fisVadeGun[fisSayaci] = 0;
                fisOdendi[fisSayaci] = true; // Sirket odeme kuyruguna dahil edilmez
                fisIptal[fisSayaci] = false;

                maastanKesilecek += tutar;

                cout << "[KAYIT BASARILI] Sahsi hatali harcama Fis #" << fisSayaci << " olarak kaydedildi.\n";
                cout << " -> Departman butcesi etkilenmedi; tutar personel maas kesintisine eklendi.\n";

                fisSayaci++;
            }

        }
        else if (secim == 2) {
            if (fisSayaci == 0) {
                cout << "\n[BILGI] Sistemde henuz kayitli fis bulunmamaktadir.\n";
                continue;
            }

            cout << "\n--- ODEME BEKLEYEN AKTIF SIRKET MASRAFI FISLERI ---\n";
            int bekleyenSayisi = 0;
            cout << left << setw(8) << "Fis ID"
                << setw(14) << "Departman"
                << setw(18) << "Kategori"
                << right << setw(14) << "Tutar (TL)"
                << setw(12) << "Vade (Gun)" << "\n";
            cout << string(66, '-') << "\n";

            for (int i = 0; i < fisSayaci; i++) {
                if (fisTur[i] == 1 && !fisOdendi[i] && !fisIptal[i]) {
                    cout << left << setw(8) << i
                        << setw(14) << departmanlar[fisDepartman[i]]
                        << setw(18) << kategoriler[fisKategori[i]]
                        << right << setw(14) << fisTutar[i]
                        << setw(12) << fisVadeGun[i] << "\n";
                    bekleyenSayisi++;
                }
            }

            if (bekleyenSayisi == 0) {
                cout << "Su an odeme bekleyen aktif sirket masrafi fisi bulunmamaktadir.\n";
            }

            int arananId = -1;
            cout << "\nOdemesi tamamlanacak Fis ID numarasini giriniz: ";
            cin >> arananId;

            if (cin.fail() || arananId < 0 || arananId >= fisSayaci) {
                cout << "[HATA] Gecersiz Fis ID! Lutfen 0 ile " << (fisSayaci - 1) << " arasinda bir ID giriniz.\n";
                girisTamponunuTemizle();
                continue;
            }

            if (fisIptal[arananId]) {
                cout << "[UYARI] Fis #" << arananId << " daha once cikarilmis (iptal edilmis)! Iptal edilen fise odeme yapilamaz.\n";
            }
            else if (fisTur[arananId] == 2) {
                cout << "[BILGI] Fis #" << arananId << " sahsi hatali harcamadir; sirket tarafindan odenmez, maastan kesilir.\n";
            }
            else if (fisOdendi[arananId]) {
                cout << "[UYARI] Fis #" << arananId << " daha once odenmistir! Mukerrer odeme engellendi, bakiyeler degismedi.\n";
            }
            else {
                fisOdendi[arananId] = true;
                cout << "[ODEME TAMAMLANDI] Fis #" << arananId << " ('Odendi') olarak guncellendi.\n";
                cout << " -> Butce onay aninda dusuldugu icin departman bakiyesi degismedi.\n";
            }

        }
        else if (secim == 3) {
            if (fisSayaci == 0) {
                cout << "\n[BILGI] Sistemde henuz kayitli fis bulunmamaktadir.\n";
                continue;
            }

            time_t suAn = time(0);
            int indeksler[MAX_FIS];
            int kalanGunler[MAX_FIS];
            int gecenGunler[MAX_FIS];
            int siralanacakSayisi = 0;

            for (int i = 0; i < fisSayaci; i++) {
                if (fisTur[i] == 1 && !fisOdendi[i] && !fisIptal[i]) {
                    int gecenGun = static_cast<int>(difftime(suAn, fisKayitTarihi[i]) / 86400.0);
                    int kalanGun = fisVadeGun[i] - gecenGun;

                    kalanGunler[i] = kalanGun;
                    gecenGunler[i] = gecenGun;
                    indeksler[siralanacakSayisi] = i;
                    siralanacakSayisi++;
                }
            }

            if (siralanacakSayisi == 0) {
                cout << "\n[BILGI] Odeme bekleyen aktif sirket masrafi fisi bulunmamaktadir.\n";
                continue;
            }

            // Cift Kriterli Bubble Sort (Orijinal Fis ID'lerini korumak icin indeksler[] dizisi siralanir)
            // 1. Kriter: Kalan gun sayisina gore artan (en acil once)
            // 2. Kriter: Kalan gun esitse harcama tutarina gore azalan (buyuk tutar once)
            for (int i = 0; i < siralanacakSayisi - 1; i++) {
                for (int j = 0; j < siralanacakSayisi - i - 1; j++) {
                    int id1 = indeksler[j];
                    int id2 = indeksler[j + 1];

                    bool yerDegistir = false;
                    if (kalanGunler[id1] > kalanGunler[id2]) {
                        yerDegistir = true;
                    }
                    else if (kalanGunler[id1] == kalanGunler[id2] && fisTutar[id1] < fisTutar[id2]) {
                        yerDegistir = true;
                    }

                    if (yerDegistir) {
                        int temp = indeksler[j];
                        indeksler[j] = indeksler[j + 1];
                        indeksler[j + 1] = temp;
                    }
                }
            }

            cout << "\n=== ACILIYET SIRALI BEKLEYEN ODEMELER VE GECIKME ANALIZI ===\n";
            cout << left << setw(6) << "Sira"
                << setw(8) << "Fis ID"
                << setw(12) << "Departman"
                << setw(17) << "Kategori"
                << right << setw(13) << "Tutar (TL)"
                << setw(11) << "Kalan Gun"
                << "  " << left << "Durum / Uyari" << "\n";
            cout << string(92, '-') << "\n";

            for (int k = 0; k < siralanacakSayisi; k++) {
                int id = indeksler[k];
                string uyariMetni = "";

                if (kalanGunler[id] < 0) {
                    uyariMetni += "[VADE ASIMI: " + to_string(-kalanGunler[id]) + " gun gecikti] ";
                }
                if (gecenGunler[id] >= 20) {
                    uyariMetni += "[20 GUN BEKLEME UYARISI: " + to_string(gecenGunler[id]) + " gundur odenmedi]";
                }
                if (uyariMetni == "") {
                    uyariMetni = "Normal (Vade icinde)";
                }

                cout << left << setw(6) << (k + 1)
                    << setw(8) << id
                    << setw(12) << departmanlar[fisDepartman[id]]
                    << setw(17) << kategoriler[fisKategori[id]]
                    << right << setw(13) << fisTutar[id]
                    << setw(11) << kalanGunler[id]
                    << "  " << left << uyariMetni << "\n";
            }

        }
        else if (secim == 4) {
            cout << "\n================ KONSOL FINANSAL DASHBOARD OZETI ================\n";
            double toplamSirketButcesi = 0.0;
            double toplamSirketHarcamasi = 0.0;
            double toplamKalanButce = 0.0;

            cout << left << setw(14) << "Departman"
                << right << setw(15) << "Toplam Limit"
                << setw(15) << "Harcanan (TL)"
                << setw(15) << "Kalan (TL)"
                << setw(12) << "Kullanim %"
                << "  " << left << "Butce Durumu" << "\n";
            cout << string(88, '-') << "\n";

            for (int d = 0; d < DEPARTMAN_SAYISI; d++) {
                double harcanan = baslangicButceleri[d] - guncelButceler[d];
                double kullanimOrani = (baslangicButceleri[d] > 0.0)
                    ? (harcanan / baslangicButceleri[d]) * 100.0
                    : 0.0;
                string durum = (guncelButceler[d] < baslangicButceleri[d] * 0.20)
                    ? "KRITIK (<%20)"
                    : "NORMAL";

                cout << left << setw(14) << departmanlar[d]
                    << right << setw(15) << baslangicButceleri[d]
                    << setw(15) << harcanan
                    << setw(15) << guncelButceler[d]
                    << setw(11) << kullanimOrani << "%"
                    << "  " << left << durum << "\n";

                toplamSirketButcesi += baslangicButceleri[d];
                toplamSirketHarcamasi += harcanan;
                toplamKalanButce += guncelButceler[d];
            }

            cout << string(88, '-') << "\n";
            double genelOran = (toplamSirketButcesi > 0.0)
                ? (toplamSirketHarcamasi / toplamSirketButcesi) * 100.0
                : 0.0;
            cout << left << setw(14) << "GENEL TOPLAM"
                << right << setw(15) << toplamSirketButcesi
                << setw(15) << toplamSirketHarcamasi
                << setw(15) << toplamKalanButce
                << setw(11) << genelOran << "%\n\n";

            // Iki Boyutlu Dizi (kategoriHarcamalari[3][3]) Matris Raporu
            cout << "--- DEPARTMAN X KATEGORI HARCAMA MATRISI (TL ve Genel Pay %) ---\n";
            cout << left << setw(14) << "Departman";
            for (int k = 0; k < KATEGORI_SAYISI; k++) {
                cout << right << setw(22) << kategoriler[k];
            }
            cout << "\n" << string(80, '-') << "\n";

            for (int d = 0; d < DEPARTMAN_SAYISI; d++) {
                cout << left << setw(14) << departmanlar[d];
                for (int k = 0; k < KATEGORI_SAYISI; k++) {
                    double tutar = kategoriHarcamalari[d][k];
                    double pay = (toplamSirketHarcamasi > 0.0)
                        ? (tutar / toplamSirketHarcamasi) * 100.0
                        : 0.0;
                    cout << right << setw(13) << tutar << " (%" << setw(5) << setprecision(1) << pay << ")" << setprecision(2);
                }
                cout << "\n";
            }

        }
        else if (secim == 5) {
            cout << "\n=========== AY SONU PERSONEL ALACAK / BORC (MAAS) OZETI ===========\n";
            double netFark = maasaEklenecek - maastanKesilecek;
            cout << "Sirket Adina Onayli Masraflar (Maasa Eklenecek) : +" << maasaEklenecek << " TL\n";
            cout << "Sahsi Hatali Harcamalar (Maastan Kesilecek)      : -" << maastanKesilecek << " TL\n";
            cout << string(67, '-') << "\n";
            if (netFark > 0.0) {
                cout << "NET MAAS FARKI (Personele Odenecek Alacak)      : +" << netFark << " TL\n";
            }
            else if (netFark < 0.0) {
                cout << "NET MAAS FARKI (Personel Maasindan Kesinti)      : " << netFark << " TL\n";
            }
            else {
                cout << "NET MAAS FARKI                                   : 0.00 TL (Dengede)\n";
            }

        }
        else if (secim == 6) {
            // Fis Cikarma (Iptal Etme ve Finansal Bakiye Iadesi)
            if (fisSayaci == 0) {
                cout << "\n[BILGI] Sistemde cikarilacak kayitli fis bulunmamaktadir.\n";
                continue;
            }

            cout << "\n--- AKTIF FIS LISTESI (CIKARILABILIR KAYITLAR) ---\n";
            int aktifSayisi = 0;
            cout << left << setw(8) << "Fis ID"
                << setw(13) << "Departman"
                << setw(17) << "Kategori"
                << setw(10) << "Tur"
                << right << setw(13) << "Tutar (TL)"
                << "  " << left << "Durum" << "\n";
            cout << string(75, '-') << "\n";

            for (int i = 0; i < fisSayaci; i++) {
                if (!fisIptal[i]) {
                    string turMetni = (fisTur[i] == 1) ? "Sirket" : "Sahsi";
                    string durumMetni = (fisTur[i] == 2)
                        ? "Maastan Kesilecek"
                        : (fisOdendi[i] ? "Odendi" : "Bekliyor");

                    cout << left << setw(8) << i
                        << setw(13) << departmanlar[fisDepartman[i]]
                        << setw(17) << kategoriler[fisKategori[i]]
                        << setw(10) << turMetni
                        << right << setw(13) << fisTutar[i]
                        << "  " << left << durumMetni << "\n";
                    aktifSayisi++;
                }
            }

            if (aktifSayisi == 0) {
                cout << "Sistemde cikarilabilecek aktif fis bulunmamaktadir.\n";
                continue;
            }

            int iptalId = -1;
            cout << "\nCikarmak (iptal etmek) istediginiz Fis ID numarasini giriniz (0 - " << (fisSayaci - 1) << "): ";
            cin >> iptalId;

            if (cin.fail() || iptalId < 0 || iptalId >= fisSayaci) {
                cout << "[HATA] Gecersiz Fis ID! Lutfen 0 ile " << (fisSayaci - 1) << " arasinda bir ID giriniz.\n";
                girisTamponunuTemizle();
                continue;
            }

            if (fisIptal[iptalId]) {
                cout << "[UYARI] Fis #" << iptalId << " daha once zaten cikarilmis (iptal edilmis)!\n";
                continue;
            }

            // Kalici Fis ID duzenini bozmadan finansal iade ve bayrak guncellemesi
            int d = fisDepartman[iptalId];
            int k = fisKategori[iptalId];
            double t = fisTutar[iptalId];

            if (fisTur[iptalId] == 1) {
                guncelButceler[d] += t;
                kategoriHarcamalari[d][k] -= t;
                maasaEklenecek -= t;
                fisOdendi[iptalId] = true; // Odeme kuyrugundan cikar
                fisIptal[iptalId] = true;

                cout << "[FIS CIKARILDI] Fis #" << iptalId << " iptal edildi (diger Fis ID'leri korundu).\n";
                cout << " -> " << departmanlar[d] << " butcesine " << t << " TL iade edildi. Guncel Butce: "
                    << guncelButceler[d] << " TL\n";
            }
            else {
                maastanKesilecek -= t;
                fisIptal[iptalId] = true;

                cout << "[FIS CIKARILDI] Sahsi harcama Fis #" << iptalId << " iptal edildi.\n";
                cout << " -> Personel maas kesintisi borcundan " << t << " TL dusuldu.\n";
            }

        }
        else if (secim == 7) {
            // Genel Fis Raporu Dokumu
            if (fisSayaci == 0) {
                cout << "\n[BILGI] Raporlanacak kayitli fis bulunmamaktadir.\n";
                continue;
            }

            double aktifSirketToplam = 0.0;
            double aktifSahsiToplam = 0.0;
            int iptalSayisi = 0;

            cout << "\n======================= GENEL FIS RAPORU DOKUMU =======================\n";
            cout << left << setw(8) << "Fis ID"
                << setw(13) << "Departman"
                << setw(17) << "Kategori"
                << setw(9) << "Tur"
                << right << setw(13) << "Tutar (TL)"
                << setw(10) << "Vade"
                << "  " << left << "Kayit Durumu" << "\n";
            cout << string(88, '-') << "\n";

            for (int i = 0; i < fisSayaci; i++) {
                string turMetni = (fisTur[i] == 1) ? "Sirket" : "Sahsi";
                string vadeMetni = (fisTur[i] == 1) ? (to_string(fisVadeGun[i]) + " gun") : "-";
                string durumMetni;

                if (fisIptal[i]) {
                    durumMetni = "IPTAL EDILDI";
                    iptalSayisi++;
                }
                else if (fisTur[i] == 2) {
                    durumMetni = "Maastan Kesilecek";
                    aktifSahsiToplam += fisTutar[i];
                }
                else {
                    durumMetni = fisOdendi[i] ? "Odendi" : "Bekliyor";
                    aktifSirketToplam += fisTutar[i];
                }

                cout << left << setw(8) << i
                    << setw(13) << departmanlar[fisDepartman[i]]
                    << setw(17) << kategoriler[fisKategori[i]]
                    << setw(9) << turMetni
                    << right << setw(13) << fisTutar[i]
                    << setw(10) << vadeMetni
                    << "  " << left << durumMetni << "\n";
            }

            double toplamKalan = guncelButceler[0] + guncelButceler[1] + guncelButceler[2];
            cout << string(88, '-') << "\n";
            cout << "Toplam Kayitli Fis Sayisi     : " << fisSayaci << " adet (Aktif: "
                << (fisSayaci - iptalSayisi) << ", Iptal: " << iptalSayisi << ")\n";
            cout << "Aktif Sirket Masrafi Toplami  : " << aktifSirketToplam << " TL\n";
            cout << "Aktif Sahsi Harcama Toplami   : " << aktifSahsiToplam << " TL\n";
            cout << "Genel Kalan Kullanilabilir B. : " << toplamKalan << " TL\n";
            cout << "=======================================================================\n";

        }
        else if (secim == 8) {
            // Kabul testleri ve sunum gosterimi icin gecmis tarihli ornek veri yukleme modu
            if (fisSayaci + 4 > MAX_FIS) {
                cout << "\n[UYARI] Ornek kayitlar icin yeterli kapasite kalmadi!\n";
                continue;
            }
            // Ornek 4 fis: (1) 6 gun once girilmis 5 gun vadeli fis (Vade asimi),
            // (2) 21 gun once girilmis 30 gun vadeli fis (20 gun bekleme uyarisi),
            // (3) ve (4) Ayni vadede (3 gun) 200 TL ve 500 TL iki fis (Cift kriterli siralama testi)
            int ornekDept[4] = { 0, 1, 2, 2 };
            int ornekKat[4] = { 0, 2, 1, 2 };
            double ornekTutar[4] = { 450.0, 1200.0, 200.0, 500.0 };
            int ornekGunOnce[4] = { 6, 21, 0, 0 };
            int ornekVade[4] = { 5, 30, 3, 3 };

            bool butceYeterli = true;
            double gereksinim[DEPARTMAN_SAYISI] = { 0.0, 0.0, 0.0 };
            for (int m = 0; m < 4; m++) {
                gereksinim[ornekDept[m]] += ornekTutar[m];
            }
            for (int d = 0; d < DEPARTMAN_SAYISI; d++) {
                if (guncelButceler[d] < gereksinim[d]) {
                    butceYeterli = false;
                }
            }

            if (!butceYeterli) {
                cout << "\n[UYARI] Ornek senaryo verilerini (Pazarlama: 450, BT: 1200, IK: 700 TL) yuklemek icin guncel butceler yetersiz!\n";
                continue;
            }

            time_t simdi = time(0);
            for (int m = 0; m < 4; m++) {
                int d = ornekDept[m];
                int k = ornekKat[m];
                double t = ornekTutar[m];

                fisDepartman[fisSayaci] = d;
                fisKategori[fisSayaci] = k;
                fisTutar[fisSayaci] = t;
                fisTur[fisSayaci] = 1;
                fisKayitTarihi[fisSayaci] = simdi - (ornekGunOnce[m] * 86400);
                fisVadeGun[fisSayaci] = ornekVade[m];
                fisOdendi[fisSayaci] = false;
                fisIptal[fisSayaci] = false;

                guncelButceler[d] -= t;
                kategoriHarcamalari[d][k] += t;
                maasaEklenecek += t;
                fisSayaci++;
            }
            cout << "\n[TEST MODU] 4 adet ornek sirket fisi (gecmis tarihli kayitlar dahil) basariyla yuklendi.\n";
            cout << " -> Secenek 3 ile gecikme uyarilarini, Secenek 6 ile fis cikarmayi, Secenek 7 ile raporu inceleyebilirsiniz.\n";

        }
        else if (secim == 0) {
            cout << "\nProgram sonlandiriliyor. Iyi calismalar!\n";
        }
        else {
            cout << "[HATA] Gecersiz menu secimi! Lutfen 0 ile 8 arasinda bir deger giriniz.\n";
        }

    } while (secim != 0);

    return 0;
}