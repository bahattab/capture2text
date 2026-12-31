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

#ifndef OCR_ENGINE_H
#define OCR_ENGINE_H

#include <QString>
#include <QStringList>
#include <QMap>
#include <QMutex>
#include <QRect>
#include <QVector>

#include "baseapi.h"
#include "allheaders.h"


class OcrEngine
{
public:
    OcrEngine();
    ~OcrEngine();
public:
    static QStringList getInstalledLangs();
    static bool isLangInstalled(QString lang);
    static QString getFirstInstalledLang();
    bool setLang(QString lang);

    // Read the text. Words in another script, such as "Settings" in an Arabic sentence, are read with a second language.
    QString performOcr(PIX *pixs, bool singleLine);

    struct Word
    {
        QString text;
        QRect box;
        float confidence; // 0-100
        int line;
    };

    struct Result
    {
        QStringList lines; // An empty line separates two paragraphs
        QVector<Word> words;
        int confidence = 0;
    };

    // Read the text with one language. Several threads can call this at the same time.
    Result recognize(PIX *pixs, QString lang, bool singleLine);

    // Read the text with each language at the same time
    QMap<QString, Result> recognize(PIX *pixs, QStringList langs);

    // The languages to try for the words that a language with Latin letters cannot read
    void setOtherLangs(const QStringList &value) { otherLangs = value; }

    QString getLang() { return lang; }

    bool getVerticalOrientation() const { return verticalOrientation; }
    void setVerticalOrientation(bool value) { verticalOrientation = value; }

    static QString altLangToLang(QString ocrLang);

    QString getWhitelist() const { return whitelist; }
    void setWhitelist(const QString &value) { whitelist = value; }

    QString getBlacklist() const { return blacklist; }
    void setBlacklist(const QString &value) { blacklist = value; }

    QString getConfigFile() const { return configFile; }
    void setConfigFile(const QString &value) { configFile = value.trimmed(); }

private:
    static bool isLangCodeInstalled(QString langCode);
    QString getTessLangs(QString lang) const;
    tesseract::TessBaseAPI *takeApi(QString langCode);
    void returnApi(QString langCode, tesseract::TessBaseAPI *api);
    Result readImage(PIX *pixs, QString lang, bool singleLine);
    void mixLangs(PIX *pixs, Result &result);

    static QMap<QString, QString> populateLangMap();
    static QMap<QString, QString> populateCodeMap();
    static QMap<QString, QString> populateAltLangMap();

    QMutex mutex;
    QString lang;
    QStringList otherLangs;
    bool verticalOrientation = false;
    QString whitelist;
    QString blacklist;
    QString configFile;

    // Loaded languages that are not in use, the last used one at the end
    QList<QPair<QString, tesseract::TessBaseAPI*>> freeApis;

    // The last results. Language detection, the preview and the capture read the same image.
    QList<QPair<QByteArray, Result>> lastResults;

    static const QMap<QString, QString> mapLang; // Key = Lang name, Value = Tesseract Code
    static const QMap<QString, QString> mapCode; // Key = Tesseract Code, Value = Lang name
    static const QMap<QString, QString> mapLangAlt; // Key = Alt Lang name, Value = Lang name

};

#endif // OCR_ENGINE_H
