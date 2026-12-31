/*
Copyright (C) 2010-2017 Christopher Brochtrup

This file is part of Capture2Text.

Capture2Text is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

Capture2Text is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Capture2Text.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef LANG_DETECTOR_H
#define LANG_DETECTOR_H

#include <QMutex>
#include <QStringList>

#include "OcrEngine.h"

// Finds the OCR language of an image without any input from the user:
// 1. Tesseract's script detection (osd.traineddata) finds the likely scripts.
// 2. If several scripts are likely, the one that OCR reads with the most confidence is used.
// 3. If the script has several languages, Windows identifies the likely languages of the text.
class LangDetector
{
public:
    LangDetector();
    ~LangDetector();

    // The name of automatic detection in the lists of OCR languages
    static const QString automatic;

    static bool isAvailable();

    // Set the language of ocrEngine to the language of the image.
    // The current language of ocrEngine remains if nothing can be detected.
    void detect(PIX *pixs, OcrEngine &ocrEngine);

private:
    QStringList detectScripts(PIX *pixs);
    static QStringList getInstalledLangsOfScript(QString script);
    static QStringList detectTextLangs(QString text, QStringList langs);

    QMutex mutex;
    tesseract::TessBaseAPI *osdApi;
};

#endif // LANG_DETECTOR_H
