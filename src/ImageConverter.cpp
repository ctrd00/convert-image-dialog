#include "ImageConverter.h"

#include <QDir>
#include <QFileInfo>

#include <Magick++.h>

bool convertImage(const QString &inputPath,
                  const QString &format,
                  int percent,
                  bool keepMeta,
                  QString *outputPath)
{
    try {
        Magick::Image image;
        image.read(inputPath.toStdString());

        // Scale by percentage of the original size
        if (percent > 0 && percent < 100) {
            const std::string geo = std::to_string(percent) + "%";
            image.resize(Magick::Geometry(geo));
        }

        // Strip EXIF / XMP / IPTC if the user did not want to keep it
        if (!keepMeta)
            image.strip();

        // JPEG quality
        if (format == QLatin1String("jpg"))
            image.quality(85);

        // Build output path: same directory, target extension
        const QFileInfo info(inputPath);
        const bool      sameExt = info.suffix().compare(format, Qt::CaseInsensitive) == 0;
        const QString   stem    = info.completeBaseName();
        const QString   outName = sameExt
                                  ? stem + QStringLiteral("_converted.") + format
                                  : stem + QLatin1Char('.') + format;
        const QString   outFile = info.dir().filePath(outName);

        image.write(outFile.toStdString());

        if (outputPath)
            *outputPath = outFile;

        return true;

    } catch (const Magick::Exception &e) {
        qWarning("Magick++ error converting \"%s\": %s",
                 qPrintable(inputPath), e.what());
        return false;
    }
}
