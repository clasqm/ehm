#include <QApplication>
#include <QTranslator>
#include <QLocale>
#include <QCoreApplication>
#include <QString>
#include "ehm.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Qt5'in QLocale tabanlı yükleme biçimi, "tr_TR" için sırayla
    // ehm_tr_TR.qm ve ehm_tr.qm dosyalarını arar. Çeviriler çalışma
    // zamanında uygulama dizininin altındaki translations/ klasöründen
    // okunur (Linux'a özgü "../ehm/translations" yolu kaldırıldı).
    QTranslator translator;
    const QString uygulamaDizini = QCoreApplication::applicationDirPath();
    if (!translator.load(QLocale(), QStringLiteral("ehm"), QStringLiteral("_"),
                         uygulamaDizini + QStringLiteral("/translations"))) {
        translator.load(QLocale(), QStringLiteral("ehm"), QStringLiteral("_"),
                        uygulamaDizini);
    }
    app.installTranslator(&translator);

    ehm w;
    w.show();
    return app.exec();
}
