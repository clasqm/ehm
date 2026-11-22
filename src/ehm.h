#ifndef EHM_H
#define EHM_H

#include <QMainWindow>
#include <QLabel>
#include <QString>
#include <QStringList>
#include "hakkinda.h"


namespace Ui {
    class ehm;
}

class ehm : public QMainWindow
{
    Q_OBJECT

public:
    explicit ehm(QWidget *parent = 0);
    ~ehm();
    QString surum;

    // Bu işlevler sinyallere bağlanmadığı için Qt5 moc'un slot imzası
    // kısıtlarına takılmamaları adına normal üye işlev olarak tutuluyor.
    void fonkSifirla();
    void fonkbtn(QString);
    void fonkVirgulKontrol();
    void fonkIslem();
    void fonkIslem2(QStringList &diziPro,QString isaret);
    void fonkIslemTuru();
    void fonkIslemPro(QString,QString,bool);
    void fonkTrigIslemIS(QString);
    void fonkTrigIslemIO(QStringList &diziPro,bool &trigVar,QString,QString);
    void fonkYerDegistir(QStringList &diziPro,int,double);
    double fonkDonusum(int,double);
    void fonkDegistirTur(QLabel*,QLabel*,bool);
    void islemDurumunuSifirla();
    void hataGoster(const QString &mesaj);
    bool trigHesapla(const QString &islem,double deger,double &degerSonuc) const;
    bool tersTrigonometri(const QString &islem) const;
    bool faktoriyel(double deger,double &degerSonuc) const;
    int triTuru() const;
    int logTuru() const;

public slots:
    void fonkHakkinda();
    void fonkbtn1();
    void fonkbtn2();
    void fonkbtn3();
    void fonkbtn4();
    void fonkbtn5();
    void fonkbtn6();
    void fonkbtn7();
    void fonkbtn8();
    void fonkbtn9();
    void fonkbtn0();
    void fonkVirgul();
    void fonkTemizle();
    void fonkToplama();
    void fonkCikarma();
    void fonkCarpma();
    void fonkBolme();
    void fonkEsittir();
    void fonkGeriAl();
    void fonkIsaret();
    void fonkKarekok();
    void fonkYuzde();
    void fonkUs();
    void fonk1bolu();
    void fonkFakt();
    void fonkGelismis();
    void fonkBasit();
    void fonkSin();
    void fonkCos();
    void fonkTan();
    void fonkCot();
    void fonkPi();
    void fonkE();
    void fonkArcsin();
    void fonkArccos();
    void fonkArctan();
    void fonkArccot();
    void fonkSinh();
    void fonkCosh();
    void fonkTanh();
    void fonkCoth();
    void fonkLog();
    void fonkGecmis();
    void fonkGecmisSil();
    void fonkGecmisKaydet();
    void fonkQtHakkinda();
    void fonkDegistirIO();
    void fonkDegistirIS();
    void fonkMod();
    void fonkParantezAc();
    void fonkParantezKapa();
    void fonkCarpanAyir();

private:
    Ui::ehm *ui;
    hakkinda formHakkinda;
};

#endif // EHM_H
