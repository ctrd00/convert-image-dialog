#include <QApplication>

#ifdef WITH_KDE
#  include <KAboutData>
#  include <KLocalizedString>
#endif

#include <Magick++.h>

#include "ConvertDialog.h"

int main(int argc, char *argv[])
{
    Magick::InitializeMagick(*argv);

    QApplication app(argc, argv);

#ifdef WITH_KDE
    KAboutData aboutData(
        QStringLiteral("convert-dialog"),
        i18n("Convert Image"),
        QStringLiteral("1.0.0"),
        i18n("Image conversion dialog for KDE"),
        KAboutLicense::GPL_V2,
        i18n("\xc2\xa9 2026")
    );
    KAboutData::setApplicationData(aboutData);
    app.setApplicationDisplayName(i18n("Convert Image"));
#else
    app.setApplicationName(QStringLiteral("convert-dialog"));
    app.setApplicationDisplayName(QStringLiteral("Convert Image"));
    app.setApplicationVersion(QStringLiteral("1.0.0"));
#endif

    const QStringList files = app.arguments().mid(1);

    ConvertDialog dialog(files);
    return dialog.exec();
}
