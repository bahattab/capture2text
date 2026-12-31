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

// Returns the middle of the highest gap between two lines of text near a row
static int findGap(NUMA *rows, int nearRow, int distance)
{
    int bestGap = 0;
    int bestRow = nearRow;
    int gap = 0;

    for(int row = nearRow - distance; row < nearRow + distance; row++)
    {
        int count = 0;
        numaGetIValue(rows, row, &count);
        gap = count == 0 ? gap + 1 : 0;

        if(gap > bestGap)
        {
            bestGap = gap;
            bestRow = row - gap / 2;
        }
    }

    return bestRow;
}

// Returns a few lines from the middle of a long text, or the whole text
static PIX *getSample(PIX *pixs)
{
    const int sampleHeight = 400;

    if(pixs->h < (unsigned int)maxShortTextHeight)
    {
        return pixClone(pixs);
    }

    NUMA *rows = pixCountPixelsByRow(pixs, nullptr);
    int top = findGap(rows, (pixs->h - sampleHeight) / 2, sampleHeight / 4);
    int bottom = findGap(rows, (pixs->h + sampleHeight) / 2, sampleHeight / 4);
    numaDestroy(&rows);

    BOX *box = boxCreate(0, top, pixs->w, bottom - top);
    PIX *sample = pixClipRectangle(pixs, box, nullptr);
    boxDestroy(&box);

    return sample;
}

static bool isSureWord(const OcrEngine::Word &word)
{
    static const QRegularExpression twoLetters("\\p{L}.*\\p{L}");
    return word.confidence >= 85 && word.text.contains(twoLetters);
}

// Returns the number of words that the language reads without doubt, and their width
static QPair<int, int> countSureWords(const OcrEngine::Result &result)
{
    QPair<int, int> count(0, 0);

    for(const OcrEngine::Word &word : result.words)
    {
        if(isSureWord(word))
        {
            count.first++;
            count.second += word.box.width();
        }
    }

    return count;
}

// Returns whether the language reads at least this share of the text without doubt
static bool isSure(const OcrEngine::Result &result, double share)
{
    int width = 0;
    int sureWidth = 0;

    for(const OcrEngine::Word &word : result.words)
    {
        width += word.box.width();
        sureWidth += isSureWord(word) ? word.box.width() : 0;
    }

    return width > 0 && sureWidth >= width * share;
}

static bool isIn(const OcrEngine::Word &word, const QVector<QRect> &boxes)
{
    return std::any_of(boxes.begin(), boxes.end(), [&](const QRect &box) { return box.contains(word.box.center()); });
}

// Returns the confidence without the words in the boxes
static int getConfidence(const OcrEngine::Result &result, const QVector<QRect> &ignoredBoxes)
{
    if(ignoredBoxes.isEmpty())
    {
        return result.confidence;
    }

    double sum = 0;
    int width = 0;

    for(const OcrEngine::Word &word : result.words)
    {
        if(!isIn(word, ignoredBoxes))
        {
            sum += word.confidence * word.box.width();
            width += word.box.width();
        }
    }

    return width > 0 ? qRound(sum / width) : 0;
}

void LangDetector::detect(PIX *pixs, OcrEngine &ocrEngine)
{
    QMutexLocker locker(&mutex);

    const QString previousLang = ocrEngine.getLang();
    QString bestLang = previousLang;
    OcrEngine::Result best;
    QStringList triedLangs;
    PIX *sample = getSample(pixs);

    auto getLangs = [&](const QString &script) -> QStringList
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

            return langs;
        }

        return langs.contains(previousLang) ? QStringList(previousLang) : langs.mid(0, 1);
    };

    auto useBest = [&](const QStringList &langs, const QMap<QString, OcrEngine::Result> &results)
    {
        for(const QString &lang : langs)
        {
            if(results[lang].confidence > best.confidence)
            {
                best = results[lang];
                bestLang = lang;
            }
        }
    };

    // Many letters look the same in the first three scripts, so each can be read as another with some confidence
    QStringList similarLangs = getLangs("Latin") + getLangs("Cyrillic") + getLangs("Greek");
    QStringList rightToLeftLangs = getLangs("Arabic") + getLangs("Hebrew");
    triedLangs = similarLangs + rightToLeftLangs;

    QMap<QString, OcrEngine::Result> results = ocrEngine.recognize(sample, triedLangs);
    const QMap<QString, OcrEngine::Result> firstResults = results;
    useBest(similarLangs, results);

    // Text in the wrong script has a lower confidence than this
    const int readableConfidence = 75;

    if(best.confidence < readableConfidence)
    {
        useBest(rightToLeftLangs, results);
    }

    // A sentence in one language with words in another. Its language is the one that reads more words.
    if(!isSure(best, 0.8))
    {
        for(const QString &lang : triedLangs)
        {
            if(countSureWords(results[lang]) > countSureWords(best))
            {
                best = results[lang];
                bestLang = lang;
            }
        }
    }

    // Script detection takes longer, and is often wrong about a few words, such as a menu item. Do not try other
    // scripts without it: some, such as Thai, can be confident about any text.
    if(!isSure(best, 0.5) && (best.confidence < readableConfidence || rightToLeftLangs.contains(bestLang)))
    {
        QStringList langs;

        for(const QString &script : detectScripts(sample))
        {
            for(const QString &lang : getLangs(script))
            {
                if(!triedLangs.contains(lang) && !langs.contains(lang))
                {
                    langs.append(lang);
                }
            }
        }

        useBest(langs, ocrEngine.recognize(sample, langs));
        triedLangs += langs;
    }

    for(const QString &script : scriptLangs.keys() + QStringList("Latin"))
    {
        QStringList langs = getInstalledLangsOfScript(script);

        if(script != "Han" && langs.contains(bestLang) && langs.length() > 1)
        {
            // Words in another script say nothing about the language, but any language may misread them with confidence
            QVector<QRect> otherBoxes;

            for(const QString &lang : firstResults.keys())
            {
                for(const OcrEngine::Word &word : firstResults[lang].words)
                {
                    if(!langs.contains(lang) && isSureWord(word) && std::all_of(best.words.begin(), best.words.end(), [&](const OcrEngine::Word &bestWord)
                          { return !word.box.contains(bestWord.box.center()) || bestWord.confidence < word.confidence; }))
                    {
                        otherBoxes.append(word.box);
                    }
                }
            }

            QStringList words;

            for(const OcrEngine::Word &word : best.words)
            {
                if(word.confidence >= 50 && !isIn(word, otherBoxes))
                {
                    words.append(word.text);
                }
            }

            QStringList textLangs = detectTextLangs(words.join(" "), langs);

            // Text that was read as the wrong language misleads the detection. In these scripts, the right
            // language is the one with the most confidence. In others, it is not: Arabic is too confident.
            if(script == "Latin" || script == "Cyrillic")
            {
                // Text in the right language reaches this confidence if it is clear, so do not try more languages
                const int enoughConfidence = 95;
                const int maxLangs = 8;
                const int langsAtOnce = 4;
                int bestConfidence = getConfidence(best, otherBoxes);

                for(int i = 0; i < qMin(maxLangs, textLangs.length()) && bestConfidence < enoughConfidence; i += langsAtOnce)
                {
                    QStringList nextLangs = textLangs.mid(i, langsAtOnce);
                    results = ocrEngine.recognize(sample, nextLangs);

                    for(const QString &lang : nextLangs)
                    {
                        int confidence = getConfidence(results[lang], otherBoxes);

                        // The most likely language wins a tie
                        if(confidence > bestConfidence || (confidence == bestConfidence && lang == textLangs[0]))
                        {
                            bestConfidence = confidence;
                            best = results[lang];
                            bestLang = lang;
                        }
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

    // The capture will need both languages, so read it with both at the same time
    if(sample->h != pixs->h && !isSure(best, 0.8) && !getInstalledLangsOfScript("Latin").contains(bestLang))
    {
        ocrEngine.recognize(pixs, QStringList() << bestLang << "English");
    }

    pixDestroy(&sample);

    if(ocrEngine.getLang() != bestLang)
    {
        ocrEngine.setLang(bestLang);
    }

    // Only a language with Latin letters needs these
    QStringList otherLangs = triedLangs;

    for(const QString &lang : getInstalledLangsOfScript("Latin"))
    {
        otherLangs.removeAll(lang);
    }

    ocrEngine.setOtherLangs(otherLangs);
}
