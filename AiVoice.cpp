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

// Loads onnxruntime.dll when it is needed, so that the program also starts without it.
// It must come before the include.
#define ORT_API_MANUAL_INIT
#include <onnxruntime_cxx_api.h>

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLibrary>
#include <QMap>
#include <QRegularExpression>
#include <QThread>
#include <QtMath>
#include <array>
#include <random>

#ifdef Q_OS_WIN
#define NOMINMAX
#include <windows.h>
#endif

#include "AiVoice.h"

// The languages of the model. Key = OCR language, value = code
static const QMap<QString, QString> langCodes =
{
    { "Arabic", "ar" }, { "Bulgarian", "bg" }, { "Croatian", "hr" }, { "Czech", "cs" }, { "Danish", "da" },
    { "Dutch", "nl" }, { "English", "en" }, { "Estonian", "et" }, { "Finnish", "fi" }, { "French", "fr" },
    { "German", "de" }, { "Greek", "el" }, { "Hindi", "hi" }, { "Hungarian", "hu" }, { "Indonesian", "id" },
    { "Italian", "it" }, { "Japanese", "ja" }, { "Korean", "ko" }, { "Latvian", "lv" }, { "Lithuanian", "lt" },
    { "Polish", "pl" }, { "Portuguese", "pt" }, { "Romanian", "ro" }, { "Russian", "ru" }, { "Slovak", "sk" },
    { "Slovenian", "sl" }, { "Spanish", "es" }, { "Swedish", "sv" }, { "Turkish", "tr" }, { "Ukrainian", "uk" },
    { "Vietnamese", "vi" }
};

// Values of tts.json
static const int latentChannels = 24 * 6;
static const int samplesPerLatent = 512 * 6;

struct AiVoice::Model
{
    Ort::Env env;
    Ort::Session durationPredictor;
    Ort::Session textEncoder;
    Ort::Session vectorEstimator;
    Ort::Session vocoder;
    QVector<qint64> characterIds; // Index = UTF-16 code unit. -1 = the model does not know this character

    explicit Model(const QString &path)
        : env(ORT_LOGGING_LEVEL_ERROR),
          durationPredictor(open(path + "/duration_predictor.onnx")),
          textEncoder(open(path + "/text_encoder.onnx")),
          vectorEstimator(open(path + "/vector_estimator.onnx")),
          vocoder(open(path + "/vocoder.onnx"))
    {
        for(const QJsonValue &id : readJson(path + "/unicode_indexer.json").array())
        {
            characterIds.append(id.toInt());
        }
    }

    Ort::Session open(const QString &file)
    {
#ifdef Q_OS_WIN
        return Ort::Session(env, QDir::toNativeSeparators(file).toStdWString().c_str(), Ort::SessionOptions());
#else
        return Ort::Session(env, file.toLocal8Bit().constData(), Ort::SessionOptions());
#endif
    }

    static QJsonDocument readJson(const QString &name)
    {
        QFile file(name);

        if(!file.open(QIODevice::ReadOnly))
        {
            throw std::runtime_error(("Unable to open " + name).toStdString());
        }

        return QJsonDocument::fromJson(file.readAll());
    }

    // The nested arrays of a voice file as one array
    static void flatten(const QJsonValue &value, std::vector<float> &result)
    {
        if(value.isArray())
        {
            for(const QJsonValue &item : value.toArray())
            {
                flatten(item, result);
            }
        }
        else
        {
            result.push_back((float)value.toDouble());
        }
    }
};

template <typename T, size_t N>
static Ort::Value makeTensor(std::vector<T> &data, const std::array<int64_t, N> &shape)
{
    static const Ort::MemoryInfo memory = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
    return Ort::Value::CreateTensor<T>(memory, data.data(), data.size(), shape.data(), N);
}

// Every graph of the model has one output
static std::vector<float> run(Ort::Session &session, const std::vector<const char*> &names, const std::vector<Ort::Value> &inputs)
{
    Ort::AllocatorWithDefaultOptions allocator;
    Ort::AllocatedStringPtr outputName = session.GetOutputNameAllocated(0, allocator);
    const char *outputNames[] = { outputName.get() };

    std::vector<Ort::Value> outputs = session.Run(Ort::RunOptions(), names.data(), inputs.data(), inputs.size(), outputNames, 1);

    const float *data = outputs[0].GetTensorData<float>();
    return std::vector<float>(data, data + outputs[0].GetTensorTypeAndShapeInfo().GetElementCount());
}

AiVoice::AiVoice()
{
}

AiVoice::~AiVoice()
{
}

QString AiVoice::getModelPath()
{
    return QCoreApplication::applicationDirPath() + "/speech";
}

QStringList AiVoice::getVoices()
{
    QStringList voices;

    if(QFile::exists(getModelPath() + "/vector_estimator.onnx"))
    {
        for(const QString &file : QDir(getModelPath() + "/voices").entryList(QStringList("*.json"), QDir::Files, QDir::Name))
        {
            voices.append(QString(file).remove(".json"));
        }
    }

    return voices;
}

QString AiVoice::getDisplayName(const QString &voice)
{
    return (voice.startsWith("F") ? "Female " : "Male ") + voice.mid(1);
}

bool AiVoice::supportsLang(const QString &ocrLang)
{
    return langCodes.contains(ocrLang);
}

bool AiVoice::isRecommended()
{
#ifdef Q_OS_WIN
    MEMORYSTATUSEX memory;
    memory.dwLength = sizeof(memory);

    // A computer with 4 GB reports a little less
    if(!GlobalMemoryStatusEx(&memory) || memory.ullTotalPhys < 3800ULL * 1024 * 1024)
    {
        return false;
    }
#endif

    return QThread::idealThreadCount() >= 4;
}

// Returns parts of the text that end with a sentence, if possible
QStringList AiVoice::splitText(const QString &text, int maxLength)
{
    static const QRegularExpression sentenceEnd("(?<=[.!?\\x{061F}\\x{06D4}\\x{0964}\\x{2026}])\\s+|(?<=[\\x{3002}\\x{FF01}\\x{FF1F}])|\\n\\s*\\n");

    QStringList parts;
    QString part;

    for(QString sentence : text.split(sentenceEnd, Qt::SkipEmptyParts))
    {
        sentence = sentence.simplified();

        if(!part.isEmpty() && part.length() + sentence.length() >= maxLength)
        {
            parts.append(part);
            part.clear();
        }

        while(sentence.length() > maxLength)
        {
            int space = sentence.lastIndexOf(' ', maxLength);
            int length = space > 0 ? space : maxLength;
            parts.append(sentence.left(length));
            sentence = sentence.mid(length).trimmed();
        }

        part = (part + " " + sentence).trimmed();
    }

    if(!part.isEmpty())
    {
        parts.append(part);
    }

    return parts;
}

// Prepares the text like the Python package of Supertonic (MIT License, Copyright (c) Supertone Inc.)
QString AiVoice::normalizeText(QString text)
{
    text = text.normalized(QString::NormalizationForm_KD);

    text.replace(QRegularExpression("[\\x{2011}\\x{2013}\\x{2014}]"), "-");
    text.replace(QRegularExpression("[\\x{201C}\\x{201D}]"), "\"");
    text.replace(QRegularExpression("[\\x{2018}\\x{2019}\\x{00B4}`]"), "'");
    text.replace(QRegularExpression("[_\\[\\]|/#\\x{00AF}\\x{2190}\\x{2192}]"), " ");
    text.replace("@", " at ");
    text.replace("e.g.,", "for example, ");
    text.replace("i.e.,", "that is, ");
    text.replace(QRegularExpression(" ([,.!?;:'])"), "\\1");
    text.replace(QRegularExpression("([\"'])\\1+"), "\\1");
    text = text.simplified();

    if(!text.contains(QRegularExpression("[.!?;:,'\")\\]}\\x{2026}\\x{3002}\\x{300D}\\x{300F}\\x{3011}\\x{3009}\\x{300B}\\x{203A}\\x{00BB}]$")))
    {
        text += ".";
    }

    return text;
}

QString AiVoice::synthesize(const QString &text, const QString &ocrLang, const QString &voice, int rate,
                            const std::function<bool()> &isCanceled,
                            const std::function<void(const QVector<float> &samples)> &output)
{
    try
    {
        if(model == nullptr)
        {
            // Not the older onnxruntime.dll of Windows
            QLibrary library(QCoreApplication::applicationDirPath() + "/onnxruntime");
            auto getApiBase = (const OrtApiBase *(ORT_API_CALL*)())library.resolve("OrtGetApiBase");
            const OrtApi *api = getApiBase == nullptr ? nullptr : getApiBase()->GetApi(ORT_API_VERSION);

            if(api == nullptr)
            {
                return "Unable to load ONNX Runtime. " + library.errorString();
            }

            Ort::InitApi(api);
            model.reset(new Model(getModelPath()));
        }

        QJsonObject voiceFile = Model::readJson(getModelPath() + "/voices/" + voice + ".json").object();
        std::vector<float> textStyle, durationStyle;
        Model::flatten(voiceFile["style_ttl"].toObject()["data"], textStyle);
        Model::flatten(voiceFile["style_dp"].toObject()["data"], durationStyle);

        const QString code = langCodes.value(ocrLang);
        const std::array<int64_t, 3> textStyleShape = { 1, 50, 256 };
        const std::array<int64_t, 3> durationStyleShape = { 1, 8, 16 };

        if(textStyle.size() != 50 * 256 || durationStyle.size() != 8 * 16)
        {
            return "The voice file is damaged: " + voice;
        }

        // 1.05 is the normal speed of the model. Above 1.5, it is hard to understand.
        const float speed = (float)(1.05 * qPow(1.4, rate / 10.0));

        // More steps sound better, but take longer
        const int steps = 8;

        std::mt19937 random(0);
        std::normal_distribution<float> normal;

        // Short parts, so that the first one is ready soon
        for(const QString &part : splitText(text, code == "ko" || code == "ja" ? 80 : 150))
        {
            std::vector<int64_t> ids;
            bool hasText = false;

            for(const QChar &c : normalizeText(part))
            {
                if(model->characterIds.value(c.unicode(), -1) >= 0)
                {
                    ids.push_back(model->characterIds[c.unicode()]);
                    hasText = hasText || c.isLetterOrNumber();
                }
            }

            if(!hasText)
            {
                continue;
            }

            auto addTag = [&](const QString &tag, std::vector<int64_t>::iterator position)
            {
                std::vector<int64_t> tagIds;

                for(const QChar &c : tag)
                {
                    tagIds.push_back(model->characterIds.value(c.unicode()));
                }

                ids.insert(position, tagIds.begin(), tagIds.end());
            };

            addTag("<" + code + ">", ids.begin());
            addTag("</" + code + ">", ids.end());

            const int64_t textLength = (int64_t)ids.size();
            std::vector<float> textMask(ids.size(), 1.0f);
            const std::array<int64_t, 2> idsShape = { 1, textLength };
            const std::array<int64_t, 3> textMaskShape = { 1, 1, textLength };

            std::vector<Ort::Value> inputs;
            inputs.push_back(makeTensor(ids, idsShape));
            inputs.push_back(makeTensor(durationStyle, durationStyleShape));
            inputs.push_back(makeTensor(textMask, textMaskShape));
            const float seconds = run(model->durationPredictor, { "text_ids", "style_dp", "text_mask" }, inputs)[0] / speed;

            inputs.clear();
            inputs.push_back(makeTensor(ids, idsShape));
            inputs.push_back(makeTensor(textStyle, textStyleShape));
            inputs.push_back(makeTensor(textMask, textMaskShape));
            std::vector<float> encodedText = run(model->textEncoder, { "text_ids", "style_ttl", "text_mask" }, inputs);
            const std::array<int64_t, 3> encodedTextShape = { 1, (int64_t)encodedText.size() / textLength, textLength };

            const int sampleCount = (int)(seconds * sampleRate);
            const int64_t latentLength = qMax(1, (sampleCount + samplesPerLatent - 1) / samplesPerLatent);
            std::vector<float> latentMask(latentLength, 1.0f);
            std::vector<float> latent(latentChannels * latentLength);
            const std::array<int64_t, 3> latentShape = { 1, latentChannels, latentLength };
            const std::array<int64_t, 3> latentMaskShape = { 1, 1, latentLength };
            const std::array<int64_t, 1> stepShape = { 1 };
            std::vector<float> totalSteps(1, (float)steps);

            for(float &value : latent)
            {
                value = normal(random);
            }

            for(int step = 0; step < steps; step++)
            {
                if(isCanceled())
                {
                    return "";
                }

                std::vector<float> currentStep(1, (float)step);

                inputs.clear();
                inputs.push_back(makeTensor(latent, latentShape));
                inputs.push_back(makeTensor(encodedText, encodedTextShape));
                inputs.push_back(makeTensor(textStyle, textStyleShape));
                inputs.push_back(makeTensor(textMask, textMaskShape));
                inputs.push_back(makeTensor(latentMask, latentMaskShape));
                inputs.push_back(makeTensor(currentStep, stepShape));
                inputs.push_back(makeTensor(totalSteps, stepShape));
                latent = run(model->vectorEstimator, { "noisy_latent", "text_emb", "style_ttl", "text_mask", "latent_mask", "current_step", "total_step" }, inputs);
            }

            inputs.clear();
            inputs.push_back(makeTensor(latent, latentShape));
            std::vector<float> wave = run(model->vocoder, { "latent" }, inputs);

            if(isCanceled())
            {
                return "";
            }

            // The end is padding. Add a short pause between the parts instead.
            wave.resize(qMin(wave.size(), (size_t)sampleCount));
            wave.resize(wave.size() + sampleRate / 5, 0.0f);
            output(QVector<float>(wave.begin(), wave.end()));
        }
    }
    catch(const std::exception &e)
    {
        return QString::fromLocal8Bit(e.what());
    }

    return "";
}
