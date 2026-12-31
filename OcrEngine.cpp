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

#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QCryptographicHash>
#include <QRegularExpression>

#include <algorithm>
#include <functional>
#include <future>

#include "OcrEngine.h"
#include "resultiterator.h"

OcrEngine::OcrEngine()
    : lang("English"),
      whitelist(""),
      blacklist(""),
      configFile("")
{
}

OcrEngine::~OcrEngine()
{
    for(const auto &item : freeApis)
    {
        delete item.second;
    }
}

QStringList OcrEngine::getInstalledLangs()
{
    QString exeDirpath = QCoreApplication::applicationDirPath();
    QDir dir(exeDirpath + QDir::separator() + "tessdata");
    QStringList nameFilter("*.traineddata");
    QStringList langFiles = dir.entryList(nameFilter);
    QStringList nameList;

    foreach (const QString &file, langFiles)
    {
        QString langCode = file;
        langCode.replace(".traineddata", "");

        if(mapCode.contains(langCode))
        {
            nameList.append(mapCode.value(langCode));
        }
    }

    nameList.sort();

    return nameList;
}

bool OcrEngine::isLangInstalled(QString lang)
{
    QStringList installedLangs = getInstalledLangs();
    return installedLangs.contains(lang);
}

bool OcrEngine::isLangCodeInstalled(QString langCode)
{
    QString exeDirpath = QCoreApplication::applicationDirPath();
    QDir dir(exeDirpath + QDir::separator() + "tessdata");
    QStringList nameFilter("*.traineddata");
    QStringList langFiles = dir.entryList(nameFilter);

    foreach (const QString &file, langFiles)
    {
        QString langCodeInDir = file;
        langCodeInDir.replace(".traineddata", "");

        if(langCodeInDir == langCode)
        {
            return true;
        }
    }

    return false;
}

QString OcrEngine::getFirstInstalledLang()
{
    QStringList installedLangs = getInstalledLangs();

    if(installedLangs.length() > 0)
    {
        return installedLangs[0];
    }

    return "None";
}

bool OcrEngine::setLang(QString lang)
{
    this->lang = lang;
    otherLangs.clear();

    if(!mapLang.contains(lang) || !isLangInstalled(lang))
    {
        return false;
    }

    // Load the language now, so that the first capture does not have to
    QString langCode = getTessLangs(lang);
    tesseract::TessBaseAPI *api = takeApi(langCode);

    if(api == nullptr)
    {
        return false;
    }

    returnApi(langCode, api);

    return true;
}

// Returns the Tesseract languages for a language
QString OcrEngine::getTessLangs(QString lang) const
{
    QString langCode = mapLang.value(lang);

    // As of Tesseract 4.0, horizontal and vertical dictionaries are
    // separate for languages that support vertical text.
    if(langCode == "chi_sim"
            || langCode == "chi_tra"
            || langCode == "jpn"
            || langCode == "kor"
            || langCode == "HanS"
            || langCode == "HanT"
            || langCode == "Hangul"
            )
    {
        QString vertLangCode = langCode + "_vert";

        if(isLangCodeInstalled(vertLangCode))
        {
            langCode += "+" + vertLangCode;
        }
    }

    return langCode;
}

// Returns a loaded language that no other thread uses, or nullptr. Give it back with returnApi().
tesseract::TessBaseAPI *OcrEngine::takeApi(QString langCode)
{
    QMutexLocker locker(&mutex);

    for(int i = freeApis.length() - 1; i >= 0; i--)
    {
        if(freeApis[i].first == langCode)
        {
            return freeApis.takeAt(i).second;
        }
    }

    // Tesseract 4.0.0 expects the tessdata folder itself, earlier versions its parent
    QString tessdataPath = QCoreApplication::applicationDirPath() + QDir::separator() + "tessdata";
    tesseract::TessBaseAPI *api = new tesseract::TessBaseAPI();

    if(api->Init(tessdataPath.toLocal8Bit().constData(), langCode.toLocal8Bit().constData()))
    {
        qDebug() << "Unable to initialize OCR language: " << langCode;
        delete api;
        return nullptr;
    }

    return api;
}

void OcrEngine::returnApi(QString langCode, tesseract::TessBaseAPI *api)
{
    // Each one takes about 10 to 40 MB
    const int maxFreeApis = 12;

    QMutexLocker locker(&mutex);
    freeApis.append(qMakePair(langCode, api));

    if(freeApis.length() > maxFreeApis)
    {
        delete freeApis.takeFirst().second;
    }
}

OcrEngine::Result OcrEngine::readImage(PIX *pixs, QString lang, bool singleTextLine)
{
    Result result;
    QString langCode = getTessLangs(lang);
    tesseract::TessBaseAPI *tessApi = takeApi(langCode);

    if(tessApi == nullptr)
    {
        return result;
    }

    // These settings remain in the loaded language
    bool keepApi = !verticalOrientation && configFile.isEmpty();

    tessApi->SetImage(pixs);

    if(verticalOrientation)
    {
        tessApi->SetPageSegMode(tesseract::PageSegMode::PSM_SINGLE_BLOCK_VERT_TEXT);

        // For Japanese and Chinese apply configuration that will improve accuracy
        if (lang == "Japanese"
                || lang == "Chinese - Simplified"
                || lang == "Chinese - Traditional")
        {
            bool status = true;
            status =  tessApi->SetVariable("tessedit_enable_dict_correction",  "1"     );
            status &= tessApi->SetVariable("textord_really_old_xheight",       "1"     );
            status &= tessApi->SetVariable("tosp_threshold_bias2",             "1"     );
            status &= tessApi->SetVariable("classify_norm_adj_midpoint",       "96"    );
            status &= tessApi->SetVariable("tessedit_class_miss_scale",        "0.002" );
            status &= tessApi->SetVariable("textord_initialx_ile",             "1.0"   );

            if(singleTextLine)
            {
                status &= tessApi->SetVariable("textord_min_linesize",         "2.5"   );
            }
            else
            {
                // For higher values of textord_min_linesize, Tesseract will get confused when lines are close together
                status &= tessApi->SetVariable("textord_min_linesize",         "2.0"   );
            }

            if(!status)
            {
                qDebug() << "performOCR: SetVariable failed!";
            }
        }
    }
    else
    {
        if(singleTextLine)
        {
            tessApi->SetPageSegMode(tesseract::PageSegMode::PSM_SINGLE_LINE);
        }
        else
        {
            tessApi->SetPageSegMode(tesseract::PageSegMode::PSM_SINGLE_BLOCK);
        }
    }

    tessApi->SetVariable("tessedit_char_whitelist", whitelist.toLocal8Bit().constData());
    tessApi->SetVariable("tessedit_char_blacklist", blacklist.toLocal8Bit().constData());

    if(configFile.length() > 0 && QFile::exists(configFile))
    {
        tessApi->ReadConfigFile(configFile.toLocal8Bit().constData());
    }

    char *outText = tessApi->GetUTF8Text();
    result.lines = QString(outText).split("\n");
    result.confidence = tessApi->MeanTextConf();
    delete [] outText;

    tesseract::ResultIterator *it = tessApi->GetIterator();
    int line = -1;

    if(it != nullptr)
    {
        do
        {
            if(it->IsAtBeginningOf(tesseract::RIL_TEXTLINE))
            {
                // Skip the empty lines between paragraphs
                do
                {
                    line++;
                }
                while(line < result.lines.length() && result.lines[line].trimmed().isEmpty());
            }

            int left, top, right, bottom;
            char *wordText = it->GetUTF8Text(tesseract::RIL_WORD);

            if(wordText != nullptr && it->BoundingBox(tesseract::RIL_WORD, &left, &top, &right, &bottom))
            {
                result.words.append({ QString(wordText), QRect(left, top, right - left, bottom - top),
                                      it->Confidence(tesseract::RIL_WORD), line });
            }

            delete [] wordText;
        }
        while(it->Next(tesseract::RIL_WORD));

        delete it;
    }

    tessApi->Clear();

    if(keepApi)
    {
        returnApi(langCode, tessApi);
    }
    else
    {
        delete tessApi;
    }

    return result;
}

OcrEngine::Result OcrEngine::recognize(PIX *pixs, QString lang, bool singleLine)
{
    const int maxLastResults = 30;

    QCryptographicHash hash(QCryptographicHash::Md5);
    hash.addData((const char*)pixGetData(pixs), 4 * pixGetWpl(pixs) * pixGetHeight(pixs));
    QStringList settings = { lang, QString::number(pixs->w), QString::number(singleLine), QString::number(verticalOrientation),
                             whitelist, blacklist, configFile };
    hash.addData(settings.join("\x1F").toUtf8());

    {
        QMutexLocker locker(&mutex);

        for(const auto &last : lastResults)
        {
            if(last.first == hash.result() && configFile.isEmpty())
            {
                return last.second;
            }
        }
    }

    Result result = readImage(pixs, lang, singleLine);

    QMutexLocker locker(&mutex);
    lastResults.append(qMakePair(hash.result(), result));

    if(lastResults.length() > maxLastResults)
    {
        lastResults.removeFirst();
    }

    return result;
}

QMap<QString, OcrEngine::Result> OcrEngine::recognize(PIX *pixs, QStringList langs)
{
    QMap<QString, std::shared_future<Result>> futures;

    for(const QString &lang : langs)
    {
        Result (OcrEngine::*function)(PIX*, QString, bool) = &OcrEngine::recognize;
        futures.insert(lang, std::async(std::launch::async, function, this, pixs, lang, false).share());
    }

    QMap<QString, Result> results;

    for(const QString &lang : futures.keys())
    {
        results.insert(lang, futures[lang].get());
    }

    return results;
}

static int countLetters(const QString &text, std::function<bool(QChar)> isInScript)
{
    return std::count_if(text.begin(), text.end(), [&](QChar c) { return c.isLetter() && isInScript(c); });
}

static bool anyLetter(QChar)
{
    return true;
}

static bool isLatin(QChar c)
{
    return c.script() == QChar::Script_Latin;
}

static bool isRightToLeft(QChar c)
{
    return c.direction() == QChar::DirR || c.direction() == QChar::DirAL;
}

static int countRightToLeft(const QString &text)
{
    return countLetters(text, isRightToLeft);
}

static int countLatin(const QString &text)
{
    return countLetters(text, isLatin);
}

// Returns the words of a line in the order in which they are read
static QString joinWords(QVector<OcrEngine::Word> words, bool rightToLeft)
{
    std::sort(words.begin(), words.end(), [&](const OcrEngine::Word &a, const OcrEngine::Word &b)
    {
        return rightToLeft ? a.box.left() > b.box.left() : a.box.left() < b.box.left();
    });

    // Words in the other direction, with the numbers between or before them, have the opposite order
    auto isOpposite = [&](const QString &text)
    {
        return rightToLeft ? countRightToLeft(text) == 0 && countLetters(text, anyLetter) > 0
                           : countRightToLeft(text) > 0;
    };

    auto isNeutral = [](const QString &text)
    {
        return countLetters(text, anyLetter) == 0;
    };

    QStringList texts;

    for(int i = 0; i < words.length(); i++)
    {
        int end = i;

        for(int j = i; j < words.length() && (isOpposite(words[j].text) || (rightToLeft && isNeutral(words[j].text))); j++)
        {
            if(isOpposite(words[j].text))
            {
                end = j + 1;
            }
        }

        if(end == i)
        {
            texts.append(words[i].text);
            continue;
        }

        for(int j = end - 1; j >= i; j--)
        {
            texts.append(words[j].text);
        }

        if(rightToLeft)
        {
            // The punctuation to the left of a word follows it, and belongs to the sentence around it
            QString &first = texts[texts.length() - (end - i)];
            int count = 0;

            while(count < first.length() - 1 && QString(".,:;!").contains(first[count]))
            {
                count++;
            }

            QString punctuation = first.left(count);
            first.remove(0, count);
            texts.last() += punctuation.replace(",", QChar(0x060C)).replace(";", QChar(0x061B));
        }

        i = end - 1;
    }

    return texts.join(" ");
}

static bool isGreekOrCyrillic(QChar c)
{
    return c.script() == QChar::Script_Greek || c.script() == QChar::Script_Cyrillic;
}

// Returns whether a word of another script is right, instead of ownText in the same place.
// latin: ownText is from a language with Latin letters. Otherwise, the word is.
static bool isBetter(const OcrEngine::Word &word, const QString &ownText, float ownConfidence, bool latin)
{
    static const QRegularExpression onlyLetters("^[\\p{L}\\p{M}\\x{200C}\\x{200D}]+[.,:;!?\\x{060C}\\x{061B}\\x{061F}]?$");
    static const QRegularExpression numberWithSymbols("^[0-9]+[^\\p{L}]*$");
    static const QRegularExpression versionNumber("^[A-Za-z][0-9][0-9.]*$");
    static const QRegularExpression plainWord("^[.,-]?[A-Za-z][A-Za-z-]{2,}[.,]?$");
    static const QRegularExpression digit("[0-9]");
    static const QRegularExpression lowerCase("[a-z]{3}");

    const float confidence = word.confidence;
    const int letters = latin ? countLetters(word.text, [](QChar c) { return !isLatin(c); }) : countLatin(word.text);

    if(latin)
    {
        // Many short words, such as "pen", look like words in Greek or Cyrillic letters
        return confidence >= 85 && ownConfidence < 70 && letters >= (countLetters(word.text, isGreekOrCyrillic) > 0 ? 3 : 2);
    }

    if(ownText.contains(numberWithSymbols) && word.text.contains(versionNumber))
    {
        return confidence >= 60;
    }

    if(letters < 2)
    {
        return false;
    }

    if(ownText.contains(onlyLetters))
    {
        // Words in capitals are often a wrong reading of the letters of another script
        return confidence >= 85 && ownConfidence < 50 && word.text.contains(lowerCase);
    }

    // Latin letters are usually read as a mix of digits, symbols and letters
    if(ownText.contains(digit))
    {
        return (confidence >= 60 && confidence > ownConfidence) || (ownConfidence < 60 && word.text.contains(plainWord));
    }

    return confidence >= 85 && ownConfidence < 60;
}

// Replace the words of result that another language reads better. For example, the Arabic language file has no
// Latin letters, and reads "Settings" as digits and Arabic letters with a low confidence.
void OcrEngine::mixLangs(PIX *pixs, Result &result)
{
    int latinCount = 0;
    int otherCount = 0;
    int rightToLeftWords = 0;

    for(const Word &word : result.words)
    {
        if(word.confidence >= 60)
        {
            latinCount += countLatin(word.text);
            otherCount += countLetters(word.text, [](QChar c) { return !isLatin(c); });
        }
    }

    const bool latin = latinCount > otherCount;
    QStringList langs = latin ? otherLangs : QStringList("English");
    langs.removeAll(lang);

    if(!latin && !isLangInstalled("English"))
    {
        return;
    }

    // These language files have Latin letters
    if(langs.isEmpty() || lang == "Japanese" || lang.startsWith("Chinese") || lang == "Korean" || lang == "Math/Equations")
    {
        return;
    }

    auto isUnsure = [&](const Word &word)
    {
        // Arabic reads "v4.9.0" as "4.9.0/." with a high confidence
        static const QRegularExpression partOfName("^[^\\p{L}]*[0-9][^\\p{L}0-9]+[^\\p{L}]*$");
        return word.confidence < (latin ? 70 : 85) || (!latin && word.text.contains(partOfName));
    };

    QMap<int, QRect> lineBoxes;
    QMap<int, QRect> unsureLines;

    for(const Word &word : result.words)
    {
        lineBoxes[word.line] |= word.box;
    }

    for(const Word &word : result.words)
    {
        if(isUnsure(word))
        {
            unsureLines[word.line] = lineBoxes[word.line];
        }
    }

    // Returns a copy of the image without the lines that are not in keep
    auto getLines = [&](const QList<int> &keep)
    {
        PIX *copy = pixCopy(nullptr, pixs);

        for(int line : lineBoxes.keys())
        {
            if(!keep.contains(line))
            {
                BOX *box = boxCreate(0, lineBoxes[line].top(), pixs->w, lineBoxes[line].height());
                pixClearInRect(copy, box);
                boxDestroy(&box);
            }
        }

        return copy;
    };

    // Returns the words of a line, with those of other instead of the words of result in the same place that it reads
    // better. Adds the number of their letters to count.
    auto mixLine = [&](int line, const Result &other, int &count)
    {
        QVector<Word> words, others;

        for(const Word &word : result.words)
        {
            if(word.line == line)
            {
                words.append(word);
            }
        }

        for(const Word &word : other.words)
        {
            if(word.box.center().y() >= lineBoxes[line].top() && word.box.center().y() <= lineBoxes[line].bottom())
            {
                others.append(word);
            }
        }

        std::sort(others.begin(), others.end(), [](const Word &a, const Word &b) { return a.confidence > b.confidence; });

        QVector<Word> accepted;

        auto overlap = [](const Word &a, const Word &b)
        {
            int width = qMin(a.box.right(), b.box.right()) - qMax(a.box.left(), b.box.left());
            return width > 0.3 * qMin(a.box.width(), b.box.width()) ? width : 0;
        };

        for(const Word &word : others)
        {
            QString ownText;
            float ownWidth = 0;
            float ownConfidence = 0;
            bool isFree = true;

            for(const Word &own : words)
            {
                int width = overlap(own, word);
                ownText += width > 0 ? own.text : "";
                ownWidth += width;
                ownConfidence += width * own.confidence;
            }

            for(const Word &previous : accepted)
            {
                isFree &= overlap(previous, word) == 0;
            }

            ownConfidence /= qMax(1.0f, ownWidth);

            if(isFree && isBetter(word, ownText, ownConfidence, latin))
            {
                accepted.append(word);
                count += countLetters(word.text, anyLetter);
            }
        }

        QVector<Word> mixed = accepted;

        for(const Word &own : words)
        {
            if(std::none_of(accepted.begin(), accepted.end(), [&](const Word &word) { return overlap(own, word) > 0; }))
            {
                mixed.append(own);
            }
        }

        return mixed;
    };

    if(unsureLines.isEmpty())
    {
        return;
    }

    // Find the other language with a few lines, unless there is only one
    if(langs.length() > 1)
    {
        PIX *sample = getLines(unsureLines.keys().mid(0, 3));
        QMap<QString, Result> samples = recognize(sample, langs);
        pixDestroy(&sample);

        QString bestLang;
        int bestCount = 0;

        for(const QString &other : langs)
        {
            int count = 0;

            for(int line : unsureLines.keys().mid(0, 3))
            {
                mixLine(line, samples[other], count);
            }

            if(count > bestCount)
            {
                bestCount = count;
                bestLang = other;
            }
        }

        if(bestLang.isEmpty())
        {
            return;
        }

        langs = QStringList(bestLang);
    }

    Result other;

    // Language detection may already have read the whole image
    if(unsureLines.size() * (latin ? 1 : 2) >= lineBoxes.size())
    {
        other = recognize(pixs, langs[0], false);
    }
    else
    {
        PIX *image = getLines(unsureLines.keys());
        other = recognize(image, langs[0], false);
        pixDestroy(&image);
    }

    QMap<int, QVector<Word>> mixedLines;
    int wordCount = 0;

    for(int line : lineBoxes.keys())
    {
        int count = 0;
        QVector<Word> words = unsureLines.contains(line) ? mixLine(line, other, count) : QVector<Word>();

        if(count > 0)
        {
            mixedLines.insert(line, words);
        }

        if(words.isEmpty() || count == 0)
        {
            for(const Word &word : result.words)
            {
                if(word.line == line)
                {
                    words.append(word);
                }
            }
        }

        for(const Word &word : words)
        {
            wordCount += countLetters(word.text, anyLetter) > 0;
            rightToLeftWords += countRightToLeft(word.text) > 0;
        }
    }

    for(int line : mixedLines.keys())
    {
        result.lines[line] = joinWords(mixedLines[line], rightToLeftWords * 2 >= wordCount);
    }
}

QString OcrEngine::performOcr(PIX *pixs, bool singleTextLine)
{
    Result result = recognize(pixs, lang, singleTextLine);

    if(!verticalOrientation && whitelist.isEmpty())
    {
        mixLangs(pixs, result);
    }

    return result.lines.join("\n");
}

QString OcrEngine::altLangToLang(QString ocrLang)
{
    if(mapLang.contains(ocrLang))
    {
        return ocrLang;
    }
    else if(mapLangAlt.contains(ocrLang))
    {
        return mapLangAlt[ocrLang];
    }

    return "None";
}

QMap<QString, QString> OcrEngine::populateLangMap()
{
    QMap<QString, QString> map;

    map.insert("Afrikaans", "afr");
    map.insert("Albanian", "sqi");
    map.insert("Amharic", "amh");
    map.insert("Ancient Greek", "grc");
    map.insert("Arabic", "ara");
    map.insert("Assamese", "asm");
    map.insert("Azerbaijani (Alternate)", "aze_cyrl");
    map.insert("Azerbaijani", "aze");
    map.insert("Basque", "eus");
    map.insert("Belarusian", "bel");
    map.insert("Bengali", "ben");
    map.insert("Bosnian", "bos");
    map.insert("Bulgarian", "bul");
    map.insert("Burmese", "mya");
    map.insert("Catalan", "cat");
    map.insert("Cebuano", "ceb");
    map.insert("Central Khmer", "khm");
    map.insert("Cherokee", "chr");
    map.insert("Chinese - Simplified", "chi_sim");
    map.insert("Chinese - Traditional", "chi_tra");
    map.insert("Croatian", "hrv");
    map.insert("Czech", "ces");
    map.insert("Danish (Alternate)", "dan_frak");
    map.insert("Danish", "dan");
    map.insert("Dutch", "nld");
    map.insert("Dzongkha", "dzo");
    map.insert("English", "eng");
    map.insert("Esperanto", "epo");
    map.insert("Estonian", "est");
    map.insert("Finnish", "fin");
    map.insert("Frankish", "frk");
    map.insert("French", "fra");
    map.insert("Galician", "glg");
    map.insert("Georgian (Old)", "kat_old");
    map.insert("Georgian", "kat");
    map.insert("German (Alternate)", "deu_frak");
    map.insert("German", "deu");
    map.insert("Greek", "ell");
    map.insert("Gujarati", "guj");
    map.insert("Haitian", "hat");
    map.insert("Hebrew", "heb");
    map.insert("Hindi", "hin");
    map.insert("Hungarian", "hun");
    map.insert("Icelandic", "isl");
    map.insert("Indic", "inc");
    map.insert("Indonesian", "ind");
    map.insert("Inuktitut", "iku");
    map.insert("Irish", "gle");
    map.insert("Italian (Old)", "ita_old");
    map.insert("Italian", "ita");
    map.insert("Japanese", "jpn");
    map.insert("Javanese", "jav");
    map.insert("Kannada", "kan");
    map.insert("Kazakh", "kaz");
    map.insert("Kirghiz", "kir");
    map.insert("Korean", "kor");
    map.insert("Kurdish", "kur");
    map.insert("Lao", "lao");
    map.insert("Latin", "lat");
    map.insert("Latvian", "lav");
    map.insert("Lithuanian", "lit");
    map.insert("Macedonian", "mkd");
    map.insert("Malay", "msa");
    map.insert("Malayalam", "mal");
    map.insert("Maltese", "mlt");
    map.insert("Marathi", "mar");
    map.insert("Math/Equations", "equ");
    map.insert("Middle English (1100-1500)", "enm");
    map.insert("Middle French (1400-1600)", "frm");
    map.insert("Nepali", "nep");
    map.insert("Norwegian", "nor");
    map.insert("Odiya", "ori");
    map.insert("Panjabi", "pan");
    map.insert("Persian", "fas");
    map.insert("Polish", "pol");
    map.insert("Portuguese", "por");
    map.insert("Pushto", "pus");
    map.insert("Romanian", "ron");
    map.insert("Russian", "rus");
    map.insert("Sanskrit", "san");
    map.insert("Serbian", "srp");
    map.insert("Sinhala", "sin");
    map.insert("Slovak (Alternate)", "slk_frak");
    map.insert("Slovak", "slk");
    map.insert("Slovenian", "slv");
    map.insert("Spanish (Old)", "spa_old");
    map.insert("Spanish", "spa");
    map.insert("srp_latn", "srp_latn");
    map.insert("Swahili", "swa");
    map.insert("Swedish", "swe");
    map.insert("Syriac", "syr");
    map.insert("Tagalog", "tgl");
    map.insert("Tajik", "tgk");
    map.insert("Tamil", "tam");
    map.insert("Telugu", "tel");
    map.insert("Thai", "tha");
    map.insert("Tibetan", "bod");
    map.insert("Tigrinya", "tir");
    map.insert("Turkish", "tur");
    map.insert("Uighur", "uig");
    map.insert("Ukrainian", "ukr");
    map.insert("Urdu", "urd");
    map.insert("Uzbek (Alternate)", "uzb_cyrl");
    map.insert("Uzbek", "uzb");
    map.insert("Vietnamese", "vie");
    map.insert("Welsh", "cym");
    map.insert("Yiddish", "yid");

    return map;
}

QMap<QString, QString> OcrEngine::populateCodeMap()
{
    QMap<QString, QString> map;

    for(auto key : mapLang.keys())
    {
        map.insert(mapLang[key], key);
    }

    return map;
}

QMap<QString, QString> OcrEngine::populateAltLangMap()
{
    QMap<QString, QString> map;

    map.insert("Danish (Alternate)", "Danish");
    map.insert("Georgian (Old)", "Georgian");
    map.insert("German (Alternate)", "German");
    map.insert("Italian (Old)", "Italian");
    map.insert("Middle English (1100-1500)", "English");
    map.insert("Middle French (1400-1600)", "French");
    map.insert("Slovak (Alternate)", "Slovak");
    map.insert("Spanish (Old)", "Spanish");

    return map;
}

const QMap<QString, QString> OcrEngine::mapLang = populateLangMap();
const QMap<QString, QString> OcrEngine::mapCode = populateCodeMap();
const QMap<QString, QString> OcrEngine::mapLangAlt = populateAltLangMap();
