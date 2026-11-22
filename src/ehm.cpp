#include "ehm.h"
#include "ui_ehm.h"
#include <QMessageBox>
#include <math.h>
#include <QFileDialog>
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QStringList>
#include <QStatusBar>
#include <QTextCodec>
#include <QDebug>
#include <QLabel>

QString islem;
QString onceki;
QString sonucKS="0";
QString geciciSayi2;
QString geciciSayi1;
QString yedektext;
QString yedektextSon;
QString yedektextBas;
QString diziyeIsaret;
QString silinecek;
QString oncekiCarpanAyir;
QStringList Dizi;
QStringList DiziIslemisareti;
QStringList DiziParantez;
QStringList DiziCarpanAyir;
bool devam=true;
bool islemSirasi=false;
bool islemOnceligi=true;
bool mevcutToplama=false;
bool mevcutCikarma=false;
bool mevcutCarpma=false;
bool mevcutBolme=false;
bool mevcutEsittir=false;
bool mevcutUs=false;
bool mevcutFakt=false;
bool mevcutSin=false;
bool mevcutCos=false;
bool mevcutTan=false;
bool mevcutCot=false;
bool mevcutArcsin=false;
bool mevcutArccos=false;
bool mevcutArctan=false;
bool mevcutArccot=false;
bool mevcutSinh=false;
bool mevcutCosh=false;
bool mevcutTanh=false;
bool mevcutCoth=false;
bool mevcutLog=false;
bool mevcutYuzde=false;
bool mevcutMod=false;
bool mevcutKok=false;
bool mevcutParantez=false;
bool islemVar=false;
bool sifirVar=false;
bool virgulVar=false;
bool ikiliIslem=false;
bool ilkSayi=true;
bool satirIlkSayi=true;
bool esittirVar=false;
bool hataVar=false;
bool kokVar=false;
bool sinVar=false;
bool cosVar=false;
bool tanVar=false;
bool cotVar=false;
bool arcsinVar=false;
bool arccosVar=false;
bool arctanVar=false;
bool arccotVar=false;
bool logVar=false;
bool faktVar=false;
bool yuzdeVar=false;
bool modVar=false;
bool parantezVar=false;
bool sinhVar=false;
bool coshVar=false;
bool tanhVar=false;
bool cothVar=false;
bool carpanAyirVar=false;
double sonuc=0;
double sonucK=0;
double geciciSonuc=0;
double sayi2=0;
double sayi1=0;
double oncekiDouble=0;
double tri=0;
const double pi=3.14159265358979323846;
const double e=2.71828182845904523536;
int islemSayac=0;
int DiziSayac=0;
int yer=0;
int satirSayac=1;
int parantezAcSayac=0;
int parantezKapaSayac=0;
long long oncekiSayi=0;
QString hataMesaji;
QLabel *labelIS;
QLabel *labelIO;

// Sonuçların altı anlamlı basamağa yuvarlanmasını engeller.
static QString sayiMetni(double deger)
{
    if(qIsNaN(deger)==true || qIsInf(deger)==true)
    {
        return QString::number(deger);
    }
    return QString::number(deger,'g',15);
}

// Ara işlemlerde kullanılan gösterim: kayıpsız geri okunur.
static QString tokenMetni(double deger)
{
    return QString::number(deger,'g',17);
}

ehm::ehm(QWidget *parent) : QMainWindow(parent),ui(new Ui::ehm)
{
    surum="ehm 0.6";
    // Qt5: kaynak dosyalar UTF-8 olarak derlendiği için setCodecForCStrings()
    // ve setCodecForTr() kaldırıldı; sadece yerel kodlayıcı ayarlanıyor.
    QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
    labelIS = new QLabel(surum+" : "+QObject::tr("İşlem Sırası Etkin"));
    labelIO = new QLabel(surum+" : "+QObject::tr("İşlem Önceliği Etkin"));
    ui->setupUi(this);
    fonkBasit();
    fonkIslemTuru();
    layout()->setSizeConstraint(QLayout::SetFixedSize);
    connect(ui->btnGizle,SIGNAL(clicked()),this,SLOT(fonkGelismis()));
    connect(ui->btnGecmis,SIGNAL(clicked()),this,SLOT(fonkGecmis()));
    connect(ui->btn1,SIGNAL(clicked()),this,SLOT(fonkbtn1()));
    connect(ui->btn2,SIGNAL(clicked()),this,SLOT(fonkbtn2()));
    connect(ui->btn3,SIGNAL(clicked()),this,SLOT(fonkbtn3()));
    connect(ui->btn4,SIGNAL(clicked()),this,SLOT(fonkbtn4()));
    connect(ui->btn5,SIGNAL(clicked()),this,SLOT(fonkbtn5()));
    connect(ui->btn6,SIGNAL(clicked()),this,SLOT(fonkbtn6()));
    connect(ui->btn7,SIGNAL(clicked()),this,SLOT(fonkbtn7()));
    connect(ui->btn8,SIGNAL(clicked()),this,SLOT(fonkbtn8()));
    connect(ui->btn9,SIGNAL(clicked()),this,SLOT(fonkbtn9()));
    connect(ui->btn0,SIGNAL(clicked()),this,SLOT(fonkbtn0()));
    connect(ui->btnVirgul,SIGNAL(clicked()),this,SLOT(fonkVirgul()));
    connect(ui->btnTemizle,SIGNAL(clicked()),this,SLOT(fonkTemizle()));
    connect(ui->btnToplama,SIGNAL(clicked()),this,SLOT(fonkToplama()));
    connect(ui->btnCikarma,SIGNAL(clicked()),this,SLOT(fonkCikarma()));
    connect(ui->btnCarpma,SIGNAL(clicked()),this,SLOT(fonkCarpma()));
    connect(ui->btnBolme,SIGNAL(clicked()),this,SLOT(fonkBolme()));
    connect(ui->btnEsittir,SIGNAL(clicked()),this,SLOT(fonkEsittir()));
    connect(ui->btnGeriAl,SIGNAL(clicked()),this,SLOT(fonkGeriAl()));
    connect(ui->btnIsaret,SIGNAL(clicked()),this,SLOT(fonkIsaret()));
    connect(ui->btnKarekok,SIGNAL(clicked()),this,SLOT(fonkKarekok()));
    connect(ui->btnYuzde,SIGNAL(clicked()),this,SLOT(fonkYuzde()));
    connect(ui->btnUs,SIGNAL(clicked()),this,SLOT(fonkUs()));
    connect(ui->btn1bolu,SIGNAL(clicked()),this,SLOT(fonk1bolu()));
    connect(ui->btnFakt,SIGNAL(clicked()),this,SLOT(fonkFakt()));
    connect(ui->btnSin,SIGNAL(clicked()),this,SLOT(fonkSin()));
    connect(ui->btnCos,SIGNAL(clicked()),this,SLOT(fonkCos()));
    connect(ui->btnTan,SIGNAL(clicked()),this,SLOT(fonkTan()));
    connect(ui->btnCot,SIGNAL(clicked()),this,SLOT(fonkCot()));
    connect(ui->btnPi,SIGNAL(clicked()),this,SLOT(fonkPi()));
    connect(ui->btnE,SIGNAL(clicked()),this,SLOT(fonkE()));
    connect(ui->btnArcsin,SIGNAL(clicked()),this,SLOT(fonkArcsin()));
    connect(ui->btnArccos,SIGNAL(clicked()),this,SLOT(fonkArccos()));
    connect(ui->btnArctan,SIGNAL(clicked()),this,SLOT(fonkArctan()));
    connect(ui->btnArccot,SIGNAL(clicked()),this,SLOT(fonkArccot()));
    connect(ui->btnLog,SIGNAL(clicked()),this,SLOT(fonkLog()));
    connect(ui->btnMod,SIGNAL(clicked()),this,SLOT(fonkMod()));
    connect(ui->btnGecmisSil,SIGNAL(clicked()),this,SLOT(fonkGecmisSil()));
    connect(ui->btnGecmisKaydet,SIGNAL(clicked()),this,SLOT(fonkGecmisKaydet()));
    connect(ui->btnParantezAc,SIGNAL(clicked()),this,SLOT(fonkParantezAc()));
    connect(ui->btnParantezKapa,SIGNAL(clicked()),this,SLOT(fonkParantezKapa()));
    connect(ui->actionQtHakkinda,SIGNAL(triggered()),this,SLOT(fonkQtHakkinda()));
    connect(ui->actionEhmHakkinda,SIGNAL(triggered()),this,SLOT(fonkHakkinda()));
    connect(ui->actionGelismis,SIGNAL(triggered()),this,SLOT(fonkGelismis()));
    connect(ui->actionGecmis,SIGNAL(triggered()),this,SLOT(fonkGecmis()));
    connect(ui->actionBasit2,SIGNAL(triggered()),this,SLOT(fonkBasit()));
    connect(ui->actionIslemOnceligi,SIGNAL(triggered()),this,SLOT(fonkDegistirIO()));
    connect(ui->actionIslemSirasi,SIGNAL(triggered()),this,SLOT(fonkDegistirIS()));
    connect(ui->btnSinh,SIGNAL(clicked()),this,SLOT(fonkSinh()));
    connect(ui->btnCosh,SIGNAL(clicked()),this,SLOT(fonkCosh()));
    connect(ui->btnTanh,SIGNAL(clicked()),this,SLOT(fonkTanh()));
    connect(ui->btnCoth,SIGNAL(clicked()),this,SLOT(fonkCoth()));
    connect(ui->btnCarpanAyir,SIGNAL(clicked()),this,SLOT(fonkCarpanAyir()));
}

// ehm.ui içindeki öğe sıraları:
//   cbTri -> 0 radyan, 1 derece, 2 grad
//   cbLog -> 0 log10, 1 log2, 2 ln
// Görünen metinler çevrilebildiği için karşılaştırmalar metne değil seçili
// sıraya göre yapılır; böylece dil değişimi hesaplamayı bozmaz.
int ehm::triTuru() const
{
    return ui->cbTri->currentIndex();
}

int ehm::logTuru() const
{
    return ui->cbLog->currentIndex();
}

void ehm::fonkIslemTuru()
{
    if(islemOnceligi==true)
    {
        ui->statusBar->addWidget(labelIO);
        ui->btnIsaret->setEnabled(false);
        ui->btn1bolu->setEnabled(false);
    }
    else if(islemSirasi==true)
    {
        ui->statusBar->addWidget(labelIS);
    }
}

void ehm::fonkDegistirTur(QLabel *labelTuru,QLabel *digerLabelTuru,bool islemTuru)
{
    labelTuru->show();
    digerLabelTuru->hide();
    ui->ekran->setText("");
    islemDurumunuSifirla();
    ui->statusBar->addWidget(labelTuru);
    if(islemTuru==islemSirasi)
    {
        islemSirasi=true;
        islemOnceligi=false;
        ui->btnIsaret->setEnabled(true);
        ui->btn1bolu->setEnabled(true);
        ui->btnParantezAc->setEnabled(false);
        ui->btnParantezKapa->setEnabled(false);
        ui->actionIslemSirasi->setChecked(true);
        ui->actionIslemOnceligi->setChecked(false);
    }
    else if(islemTuru==islemOnceligi)
    {
        islemSirasi=false;
        islemOnceligi=true;
        ui->btnIsaret->setEnabled(false);
        ui->btn1bolu->setEnabled(false);
        ui->btnParantezAc->setEnabled(true);
        ui->btnParantezKapa->setEnabled(true);
        ui->actionIslemSirasi->setChecked(false);
        ui->actionIslemOnceligi->setChecked(true);
    }
}

void ehm::fonkDegistirIO()
{
    fonkDegistirTur(labelIO,labelIS,islemOnceligi);
}

void ehm::fonkDegistirIS()
{
    fonkDegistirTur(labelIS,labelIO,islemSirasi);
}

void ehm::fonkHakkinda()
{
    if(formHakkinda.isHidden()==true)
    {
        formHakkinda.show();
    }
    else
    {
        formHakkinda.hide();
    }
}

void ehm::fonkQtHakkinda()
{
    QMessageBox::aboutQt(this,tr("Qt hakkında"));
}

void ehm::fonkGelismis()
{
    if(ui->gbMat->isHidden()==true)
    {
        ui->gbMat->show();
        ui->btnGizle->setText(QChar(0x2191));
        ui->actionGelismis->setChecked(true);
    }
    else
    {
        ui->gbMat->hide();
        ui->btnGizle->setText(QChar(0x2193));
        ui->actionGelismis->setChecked(false);
    }
}

void ehm::fonkGecmis()
{
    if(ui->gbGecmis->isHidden()==true)
    {
        ui->gbGecmis->show();
        ui->actionGecmis->setChecked(true);
    }
    else
    {
        ui->gbGecmis->hide();
        ui->actionGecmis->setChecked(false);
    }
}

void ehm::fonkBasit()
{
    ui->gbMat->hide();
    ui->gbGecmis->hide();
    ui->actionBasit2->setChecked(true);
    ui->actionGecmis->setChecked(false);
    ui->actionGelismis->setChecked(false);
}

void ehm::fonkGecmisSil()
{
    ui->textGecmis->clear();
    satirSayac=1;
    ui->statusBar->showMessage(surum+" : "+tr("Geçmiş Silindi"),10000);
}

void ehm::fonkGecmisKaydet()
{
    QString dosya = QFileDialog::getSaveFileName(this,tr("Kaydet"),QDir::homePath()+"/untitled.txt",tr("Metin Dosyaları(*.txt);;Tüm Dosyalar(*.*)"));
    if(dosya.isEmpty()==true)
    {
        return;
    }
    QFile f(dosya);
    if(f.open(QIODevice::WriteOnly))
    {
        QTextStream out(&f);
        out<<ui->textGecmis->toPlainText();
        out.flush();
        ui->statusBar->showMessage(surum+" : "+tr("Geçmiş Kaydedildi"),10000);
    }
}

void ehm::fonkSifirla()
{
    mevcutToplama=false;
    mevcutCikarma=false;
    mevcutCarpma=false;
    mevcutBolme=false;
    mevcutEsittir=false;
    mevcutUs=false;
    mevcutFakt=false;
    mevcutSin=false;
    mevcutCos=false;
    mevcutTan=false;
    mevcutCot=false;
    mevcutArcsin=false;
    mevcutArccos=false;
    mevcutArctan=false;
    mevcutArccot=false;
    mevcutSinh=false;
    mevcutCosh=false;
    mevcutTanh=false;
    mevcutCoth=false;
    mevcutLog=false;
    mevcutYuzde=false;
    mevcutMod=false;
    mevcutKok=false;
    mevcutParantez=false;
}

void ehm::islemDurumunuSifirla()
{
    fonkSifirla();
    sinVar=false;
    cosVar=false;
    tanVar=false;
    cotVar=false;
    arcsinVar=false;
    arccosVar=false;
    arctanVar=false;
    arccotVar=false;
    sinhVar=false;
    coshVar=false;
    tanhVar=false;
    cothVar=false;
    logVar=false;
    faktVar=false;
    yuzdeVar=false;
    modVar=false;
    kokVar=false;
    parantezVar=false;
    carpanAyirVar=false;
    Dizi.clear();
    DiziIslemisareti.clear();
    DiziParantez.clear();
    DiziCarpanAyir.clear();
    islemSayac=0;
    DiziSayac=0;
    yer=0;
    parantezAcSayac=0;
    parantezKapaSayac=0;
    islem="";
    islemVar=false;
    ikiliIslem=false;
    ilkSayi=true;
    satirIlkSayi=true;
    sifirVar=false;
    virgulVar=false;
    esittirVar=false;
    onceki="";
    oncekiCarpanAyir="";
    geciciSayi1="0";
    geciciSayi2="0";
    geciciSonuc=0;
    sayi1=0;
    sayi2=0;
    sonuc=0;
    sonucK=0;
    sonucKS="0";
    oncekiDouble=0;
    tri=0;
}

void ehm::hataGoster(const QString &mesaj)
{
    QMessageBox::warning(this,tr("Hata"),mesaj);
    ui->ekran->setText("");
    islemDurumunuSifirla();
    hataVar=false;
}

void ehm::fonkbtn(QString btn)
{
    if(islemSirasi==true)
    {
        fonkSifirla();
        if(islemVar==true)
        {
            ui->ekran->setText("");
            islemVar=false;
        }
        if(sifirVar==true)
        {
            ui->ekran->setText(btn);
        }
        else
        {
            onceki= ui->ekran->text();
            onceki.append(btn);
            ui->ekran->setText(onceki);
        }
        sifirVar=false;
        ikiliIslem=false;
    }
    else if(islemOnceligi==true)
    {
        if(mevcutEsittir==true)
        {
            ui->ekran->setText("");
            fonkSifirla();
        }
        onceki= ui->ekran->text();
        onceki.append(btn);
        ui->ekran->setText(onceki);
    }
}

void ehm::fonkbtn1()
{
    fonkbtn("1");
}

void ehm::fonkbtn2()
{
     fonkbtn("2");
}

void ehm::fonkbtn3()
{
     fonkbtn("3");
}

void ehm::fonkbtn4()
{
    fonkbtn("4");
}

void ehm::fonkbtn5()
{
     fonkbtn("5");
}

void ehm::fonkbtn6()
{
     fonkbtn("6");
}

void ehm::fonkbtn7()
{
     fonkbtn("7");
}

void ehm::fonkbtn8()
{
     fonkbtn("8");
}

void ehm::fonkbtn9()
{
     fonkbtn("9");
}

void ehm::fonkbtn0()
{
    fonkSifirla();
    if(islemSirasi==true)
    {
        if(islemVar==true)
        {
            ui->ekran->setText("");
            islemVar=false;
        }
        if(ui->ekran->text()=="")
        {
            ui->ekran->setText("0");
            sifirVar=true;
        }
        else if(sifirVar==false)
        {
            onceki=ui->ekran->text();
            onceki.append("0");
            ui->ekran->setText(onceki);
        }
        ikiliIslem=false;
    }
    else if(islemOnceligi==true)
    {
        fonkbtn("0");
    }
}

void ehm::fonkParantezAc()
{
    if(islemOnceligi==false)
    {
        return;
    }
    fonkIslemPro("parantezAc","(",mevcutParantez);
    parantezAcSayac=parantezAcSayac+1;
    parantezVar=true;
}

void ehm::fonkParantezKapa()
{
    if(islemOnceligi==false)
    {
        return;
    }
    if(parantezAcSayac<=parantezKapaSayac)
    {
        return;
    }
    fonkIslemPro("parantezKapa",")",mevcutParantez);
    parantezKapaSayac=parantezKapaSayac+1;
}

void ehm::fonkVirgul()
{
    if(islemSirasi==true)
    {
        if(virgulVar==false)
        {
            islemVar=false;
            if(ui->ekran->text()=="")
            {
                ui->ekran->setText("0.");
                virgulVar=true;
            }
            else
            {
                onceki=ui->ekran->text();
                onceki.append(".");
                ui->ekran->setText(onceki);
                virgulVar=true;
            }
        }
        sifirVar=false;
    }
    else if(islemOnceligi==true)
    {
        if(ui->ekran->text()=="")
        {
            ui->ekran->setText("0.");
            virgulVar=true;
        }
        if(virgulVar==false)
        {
            onceki= ui->ekran->text();
            onceki.append(".");
            ui->ekran->setText(onceki);
            virgulVar=true;
        }
    }

}

void ehm::fonkVirgulKontrol()
{
    sonucK=sonuc;
    sonucK=sonucK*10;
    sonucKS=QString::number(sonucK);
    int size=sonucKS.size();
    sonucKS.remove(0,size-1);
}

void ehm::fonkTemizle()
{
    ui->ekran->setText("");
    ui->textGecmis->insertPlainText("\n");
    if(satirSayac>1)
    {
        satirSayac=satirSayac-1;
    }
    islemDurumunuSifirla();
    hataVar=false;
}

void ehm::fonkIslemPro(QString islemAdi,QString islemIsareti,bool mevcutIslem)
{
    if(islemSirasi==true)
    {
        if(mevcutIslem==false)
        {
            fonkEsittir();
            if(ui->ekran->text().isEmpty()==true)
            {
                return;
            }
            if(satirIlkSayi==true)
            {
                ui->textGecmis->insertPlainText(QString::number(satirSayac)+" -> "+ui->ekran->text());
                satirIlkSayi=false;
                satirSayac=satirSayac+1;
            }
            else
            {
                ui->textGecmis->insertPlainText(ui->ekran->text());
            }
            if(islem!=islemAdi)
            {
                ilkSayi=true;
            }
            if(islemAdi=="mod")
            {
                onceki=ui->ekran->text();
                onceki.append("mod");
                ui->ekran->setText(onceki);
                ui->textGecmis->insertPlainText(" mod ");
            }
            else
            {
                ui->textGecmis->insertPlainText(" "+islemIsareti+" ");
            }
            islem=islemAdi;
            islemVar=true;
            fonkIslem();
            mevcutIslem=true;
            mevcutEsittir=true;
            ikiliIslem=true;
            sonucKS="0";
        }
    }
    else if(islemOnceligi==true)
    {
        if(carpanAyirVar==true)
        {
            QString text;
            text=ui->ekran->text();
            text.replace(oncekiCarpanAyir,QString::number(oncekiSayi));
            ui->ekran->setText(text);
            carpanAyirVar=false;
        }
        onceki= ui->ekran->text();
        if(islemIsareti=="]")
        {
            onceki.append("sin");
        }
        else if(islemIsareti=="[")
        {
            onceki.append("cos");
        }
        else if(islemIsareti=="}")
        {
            onceki.append("tan");
        }
        else if(islemIsareti=="{")
        {
            onceki.append("cot");
        }
        else if(islemIsareti=="?")
        {
            onceki.append("arcsin");
        }
        else if(islemIsareti=="&")
        {
            onceki.append("arccos");
        }
        else if(islemIsareti=="<")
        {
            onceki.append("arctan");
        }
        else if(islemIsareti==">")
        {
            onceki.append("arccot");
        }
        else if(islemIsareti=="e")
        {
            onceki.append("sinh");
        }
        else if(islemIsareti=="r")
        {
            onceki.append("cosh");
        }
        else if(islemIsareti=="t")
        {
            onceki.append("tanh");
        }
        else if(islemIsareti=="y")
        {
            onceki.append("coth");
        }
        else if(islemIsareti=="|")
        {
            if(logTuru()==2)
            {
                onceki.append("ln");
            }
            else
            {
                onceki.append("log");
            }
        }
        else if(islemIsareti=="*")
        {
            onceki.append("mod");
        }
        else
        {
            onceki.append(islemIsareti);
        }
        DiziIslemisareti.append(islemIsareti);
        ui->ekran->setText(onceki);
        islemSayac=islemSayac+1;
        virgulVar=false;
        fonkSifirla();
    }
}

void ehm::fonkToplama()
{
    fonkIslemPro("toplama","+",mevcutToplama);
    virgulVar=false;
}

void ehm::fonkCikarma()
{
    fonkIslemPro("cikarma","-",mevcutCikarma);
    virgulVar=false;
}

void ehm::fonkCarpma()
{
    fonkIslemPro("carpma","x",mevcutCarpma);
    virgulVar=false;
}

void ehm::fonkBolme()
{
    fonkIslemPro("bolme","/",mevcutBolme);
    virgulVar=false;
}

void ehm::fonkUs()
{
    fonkIslemPro("us","^",mevcutUs);
}

void ehm::fonkIslem()
{
    if(islemSirasi==true)
    {
        if(carpanAyirVar==true)
        {
            QString metin=ui->ekran->text();
            metin.replace(oncekiCarpanAyir,QString::number(oncekiSayi));
            ui->ekran->setText(metin);
            carpanAyirVar=false;
        }
        if(ilkSayi==true)
        {
                sayi1=ui->ekran->text().toDouble();
                ilkSayi=false;
        }
        else
        {
            sayi2=ui->ekran->text().toDouble();
            bool hesaplandi=true;
            if(islem=="toplama")
            {
                sonuc=sayi1+sayi2;
            }
            else if(islem=="cikarma")
            {
                sonuc=sayi1-sayi2;
            }
            else if(islem=="carpma")
            {
                sonuc=sayi1*sayi2;
            }
            else if(islem=="bolme")
            {
                if(sayi2==0)
                {
                    hataGoster(tr("Sıfıra bölme hatası"));
                    return;
                }
                sonuc=sayi1/sayi2;
            }
            else if(islem=="mod")
            {
                if(sayi2==0)
                {
                    hataGoster(tr("Sıfıra bölme hatası"));
                    return;
                }
                sonuc=fmod(sayi1,sayi2);
            }
            else if(islem=="us")
            {
                sonuc=pow(sayi1,sayi2);
                if(qIsNaN(sonuc)==true || qIsInf(sonuc)==true)
                {
                    hataGoster(tr("Tanımsız işlem"));
                    return;
                }
            }
            else
            {
                hesaplandi=false;
            }
            if(hesaplandi==true)
            {
                ui->ekran->setText(sayiMetni(sonuc));
                sayi1=sonuc;
                ui->textGecmis->insertPlainText(sayiMetni(sayi2)+"= "+sayiMetni(sonuc)+"\n");
                satirIlkSayi=true;
            }
        }
    }
    else if(islemOnceligi==true)
    {
        int eksikParantez=parantezAcSayac-parantezKapaSayac;
        if(eksikParantez!=0)
        {
            parantezAcSayac=0;
            parantezKapaSayac=0;
            parantezVar=false;
            hataGoster(tr("Parantezler eşleşmiyor"));
            return;
        }
            yedektext=ui->ekran->text();
            ui->textGecmis->insertPlainText(QString::number(satirSayac)+" -> "+yedektext);
            for(int trisayac=0;trisayac<yedektext.size();trisayac++)
            {
                yedektext.replace(QString("arcsin"),QString("?"));
                yedektext.replace(QString("arccos"),QString("&"));
                yedektext.replace(QString("arctan"),QString("<"));
                yedektext.replace(QString("arccot"),QString(">"));
                yedektext.replace(QString("sinh"),QString("e"));
                yedektext.replace(QString("cosh"),QString("r"));
                yedektext.replace(QString("tanh"),QString("t"));
                yedektext.replace(QString("coth"),QString("y"));
                yedektext.replace(QString("sin"),QString("]"));
                yedektext.replace(QString("cos"),QString("["));
                yedektext.replace(QString("tan"),QString("}"));
                yedektext.replace(QString("cot"),QString("{"));
                yedektext.replace(QString("log"),QString("|"));
                yedektext.replace(QString("ln"),QString("|"));
                yedektext.replace(QString("mod"),QString("*"));
            }
            yedektextBas=yedektext;
            yedektextSon=yedektext;
            Dizi.clear();
            int Sayac=0;
            while(Sayac<islemSayac)
            {
                int size=yedektext.size();
                yer=yedektext.indexOf(DiziIslemisareti.value(Sayac));
                if(yer<0)
                {
                    hataGoster(tr("Tanımsız işlem"));
                    return;
                }
                diziyeIsaret=yedektext.at(yer);
                yedektextBas.remove(yer,size-1);
                yedektextSon.remove(0,yer+1);
                Dizi.append(yedektextBas);
                Dizi.append(diziyeIsaret);
                yedektext=yedektextSon;
                yedektextBas=yedektextSon;
                Sayac=Sayac+1;
            }
            int yerEsittir=yedektextSon.indexOf("=");
            if(yerEsittir>=0)
            {
                yedektextSon.remove(yerEsittir,1);
            }
            Dizi.append(yedektextSon);
            Dizi.append("=");
            qDebug()<<Dizi;
            if(parantezVar==true)
            {
                while(Dizi.contains(")")==true)
                {
                    int parantezAcYer=Dizi.lastIndexOf("(");
                    int parantezKapaYer=Dizi.indexOf(")",parantezAcYer);
                    if(parantezAcYer<0 || parantezKapaYer<0)
                    {
                        hataGoster(tr("Parantezler eşleşmiyor"));
                        return;
                    }
                    for(int kopyaSayac=parantezAcYer+1;kopyaSayac<=parantezKapaYer;kopyaSayac++)
                    {
                        DiziParantez.append(Dizi.value(kopyaSayac));
                    }
                    fonkIslem2(DiziParantez,")");
                    if(hataVar==true)
                    {
                        QString mesaj=hataMesaji;
                        hataGoster(mesaj);
                        return;
                    }
                    Dizi.replace(parantezAcYer,tokenMetni(sonuc));
                    for(int i=parantezAcYer+1;i<=parantezKapaYer;i++)
                    {
                        int i2=parantezAcYer+1;
                        Dizi.removeAt(i2);
                    }
                    if(parantezAcYer>0 && Dizi.value(parantezAcYer-1)=="=")
                    {
                        Dizi.removeAt(parantezAcYer-1);
                        Dizi.removeAt(parantezAcYer-1);
                    }
                    DiziParantez.clear();
                }
                parantezVar=false;
            }
            fonkIslem2(Dizi,"=");
            if(hataVar==true)
            {
                QString mesaj=hataMesaji;
                hataGoster(mesaj);
                return;
            }
    }
}
void ehm::fonkIslem2(QStringList &diziPro,QString isaret)
{
    if(sinVar==true)
    {
        fonkTrigIslemIO(diziPro,sinVar,"sin","]");
        if(hataVar==true) return;
    }
    if(cosVar==true)
    {
        fonkTrigIslemIO(diziPro,cosVar,"cos","[");
        if(hataVar==true) return;
    }
    if(tanVar==true)
    {
        fonkTrigIslemIO(diziPro,tanVar,"tan","}");
        if(hataVar==true) return;
    }
    if(cotVar==true)
    {
        fonkTrigIslemIO(diziPro,cotVar,"cot","{");
        if(hataVar==true) return;
    }
    if(arcsinVar==true)
    {
        fonkTrigIslemIO(diziPro,arcsinVar,"asin","?");
        if(hataVar==true) return;
    }
    if(arccosVar==true)
    {
        fonkTrigIslemIO(diziPro,arccosVar,"acos","&");
        if(hataVar==true) return;
    }
    if(arctanVar==true)
    {
        fonkTrigIslemIO(diziPro,arctanVar,"atan","<");
        if(hataVar==true) return;
    }
    if(arccotVar==true)
    {
        fonkTrigIslemIO(diziPro,arccotVar,"acot",">");
        if(hataVar==true) return;
    }
    if(sinhVar==true)
    {
        fonkTrigIslemIO(diziPro,sinhVar,"sinh","e");
        if(hataVar==true) return;
    }
    if(coshVar==true)
    {
        fonkTrigIslemIO(diziPro,coshVar,"cosh","r");
        if(hataVar==true) return;
    }
    if(tanhVar==true)
    {
        fonkTrigIslemIO(diziPro,tanhVar,"tanh","t");
        if(hataVar==true) return;
    }
    if(cothVar==true)
    {
        fonkTrigIslemIO(diziPro,cothVar,"coth","y");
        if(hataVar==true) return;
    }
    if(modVar==true)
    {
        modVar=false;
        int modYer=diziPro.indexOf("*");
        if(modYer<1 || modYer+1>=diziPro.size())
        {
            hataVar=true;
            hataMesaji=tr("Tanımsız işlem");
            return;
        }
        double modSayi=diziPro.value(modYer+1).toDouble();
        if(modSayi==0)
        {
            hataVar=true;
            hataMesaji=tr("Sıfıra bölme hatası");
            return;
        }
        double chMod=diziPro.value(modYer-1).toDouble();
        geciciSonuc=fmod(chMod,modSayi);
        fonkYerDegistir(diziPro,modYer,geciciSonuc);
    }
    if(yuzdeVar==true)
    {
        yuzdeVar=false;
        int yuzdeYer=diziPro.indexOf("%");
        if(yuzdeYer<1)
        {
            hataVar=true;
            hataMesaji=tr("Tanımsız işlem");
            return;
        }
        geciciSonuc=diziPro.value(yuzdeYer-1).toDouble()/100.0;
        fonkYerDegistir(diziPro,yuzdeYer,geciciSonuc);
    }
    if(logVar==true)
    {
        logVar=false;
        int logYer=diziPro.indexOf("|");
        if(logYer<1 || logYer+1>=diziPro.size())
        {
            hataVar=true;
            hataMesaji=tr("Tanımsız işlem");
            return;
        }
        double logsayidouble=diziPro.value(logYer+1).toDouble();
        if(logsayidouble<=0)
        {
            hataVar=true;
            hataMesaji=tr("Logaritma tanımsız");
            return;
        }
        const int tur=logTuru();
        if(tur==1)
        {
            geciciSonuc=log2(logsayidouble);
        }
        else if(tur==2)
        {
            geciciSonuc=log(logsayidouble);
        }
        else
        {
            geciciSonuc=log10(logsayidouble);
        }
        bool logCarpanGecerli=true;
        double logCarpan=diziPro.value(logYer-1).toDouble(&logCarpanGecerli);
        if(logCarpanGecerli==true)
        {
            geciciSonuc=geciciSonuc*logCarpan;
        }
        fonkYerDegistir(diziPro,logYer,geciciSonuc);
    }
    if(faktVar==true)
    {
        faktVar=false;
        while(diziPro.contains("!")==true)
        {
            int yerFakt=diziPro.indexOf("!");
            if(yerFakt<1)
            {
                hataVar=true;
                hataMesaji=tr("Tanımsız işlem");
                return;
            }
            double faktSonuc=0;
            if(faktoriyel(diziPro.value(yerFakt-1).toDouble(),faktSonuc)==false)
            {
                hataVar=true;
                hataMesaji=tr("Faktöriyel yalnızca 0 ile 170 arasındaki tam sayılar için tanımlıdır");
                return;
            }
            geciciSonuc=faktSonuc;
            diziPro.replace(yerFakt-1,tokenMetni(geciciSonuc));
            diziPro.removeAt(yerFakt);
        }
    }
    if(kokVar==true)
    {
        kokVar=false;
        for(int koksayac=0;koksayac<diziPro.size();koksayac++)
        {
            QString kokkontrol=diziPro.value(koksayac);
            int yerkok=kokkontrol.indexOf(QChar(0x221A));
            if(yerkok<0)
            {
                continue;
            }
            QString DiziKokBas=kokkontrol.left(yerkok);
            QString DiziKokSon=kokkontrol.mid(yerkok+1);
            if(DiziKokSon.isEmpty()==true)
            {
                hataVar=true;
                hataMesaji=tr("Tanımsız işlem");
                return;
            }
            double kokIcerik=DiziKokSon.toDouble();
            if(kokIcerik<0)
            {
                hataVar=true;
                hataMesaji=tr("Negatif sayının karekökü tanımsız");
                return;
            }
            geciciSonuc=sqrt(kokIcerik);
            if(DiziKokBas=="-")
            {
                geciciSonuc=-geciciSonuc;
            }
            else if(DiziKokBas.isEmpty()==false)
            {
                geciciSonuc=geciciSonuc*DiziKokBas.toDouble();
            }
            diziPro.replace(koksayac,tokenMetni(geciciSonuc));
        }
    }
    while(diziPro.lastIndexOf("^")!=-1)
    {
        int usYer=diziPro.lastIndexOf("^");
        if(usYer<1 || usYer+1>=diziPro.size())
        {
            hataVar=true;
            hataMesaji=tr("Tanımsız işlem");
            return;
        }
        double usTaban=diziPro.value(usYer-1).toDouble();
        double usUst=diziPro.value(usYer+1).toDouble();
        double usSonuc=pow(usTaban,usUst);
        if(qIsNaN(usSonuc)==true || qIsInf(usSonuc)==true)
        {
            hataVar=true;
            hataMesaji=tr("Tanımsız işlem");
            return;
        }
        geciciSonuc=usSonuc;
        diziPro.replace(usYer,tokenMetni(geciciSonuc));
        diziPro.removeAt(usYer-1);
        diziPro.removeAt(usYer);
    }
    DiziSayac=0;
    while(DiziSayac<diziPro.size() && diziPro.value(DiziSayac)!=isaret)
    {
        const QString simge=diziPro.value(DiziSayac);
        if(simge=="x" || simge=="/")
        {
            if(DiziSayac<1 || DiziSayac+1>=diziPro.size())
            {
                break;
            }
            double solSayi=diziPro.value(DiziSayac-1).toDouble();
            double sagSayi=diziPro.value(DiziSayac+1).toDouble();
            if(simge=="/")
            {
                if(sagSayi==0)
                {
                    hataVar=true;
                    hataMesaji=tr("Sıfıra bölme hatası");
                    return;
                }
                geciciSonuc=solSayi/sagSayi;
            }
            else
            {
                geciciSonuc=solSayi*sagSayi;
            }
            diziPro.replace(DiziSayac,tokenMetni(geciciSonuc));
            diziPro.removeAt(DiziSayac-1);
            diziPro.removeAt(DiziSayac);
            if(DiziSayac>0)
            {
                DiziSayac=DiziSayac-1;
            }
            continue;
        }
        DiziSayac=DiziSayac+1;
    }
    DiziSayac=0;
    while(DiziSayac<diziPro.size() && diziPro.value(DiziSayac)!=isaret)
    {
        const QString simge=diziPro.value(DiziSayac);
        if(simge=="+" || simge=="-")
        {
            if(DiziSayac<1 || DiziSayac+1>=diziPro.size())
            {
                break;
            }
            double solSayi=diziPro.value(DiziSayac-1).toDouble();
            double sagSayi=diziPro.value(DiziSayac+1).toDouble();
            if(simge=="+")
            {
                geciciSonuc=solSayi+sagSayi;
            }
            else
            {
                geciciSonuc=solSayi-sagSayi;
            }
            diziPro.replace(DiziSayac,tokenMetni(geciciSonuc));
            diziPro.removeAt(DiziSayac-1);
            diziPro.removeAt(DiziSayac);
            if(DiziSayac>0)
            {
                DiziSayac=DiziSayac-1;
            }
            continue;
        }
        DiziSayac=DiziSayac+1;
    }
    if(diziPro.isEmpty()==true)
    {
        hataVar=true;
        hataMesaji=tr("Tanımsız işlem");
        return;
    }
    sonuc=geciciSonuc;
    for(int sonucSayac=0;sonucSayac<diziPro.size();sonucSayac++)
    {
        if(diziPro.value(sonucSayac)==isaret)
        {
            break;
        }
        bool sayiGecerli=true;
        double sayiDeger=diziPro.value(sonucSayac).toDouble(&sayiGecerli);
        if(sayiGecerli==true)
        {
            sonuc=sayiDeger;
        }
    }
    ui->ekran->setText(sayiMetni(sonuc));
    if(parantezVar==false)
    {
        ui->textGecmis->insertPlainText(" "+sayiMetni(sonuc)+"\n");
    }
    satirSayac=satirSayac+1;
    islemSayac=0;
    DiziIslemisareti.clear();
    if(isaret=="=")
    {
        diziPro.clear();
        parantezAcSayac=0;
        parantezKapaSayac=0;
    }
}

void ehm::fonkYerDegistir(QStringList &diziPro,int islemYer,double gSonuc)
{
    if(islemYer<1 || islemYer+1>=diziPro.size())
    {
        return;
    }
    diziPro.replace(islemYer,tokenMetni(gSonuc));
    diziPro.removeAt(islemYer-1);
    diziPro.removeAt(islemYer);
}

bool ehm::tersTrigonometri(const QString &islem) const
{
    return islem=="asin" || islem=="acos" || islem=="atan" || islem=="acot";
}

bool ehm::faktoriyel(double deger,double &degerSonuc) const
{
    if(deger<0 || deger!=floor(deger) || deger>170)
    {
        return false;
    }
    double fakt=1;
    for(double faktSayac=2;faktSayac<=deger;faktSayac=faktSayac+1)
    {
        fakt=fakt*faktSayac;
    }
    degerSonuc=fakt;
    return true;
}

bool ehm::trigHesapla(const QString &islem,double deger,double &degerSonuc) const
{
    if(islem=="sin")
    {
        degerSonuc=sin(deger);
        return true;
    }
    if(islem=="cos")
    {
        degerSonuc=cos(deger);
        return true;
    }
    if(islem=="tan")
    {
        degerSonuc=tan(deger);
        return true;
    }
    if(islem=="cot")
    {
        double tanDeger=tan(deger);
        if(qFuzzyIsNull(tanDeger)==true)
        {
            return false;
        }
        degerSonuc=1.0/tanDeger;
        return true;
    }
    if(islem=="asin")
    {
        if(deger<-1.0 || deger>1.0)
        {
            return false;
        }
        degerSonuc=asin(deger);
        return true;
    }
    if(islem=="acos")
    {
        if(deger<-1.0 || deger>1.0)
        {
            return false;
        }
        degerSonuc=acos(deger);
        return true;
    }
    if(islem=="atan")
    {
        degerSonuc=atan(deger);
        return true;
    }
    if(islem=="acot")
    {
        degerSonuc=pi/2.0-atan(deger);
        return true;
    }
    if(islem=="sinh")
    {
        degerSonuc=sinh(deger);
        return true;
    }
    if(islem=="cosh")
    {
        degerSonuc=cosh(deger);
        return true;
    }
    if(islem=="tanh")
    {
        degerSonuc=tanh(deger);
        return true;
    }
    if(islem=="coth")
    {
        double tanhDeger=tanh(deger);
        if(qFuzzyIsNull(tanhDeger)==true)
        {
            return false;
        }
        degerSonuc=1.0/tanhDeger;
        return true;
    }
    return false;
}

void ehm::fonkTrigIslemIS(QString islem)
{
    if(islemSirasi==false)
    {
        return;
    }
    if(ikiliIslem==true)
    {
        return;
    }
    oncekiDouble=ui->ekran->text().toDouble();
    tri=oncekiDouble;
    double hesaplanacak=oncekiDouble;
    const bool ters=tersTrigonometri(islem);
    if(ters==false)
    {
        hesaplanacak=fonkDonusum(1,hesaplanacak);
    }
    double trigSonuc=0;
    if(trigHesapla(islem,hesaplanacak,trigSonuc)==false)
    {
        hataGoster(tr("Tanımsız işlem"));
        return;
    }
    if(ters==true)
    {
        trigSonuc=fonkDonusum(2,trigSonuc);
    }
    sonuc=trigSonuc;
    ui->ekran->setText(sayiMetni(sonuc));
    ui->textGecmis->insertPlainText(QString::number(satirSayac)+" -> "+islem+" ("+sayiMetni(tri)+") = "+sayiMetni(sonuc)+"\n");
    islemVar=true;
    satirSayac=satirSayac+1;
}

void ehm::fonkTrigIslemIO(QStringList &diziPro,bool &trigVar,QString islem,QString islemIsareti)
{
    if(islemOnceligi==false)
    {
        trigVar=false;
        return;
    }
    if(trigVar==false)
    {
        return;
    }
    while(diziPro.contains(islemIsareti)==true)
    {
        int trigYer=diziPro.indexOf(islemIsareti);
        if(trigYer<1 || trigYer+1>=diziPro.size())
        {
            trigVar=false;
            hataVar=true;
            hataMesaji=tr("Tanımsız işlem");
            return;
        }
        QString trigsayi=diziPro.value(trigYer+1);
        QString trigcarpan=diziPro.value(trigYer-1);
        bool sayiGecerli=true;
        double trigsayidouble=trigsayi.toDouble(&sayiGecerli);
        if(sayiGecerli==false)
        {
            trigVar=false;
            hataVar=true;
            hataMesaji=tr("Tanımsız işlem");
            return;
        }
        bool carpanGecerli=true;
        double trigcarpanDouble=trigcarpan.toDouble(&carpanGecerli);
        if(trigcarpan.isEmpty()==true || carpanGecerli==false)
        {
            trigcarpanDouble=1.0;
        }
        const bool ters=tersTrigonometri(islem);
        double hesaplanacak=trigsayidouble;
        if(ters==false)
        {
            hesaplanacak=fonkDonusum(1,hesaplanacak);
        }
        double trigSonuc=0;
        if(trigHesapla(islem,hesaplanacak,trigSonuc)==false)
        {
            trigVar=false;
            hataVar=true;
            hataMesaji=tr("Tanımsız işlem");
            return;
        }
        trigSonuc=trigSonuc*trigcarpanDouble;
        if(ters==true)
        {
            trigSonuc=fonkDonusum(2,trigSonuc);
        }
        geciciSonuc=trigSonuc;
        diziPro.replace(trigYer,tokenMetni(geciciSonuc));
        diziPro.removeAt(trigYer-1);
        diziPro.removeAt(trigYer);
    }
    trigVar=false;
}

double ehm::fonkDonusum(int tur,double trigSayi)
{
    const int triSecim=triTuru();
    if(tur==1)
    {
        if(triSecim==1)
        {
            return (trigSayi*pi)/180.0;
        }
        if(triSecim==2)
        {
            return (trigSayi*pi)/200.0;
        }
    }
    else if(tur==2)
    {
        if(triSecim==1)
        {
            return (trigSayi/pi)*180.0;
        }
        if(triSecim==2)
        {
            return (trigSayi/pi)*200.0;
        }
    }
    return trigSayi;
}

void ehm::fonkCarpanAyir()
{
    QString oncekiCA;
    if(virgulVar==true)
    {
        ui->ekran->setText("");
        return;
    }
    bool sayiGecerli=true;
    long long sayi=ui->ekran->text().toLongLong(&sayiGecerli);
    if(sayiGecerli==false)
    {
        hataGoster(tr("İşlem yalnızca tam sayılar için tanımlıdır"));
        return;
    }
    if(sayi<0)
    {
        hataGoster(tr("İşlem yalnızca pozitif tam sayılar için tanımlıdır"));
        return;
    }
    carpanAyirVar=true;
    oncekiSayi=sayi;
    if(sayi<2)
    {
        oncekiCA=QString::number(sayi);
    }
    else
    {
        long long kalan=sayi;
        long long asalSayi=2;
        while(asalSayi<=kalan)
        {
            if(kalan%asalSayi==0)
            {
                kalan=kalan/asalSayi;
                DiziCarpanAyir.append(QString::number(asalSayi));
            }
            else
            {
                asalSayi=asalSayi+1;
            }
        }
        int DiziCarpanAyirSize=DiziCarpanAyir.size();
        for(int a=0;a<DiziCarpanAyirSize;a++)
        {
            oncekiCA.append(DiziCarpanAyir.value(a));
            if(a!=DiziCarpanAyirSize-1)
            {
                oncekiCA.append("x");
            }
        }
    }
    ui->textGecmis->insertPlainText(QString::number(satirSayac)+" -> "+QString::number(oncekiSayi)+"= "+oncekiCA+"\n");
    satirSayac=satirSayac+1;
    ui->ekran->setText(oncekiCA);
    oncekiCarpanAyir=oncekiCA;
    DiziCarpanAyir.clear();
}

void ehm::fonkEsittir()
{
    if(islemSirasi==true)
    {
        if(mevcutEsittir==false)
        {
            fonkIslem();
            ikiliIslem=false;
            islemVar=true;
            virgulVar=false;
            ilkSayi=true;
            islem="";
        }
    }
    else if(islemOnceligi==true)
    {
        mevcutEsittir=true;
        onceki= ui->ekran->text();
        onceki.append("=");
        ui->ekran->setText(onceki);
        fonkIslem();
    }
}

void ehm::fonkGeriAl()
{
    if(islemSirasi==true)
    {
        if(islemVar==true)
        {
            islemVar=false;
            islem="";
        }
        else
        {
            silinecek=ui->ekran->text();
            QString silinecekK=silinecek;
            int silinecekKS=silinecekK.size();
            silinecekK.remove(0,silinecekKS-1);
            if(silinecekK==".")
            {
                virgulVar=false;
            }
            silinecek.chop(1);
            ui->ekran->setText(silinecek);
        }
    }
    else if(islemOnceligi==true)
    {
        silinecek=ui->ekran->text();
        silinecek.chop(1);
        ui->ekran->setText(silinecek);
    }
}

void ehm::fonkIsaret()
{
    if(islemSirasi==true)
    {
        if(ikiliIslem==true)
        {
            qDebug("hata");
        }
        else
        {
            oncekiDouble=ui->ekran->text().toDouble();
            if(oncekiDouble>0)
            {
                onceki=ui->ekran->text();
                onceki="-"+ onceki;
                ui->ekran->setText(onceki);
            }
            else if(oncekiDouble<0)
            {
                onceki=ui->ekran->text();
                onceki.remove(0,1);
                ui->ekran->setText(onceki);
            }
        }
    }
}

void ehm::fonkKarekok()
{
    if(islemSirasi==true)
    {
        if(ikiliIslem==true)
        {
            qDebug("hata");
        }
        else
        {
            oncekiDouble=ui->ekran->text().toDouble();
            if(oncekiDouble<0)
            {
                hataGoster(tr("Negatif sayının karekökü tanımsız"));
                return;
            }
            double kokSonuc=sqrt(oncekiDouble);
            ui->ekran->setText(sayiMetni(kokSonuc));
            ui->textGecmis->insertPlainText(QString::number(satirSayac)+" -> "+QChar(0x221A)+sayiMetni(oncekiDouble)+" = "+sayiMetni(kokSonuc)+"\n");
            satirSayac=satirSayac+1;
            islemVar=true;
        }
    }
    else if(islemOnceligi==true)
    {
        onceki= ui->ekran->text();
        onceki.append(QChar(0x221A));
        ui->ekran->setText(onceki);
        kokVar=true;
        fonkSifirla();
    }
}

void ehm::fonkYuzde()
{
    if(islemSirasi==true)
    {
        if(ikiliIslem==true)
        {
            qDebug("hata");
        }
        else
        {
            oncekiDouble=ui->ekran->text().toDouble();
            double yuzdeSonuc=oncekiDouble/100.0;
            ui->ekran->setText(sayiMetni(yuzdeSonuc));
            ui->textGecmis->insertPlainText("% "+sayiMetni(oncekiDouble)+" = "+sayiMetni(yuzdeSonuc)+"\n");
            islemVar=true;
        }
    }
    if(islemOnceligi==true)
    {
        yuzdeVar=true;
        fonkIslemPro("yuzde","%",mevcutYuzde);
    }
}

void ehm::fonk1bolu()
{
    if(islemSirasi==true)
    {
        if(ikiliIslem==true)
        {
            qDebug("hata");
        }
        else
        {
            oncekiDouble=ui->ekran->text().toDouble();
            if(oncekiDouble==0)
            {
                hataGoster(tr("Sıfıra bölme hatası"));
                return;
            }
            double tersSonuc=1.0/oncekiDouble;
            ui->ekran->setText(sayiMetni(tersSonuc));
            ui->textGecmis->insertPlainText(QString::number(satirSayac)+"-> 1 / "+sayiMetni(oncekiDouble)+" = "+sayiMetni(tersSonuc)+"\n");
            satirSayac=satirSayac+1;
            islemVar=true;
        }
    }
}

void ehm::fonkFakt()
{
    if(islemSirasi==true)
    {
        if(ikiliIslem==true)
        {
            qDebug("hata");
        }
        else
        {
            fonkEsittir();
            oncekiDouble=ui->ekran->text().toDouble();
            double faktSonuc=0;
            if(faktoriyel(oncekiDouble,faktSonuc)==false)
            {
                hataGoster(tr("Faktöriyel yalnızca 0 ile 170 arasındaki tam sayılar için tanımlıdır"));
                return;
            }
            ui->ekran->setText(sayiMetni(faktSonuc));
            ui->textGecmis->insertPlainText(QString::number(satirSayac)+" -> "+sayiMetni(oncekiDouble)+" ! ="+sayiMetni(faktSonuc)+"\n");
            satirSayac=satirSayac+1;
        }
    }
    else if(islemOnceligi==true)
    {
        fonkIslemPro("fakt","!",mevcutFakt);
        faktVar=true;
    }
}

void ehm::fonkSin()
{
    if(islemSirasi==true)
    {
        fonkTrigIslemIS("sin");
    }
    if(islemOnceligi==true)
    {
        sinVar=true;
        fonkIslemPro("sin","]",mevcutSin);
    }
}

void ehm::fonkCos()
{
    if(islemSirasi==true)
    {
        fonkTrigIslemIS("cos");
    }
    else if(islemOnceligi==true)
    {
        cosVar=true;
        fonkIslemPro("cos","[",mevcutCos);
    }
}

void ehm::fonkTan()
{
    if(islemSirasi==true)
    {
        fonkTrigIslemIS("tan");
    }
    else if(islemOnceligi==true)
    {
        tanVar=true;
        fonkIslemPro("tan","}",mevcutTan);
    }
}

void ehm::fonkCot()
{
    if(islemSirasi==true)
    {
        fonkTrigIslemIS("cot");
    }
    else if(islemOnceligi==true)
    {
        cotVar=true;
        fonkIslemPro("cot","{",mevcutCot);
    }
}

void ehm::fonkArcsin()
{
    if(islemSirasi==true)
    {
        fonkTrigIslemIS("asin");
    }
    else if(islemOnceligi==true)
    {
        arcsinVar=true;
        fonkIslemPro("asin","?",mevcutArcsin);
    }
}

void ehm::fonkArccos()
{
    if(islemSirasi==true)
    {
        fonkTrigIslemIS("acos");
    }
    else if(islemOnceligi==true)
    {
        arccosVar=true;
        fonkIslemPro("acos","&",mevcutArccos);
    }
}

void ehm::fonkArctan()
{
    if(islemSirasi==true)
    {
        fonkTrigIslemIS("atan");
    }
    else if(islemOnceligi==true)
    {
        arctanVar=true;
        fonkIslemPro("atan","<",mevcutArctan);
    }
}

void ehm::fonkArccot()
{
    if(islemSirasi==true)
    {
        fonkTrigIslemIS("acot");
    }
    else if(islemOnceligi==true)
    {
        arccotVar=true;
        fonkIslemPro("acot",">",mevcutArccot);
    }
}

void ehm::fonkSinh()
{
    if(islemSirasi==true)
    {
        fonkTrigIslemIS("sinh");
    }
    else if(islemOnceligi==true)
    {
        sinhVar=true;
        fonkIslemPro("sinh","e",mevcutSinh);
    }
}

void ehm::fonkCosh()
{
    if(islemSirasi==true)
    {
        fonkTrigIslemIS("cosh");
    }
    else if(islemOnceligi==true)
    {
        coshVar=true;
        fonkIslemPro("cosh","r",mevcutCosh);
    }
}

void ehm::fonkTanh()
{
    if(islemSirasi==true)
    {
        fonkTrigIslemIS("tanh");
    }
    else if(islemOnceligi==true)
    {
        tanhVar=true;
        fonkIslemPro("tanh","t",mevcutTanh);
    }
}

void ehm::fonkCoth()
{
    if(islemSirasi==true)
    {
        fonkTrigIslemIS("coth");
    }
    else if(islemOnceligi==true)
    {
        cothVar=true;
        fonkIslemPro("coth","y",mevcutCoth);
    }
}

void ehm::fonkPi()
{
    if(islemSirasi==true)
    {
        fonkSifirla();
        if(islemVar==true)
        {
            ui->ekran->setText("");
            islemVar=false;
        }
        ui->ekran->setText(sayiMetni(pi));
    }
    if(islemOnceligi==true)
    {
        fonkbtn(sayiMetni(pi));
    }
}

void ehm::fonkE()
{
    if(islemSirasi==true)
    {
        fonkSifirla();
        if(islemVar==true)
        {
            ui->ekran->setText("");
            islemVar=false;
        }
        ui->ekran->setText(sayiMetni(e));
    }
    if(islemOnceligi==true)
    {
        fonkbtn(sayiMetni(e));
    }
}

void ehm::fonkLog()
{
    if(islemSirasi==true)
    {
        if(ikiliIslem==true)
        {
            qDebug("hata");
        }
        else
        {
            islemVar=true;
            oncekiDouble=ui->ekran->text().toDouble();
            if(oncekiDouble<=0)
            {
                hataGoster(tr("Logaritma tanımsız"));
                return;
            }
            if(logTuru()==1)
            {
                sonuc=log2(oncekiDouble);
                ui->textGecmis->insertPlainText(QString::number(satirSayac)+" -> log2 ("+sayiMetni(oncekiDouble)+") = "+sayiMetni(sonuc)+"\n");
            }
            else  if(logTuru()==0)
            {
                sonuc=log10(oncekiDouble);
                ui->textGecmis->insertPlainText(QString::number(satirSayac)+" -> log ("+sayiMetni(oncekiDouble)+") = "+sayiMetni(sonuc)+"\n");
            }
            else if(logTuru()==2)
            {
                sonuc=log(oncekiDouble);
                ui->textGecmis->insertPlainText(QString::number(satirSayac)+" -> ln ("+sayiMetni(oncekiDouble)+") = "+sayiMetni(sonuc)+"\n");
            }
            ui->ekran->setText(sayiMetni(sonuc));
        }
    }
    if(islemOnceligi==true)
    {
        logVar=true;
        fonkIslemPro("log","|",mevcutLog);
    }
}

void ehm::fonkMod()
{
    modVar=true;
    fonkIslemPro("mod","*",mevcutMod);
}

ehm::~ehm()
{
    delete ui;
}
