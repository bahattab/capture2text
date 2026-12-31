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

#include <algorithm>

#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QLocale>
#include <QMap>
#include <QPair>
#include <QRegularExpression>

#include "LangDetector.h"
#include "osdetect.h"
#include "unicharset.h"

#include <Windows.h>
#include <elscore.h>
#include <elssrvc.h>

// Height in pixels of an enlarged capture with a few lines at most
static const int maxShortTextHeight = 750;

// The languages of each script. The first one is tried first. osd.traineddata cannot detect all of these scripts.
// All other languages use the Latin script.
static const QMap<QString, QStringList> scriptLangs =
{
    { "Arabic", { "Arabic", "Persian", "Urdu", "Pushto", "Uighur", "Kurdish" } },
    { "Bengali", { "Bengali", "Assamese" } },
    { "Canadian_Aboriginal", { "Inuktitut" } },
    { "Cherokee", { "Cherokee" } },
    { "Cyrillic", { "Russian", "Ukrainian", "Bulgarian", "Serbian", "Belarusian", "Macedonian", "Kazakh",
                    "Kirghiz", "Tajik", "Uzbek (Alternate)", "Azerbaijani (Alternate)" } },
    { "Devanagari", { "Hindi", "Marathi", "Nepali", "Sanskrit" } },
    { "Ethiopic", { "Amharic", "Tigrinya" } },
    { "Fraktur", { "Frankish", "German (Alternate)", "Danish (Alternate)", "Slovak (Alternate)" } },
    { "Georgian", { "Georgian", "Georgian (Old)" } },
    { "Greek", { "Greek", "Ancient Greek" } },
    { "Gujarati", { "Gujarati" } },
    { "Gurmukhi", { "Panjabi" } },
    { "Han", { "Chinese - Simplified", "Chinese - Traditional" } },
    { "Hebrew", { "Hebrew", "Yiddish" } },
    { "Japanese", { "Japanese" } },
    { "Kannada", { "Kannada" } },
    { "Khmer", { "Central Khmer" } },
    { "Korean", { "Korean" } },
    { "Lao", { "Lao" } },
    { "Malayalam", { "Malayalam" } },
    { "Myanmar", { "Burmese" } },
    { "Oriya", { "Odiya" } },
    { "Sinhala", { "Sinhala" } },
    { "Syriac", { "Syriac" } },
    { "Tamil", { "Tamil" } },
    { "Telugu", { "Telugu" } },
    { "Thai", { "Thai" } },
    { "Tibetan", { "Tibetan", "Dzongkha" } }
};

const QString LangDetector::automatic = "Automatic";

// Windows language codes whose Qt name differs from the name of the OCR language
static const QMap<QString, QString> textLangNames =
{
    { "fil", "Tagalog" }, { "ky", "Kirghiz" }, { "nb", "Norwegian" }, { "nn", "Norwegian" }, { "no", "Norwegian" },
    { "or", "Odiya" }, { "pa", "Panjabi" }, { "ps", "Pushto" }, { "tl", "Tagalog" }, { "ug", "Uighur" }
};

LangDetector::LangDetector()
    : osdApi(nullptr)
{
}

LangDetector::~LangDetector()
{
    delete osdApi;
}

static QString getTessdataPath()
{
    return QCoreApplication::applicationDirPath() + QDir::separator() + "tessdata";
}

bool LangDetector::isAvailable()
{
    return QFile::exists(getTessdataPath() + QDir::separator() + "osd.traineddata");
}

QStringList LangDetector::getInstalledLangsOfScript(QString script)
{
    QStringList installed = OcrEngine::getInstalledLangs();
    QStringList langs;

    if(script == "Latin")
    {
        langs = installed;
        langs.removeAll("Math/Equations");

        for(const QStringList &others : scriptLangs)
        {
            for(const QString &lang : others)
            {
                langs.removeAll(lang);
            }
        }

        if(langs.removeAll("English") > 0)
        {
            langs.prepend("English");
        }
    }
    else
    {
        for(const QString &lang : scriptLangs.value(script))
        {
            if(installed.contains(lang))
            {
                langs.append(lang);
            }
        }
    }

    return langs;
}

QStringList LangDetector::detectScripts(PIX *pixs)
{
    if(osdApi == nullptr)
    {
        osdApi = new tesseract::TessBaseAPI();

        if(osdApi->Init(getTessdataPath().toLocal8Bit().constData(), "osd", tesseract::OEM_TESSERACT_ONLY))
        {
            qDebug() << "Unable to initialize script detection";
            delete osdApi;
            osdApi = nullptr;
            return QStringList();
        }

        osdApi->SetVariable("min_characters_to_try", "10");
        osdApi->SetPageSegMode(tesseract::PageSegMode::PSM_OSD_ONLY);
    }

    // Script detection needs more characters than a word or two, so repeat short text
    const int minHeight = 1500;
    int repeat = qBound(1, minHeight / qMax(1, (int)pixs->h), 12);
    PIX *repeated = pixCreate(pixs->w, pixs->h * repeat, pixs->d);

    if(repeated == nullptr)
    {
        return QStringList();
    }

    pixCopyColormap(repeated, pixs);

    for(int i = 0; i < repeat; i++)
    {
        pixRasterop(repeated, 0, pixs->h * i, pixs->w, pixs->h, PIX_SRC, pixs, 0, 0);
    }

    osdApi->SetImage(repeated);
    osdApi->SetSourceResolution(300);

    OSResults results;
    bool success = osdApi->DetectOS(&results);
    QList<QPair<float, QString>> scores;

    if(success)
    {
        // Only upright text can be captured, so use the scores of orientation 0
        for(const QString &script : scriptLangs.keys() + QStringList("Latin"))
        {
            int id = results.unicharset->get_script_id_from_name(script.toLatin1().constData());

            // 0 is an unknown script
            if(id > 0 && results.scripts_na[0][id] > 0 && !getInstalledLangsOfScript(script).isEmpty())
            {
                scores.append(qMakePair(results.scripts_na[0][id], script));
            }
        }
    }

    osdApi->Clear();
    pixDestroy(&repeated);

    std::sort(scores.begin(), scores.end(), [](const QPair<float, QString> &a, const QPair<float, QString> &b) { return a.first > b.first; });

    QStringList scripts;

    for(const auto &score : scores)
    {
        if(score.first >= scores[0].first * 0.5)
        {
            scripts.append(score.second);
        }
    }

    return scripts.mid(0, 3);
}

// Returns the languages in langs that the text may be in, the most likely one first
QStringList LangDetector::detectTextLangs(QString text, QStringList langs)
{
    // Too few letters to be sure
    if(text.count(QRegularExpression("\\p{L}")) < 15)
    {
        return QStringList();
    }

    MAPPING_ENUM_OPTIONS options;
    ZeroMemory(&options, sizeof(options));
    options.Size = sizeof(options);
    options.pGuid = const_cast<GUID*>(&ELS_GUID_LANGUAGE_DETECTION);

    PMAPPING_SERVICE_INFO services = nullptr;
    DWORD serviceCount = 0;

    if(FAILED(MappingGetServices(&options, &services, &serviceCount)) || serviceCount == 0)
    {
        qDebug() << "Windows language detection is not available";
        return QStringList();
    }

    MAPPING_PROPERTY_BAG bag;
    ZeroMemory(&bag, sizeof(bag));
    bag.Size = sizeof(bag);

    QStringList result;

    if(SUCCEEDED(MappingRecognizeText(services, (LPCWSTR)text.utf16(), text.length(), 0, nullptr, &bag)))
    {
        if(bag.dwRangesCount > 0 && bag.prgResultRanges[0].pData != nullptr)
        {
            // Null-separated list of language codes, the most likely one first
            const wchar_t *code = (const wchar_t*)bag.prgResultRanges[0].pData;

            while(*code != 0)
            {
                QString name = QString::fromWCharArray(code).section('-', 0, 0);
                QString lang = textLangNames.value(name, QLocale::languageToString(QLocale(name).language()));

                if(langs.contains(lang))
                {
                    result.append(lang);
                }

                code += wcslen(code) + 1;
            }
        }

        MappingFreePropertyBag(&bag);
    }

    MappingFreeServices(services);

    return result;
}

void LangDetector::detect(PIX *pixs, OcrEngine &ocrEngine)
{
    QMutexLocker locker(&mutex);

    const QString previousLang = ocrEngine.getLang();
    QString bestLang = previousLang;
    QString bestText;
    int bestConfidence = 0;
    QStringList triedLangs;

    auto tryScript = [&](const QString &script)
    {
        QStringList langs = getInstalledLangsOfScript(script);

        if(script == "Han" || script == "Japanese")
        {
            // These scripts share characters, so confidence tells their languages apart
            langs = getInstalledLangsOfScript("Japanese") + getInstalledLangsOfScript("Han");

            // The previous language wins a tie
            if(langs.removeAll(previousLang) > 0)
            {
                langs.prepend(previousLang);
            }
        }
        else if(!langs.isEmpty())
        {
            langs = QStringList(langs.contains(previousLang) ? previousLang : langs[0]);
        }

        for(const QString &lang : langs)
        {
            if(triedLangs.contains(lang) || (ocrEngine.getLang() != lang && !ocrEngine.setLang(lang)))
            {
                continue;
            }

            triedLangs.append(lang);
            QString text = ocrEngine.performOcr(pixs, false);

            if(ocrEngine.getConfidence() > bestConfidence)
            {
                bestConfidence = ocrEngine.getConfidence();
                bestLang = lang;
                bestText = text;
            }
        }
    };

    for(const QString &script : detectScripts(pixs))
    {
        tryScript(script);
    }

    // Script detection is often wrong about a few words, such as a menu item
    if(pixs->h < maxShortTextHeight)
    {
        // Many letters look the same in these scripts, so each can be read as another with some confidence
        for(const QString &script : {"Latin", "Cyrillic", "Greek"})
        {
            tryScript(script);
        }

        // Text in the wrong script has a lower confidence than this. Do not try more scripts:
        // others, such as Thai, can be confident about any text.
        const int readableConfidence = 75;

        for(const QString &script : {"Arabic", "Hebrew"})
        {
            if(bestConfidence < readableConfidence)
            {
                tryScript(script);
            }
        }
    }

    for(const QString &script : scriptLangs.keys() + QStringList("Latin"))
    {
        QStringList langs = getInstalledLangsOfScript(script);

        if(script != "Han" && langs.contains(bestLang) && langs.length() > 1)
        {
            QStringList textLangs = detectTextLangs(bestText, langs);

            // Text that was read as the wrong language misleads the detection. In these scripts, the right
            // language is the one with the most confidence. In others, it is not: Arabic is too confident.
            if(script == "Latin" || script == "Cyrillic")
            {
                // Text in the right language reaches this confidence if it is clear, so do not try more languages
                const int enoughConfidence = 95;
                const int maxLangs = 8;

                for(const QString &lang : textLangs.mid(0, maxLangs))
                {
                    if(lang != bestLang && ocrEngine.setLang(lang))
                    {
                        ocrEngine.performOcr(pixs, false);

                        // The most likely language wins a tie
                        if(ocrEngine.getConfidence() > bestConfidence
                                || (lang == textLangs[0] && ocrEngine.getConfidence() == bestConfidence))
                        {
                            bestConfidence = ocrEngine.getConfidence();
                            bestLang = lang;
                        }
                    }

                    if(bestConfidence >= enoughConfidence)
                    {
                        break;
                    }
                }
            }
            else if(!textLangs.isEmpty())
            {
                bestLang = textLangs[0];
            }

            break;
        }
    }

    if(ocrEngine.getLang() != bestLang)
    {
        ocrEngine.setLang(bestLang);
    }
}
