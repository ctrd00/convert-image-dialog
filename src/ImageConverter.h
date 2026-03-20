#pragma once

#include <QString>

/**
 * Convert a single image file to the given format.
 *
 * @param inputPath   Source file path.
 * @param format      Target extension / format string, e.g. "jpg" or "png".
 * @param percent     Scale factor as a percentage of the original size
 *                    (e.g. 80 = 80%). Pass 0 to keep the original dimensions.
 * @param keepMeta    When false, strip all EXIF/XMP/IPTC metadata.
 * @param outputPath  If non-null, receives the path of the written file.
 * @return            True on success, false on any Magick++ error.
 */
bool convertImage(const QString &inputPath,
                  const QString &format,
                  int percent,
                  bool keepMeta,
                  QString *outputPath = nullptr);
