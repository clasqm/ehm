#include <QApplication>
#include <QTranslator>
#include <QLocale>
#include <QCoreApplication>
#include <QString>
#include "ehm.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Kaynak metinler Türkçe olduğu için İngilizce her zaman temel (yedek)
    // çeviri olarak kurulur. Sistem dili için bulunan çeviri bundan sonra
    // kurulur ve İngilizceyi geçersiz kılar; orada eksik kalan metinler
    // İngilizce kataloğundan, o da yoksa kaynak metinden gelir.
    const QString uygulamaDizini = QCoreApplication::applicationDirPath();
    const QString ceviriDizini = uygulamaDizini + QStringLiteral("/translations");

    QTranslator ingilizce;
    const QLocale ingilizceYerel(QLocale::English, QLocale::UnitedStates);
    if (!ingilizce.load(ingilizceYerel, QStringLiteral("ehm"), QStringLiteral("_"), ceviriDizini))
        ingilizce.load(ingilizceYerel, QStringLiteral("ehm"), QStringLiteral("_"), uygulamaDizini);
    app.installTranslator(&ingilizce);

    QTranslator yerel;
    if (yerel.load(QLocale(), QStringLiteral("ehm"), QStringLiteral("_"), ceviriDizini)
        || yerel.load(QLocale(), QStringLiteral("ehm"), QStringLiteral("_"), uygulamaDizini))
        app.installTranslator(&yerel);

    ehm w;
    w.show();
    return app.exec();
}
