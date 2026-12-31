#ifndef SPEECH_H
#define SPEECH_H

#include <QMutex>
#include <QTextToSpeech>
#include <QThread>
#include <QWaitCondition>
#include <atomic>

// Makes and plays the speech of the AI voices in the background
class AiVoicePlayer : public QThread
{
    Q_OBJECT

public:
    AiVoicePlayer();
    ~AiVoicePlayer();

    // Each call replaces the previous text
    void say(const QString &text, const QString &ocrLang, const QString &voice, int volume, int rate);
    void stop();

signals:
    void failed(QString error);

protected:
    void run() override;

private:
    struct Request
    {
        QString text;
        QString ocrLang;
        QString voice;
        int volume;
        int rate;
    };

    QMutex mutex;
    QWaitCondition condition;
    Request request;
    std::atomic<int> requestId; // Changes when the current speech must stop
    std::atomic<bool> quitting;
};

class Speech : public QObject
{
    Q_OBJECT

public:
    // Instead of the locale of a Windows voice
    static const QString aiLocale;

    static Speech& getInstance()
    {
        static Speech instance;
        return instance;
    }

    static bool isSpeechEnabledForCurrentLang();

    void sayText(QString text);
    void sayText(QString text, QString ocrLang, QString locale, QString selectedVoice, int volume, int rate, int pitch);

    ~Speech()
    {
        delete speech;
    }

private:
    Speech();
    void aiVoiceFailed(QString error);

    QTextToSpeech *speech;
    AiVoicePlayer aiVoicePlayer;
};

#endif // SPEECH_H
