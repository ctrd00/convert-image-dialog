#include <QtTest>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>

#include <Magick++.h>

#include "../src/ImageConverter.h"

// Injected by CMake — absolute path to tests/images/
#ifndef TEST_IMAGES_DIR
#  error "TEST_IMAGES_DIR is not defined"
#endif

class ConversionTest : public QObject
{
    Q_OBJECT

private:
    // Copy a fixture into a temp dir so the original is never modified.
    static QString copyToTemp(const QTemporaryDir &tmp, const QString &filename)
    {
        const QString src = QStringLiteral(TEST_IMAGES_DIR) + QLatin1Char('/') + filename;
        const QString dst = tmp.filePath(filename);
        QFile::copy(src, dst);
        return dst;
    }

    // Ask Magick++ what format it thinks the file is (upper-case, e.g. "JPEG", "PNG").
    static QString detectedFormat(const QString &path)
    {
        Magick::Image img;
        img.ping(path.toStdString());   // ping reads only metadata, not pixels
        return QString::fromStdString(img.magick());
    }

private slots:
    void initTestCase()
    {
        Magick::InitializeMagick(nullptr);
    }

    // -----------------------------------------------------------------------
    void testJpegToPng()
    {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());

        const QString input = copyToTemp(tmp, QStringLiteral("Lena.jpeg"));
        QVERIFY(QFile::exists(input));

        QString output;
        const bool ok = convertImage(input, QStringLiteral("png"),
                                     /*percent=*/0, /*keepMeta=*/true, &output);

        QVERIFY2(ok, "convertImage returned false for JPEG→PNG");
        QVERIFY2(QFile::exists(output), qPrintable("Output file not found: " + output));
        QVERIFY2(output.endsWith(QLatin1String(".png"), Qt::CaseInsensitive),
                 qPrintable("Output extension is not .png: " + output));
        QCOMPARE(detectedFormat(output), QStringLiteral("PNG"));
    }

    // -----------------------------------------------------------------------
    void testPngToJpeg()
    {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());

        const QString input = copyToTemp(tmp, QStringLiteral("Lena.png"));
        QVERIFY(QFile::exists(input));

        QString output;
        const bool ok = convertImage(input, QStringLiteral("jpg"),
                                     /*percent=*/0, /*keepMeta=*/true, &output);

        QVERIFY2(ok, "convertImage returned false for PNG→JPEG");
        QVERIFY2(QFile::exists(output), qPrintable("Output file not found: " + output));
        QVERIFY2(output.endsWith(QLatin1String(".jpg"), Qt::CaseInsensitive),
                 qPrintable("Output extension is not .jpg: " + output));
        QCOMPARE(detectedFormat(output), QStringLiteral("JPEG"));
    }
};

QTEST_MAIN(ConversionTest)
#include "ConversionTest.moc"
