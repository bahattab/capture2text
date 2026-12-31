#ifndef AIVOICE_H
#define AIVOICE_H

#include <QString>
#include <QStringList>
#include <QVector>
#include <functional>
#include <memory>

// Text-to-speech with the Supertonic 3 model and ONNX Runtime. Runs on this computer, without a connection.
// The model is in the "speech" folder next to the program.
class AiVoice
{
public:
    static const int sampleRate = 44100;

    AiVoice();
    ~AiVoice();

    // Empty if the model is not installed
    static QStringList getVoices();

    // For example "Female 1" for "F1"
    static QString getDisplayName(const QString &voice);

    static bool supportsLang(const QString &ocrLang);

    // Is this computer fast enough to use these voices by default?
    static bool isRecommended();

    // Passes the samples of each part of the text to output as soon as it is ready.
    // Stops when isCanceled returns true. rate is from -10 to 10.
    // Returns an error message, or an empty string on success.
    QString synthesize(const QString &text, const QString &ocrLang, const QString &voice, int rate,
                       const std::function<bool()> &isCanceled,
                       const std::function<void(const QVector<float> &samples)> &output);

private:
    struct Model;

    static QString getModelPath();
    static QStringList splitText(const QString &text, int maxLength);
    static QString normalizeText(QString text);

    std::unique_ptr<Model> model;
};

#endif // AIVOICE_H
