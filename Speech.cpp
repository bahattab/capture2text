#include <QDebug>
#include <QMessageBox>
#include <QMutexLocker>
#include <memory>
#include <vector>
#include <windows.h>
#include <mmsystem.h>

#include "AiVoice.h"
#include "Speech.h"
#include "Settings.h"

const QString Speech::aiLocale = "<AI>";

AiVoicePlayer::AiVoicePlayer()
    : request(), requestId(0), quitting(false)
{
}

AiVoicePlayer::~AiVoicePlayer()
{
    quitting = true;
    stop();
    wait();
}

void AiVoicePlayer::say(const QString &text, const QString &ocrLang, const QString &voice, int volume, int rate)
{
    QMutexLocker locker(&mutex);
    request = Request{text, ocrLang, voice, volume, rate};
    requestId++;
    condition.wakeAll();

    if(!isRunning())
    {
        start();
    }
}

void AiVoicePlayer::stop()
{
    QMutexLocker locker(&mutex);
    request.text.clear();
    requestId++;
    condition.wakeAll();
}

void AiVoicePlayer::run()
{
    // The model needs several hundred megabytes, so free it when it was not used for a while
    const unsigned long idleMillisec = 5 * 60 * 1000;

    std::unique_ptr<AiVoice> aiVoice;
    int doneId = -1;

    while(!quitting)
    {
        Request current;

        {
            QMutexLocker locker(&mutex);

            while(!quitting && doneId == requestId)
            {
                if(!condition.wait(&mutex, aiVoice == nullptr ? ULONG_MAX : idleMillisec))
                {
                    aiVoice.reset();
                }
            }

            current = request;
            doneId = requestId;
        }

        if(quitting || current.text.trimmed().isEmpty())
        {
            continue;
        }

        auto isCanceled = [&]{ return doneId != requestId; };

        WAVEFORMATEX format = {};
        format.wFormatTag = WAVE_FORMAT_PCM;
        format.nChannels = 1;
        format.wBitsPerSample = 16;
        format.nBlockAlign = 2;
        format.nSamplesPerSec = AiVoice::sampleRate;
        format.nAvgBytesPerSec = AiVoice::sampleRate * 2;

        struct Buffer
        {
            std::vector<qint16> samples;
            WAVEHDR header;
        };

        HWAVEOUT device = nullptr;
        std::vector<std::unique_ptr<Buffer>> buffers;

        if(waveOutOpen(&device, WAVE_MAPPER, &format, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR)
        {
            emit failed("Unable to open the sound output of Windows.");
            continue;
        }

        if(aiVoice == nullptr)
        {
            aiVoice.reset(new AiVoice());
        }

        const QString error = aiVoice->synthesize(current.text, current.ocrLang, current.voice, current.rate, isCanceled,
                                                  [&](const QVector<float> &samples)
        {
            std::unique_ptr<Buffer> buffer(new Buffer());

            for(float sample : samples)
            {
                buffer->samples.push_back((qint16)(qBound(-1.0f, sample, 1.0f) * 32767 * current.volume / 100));
            }

            buffer->header = WAVEHDR();
            buffer->header.lpData = (LPSTR)buffer->samples.data();
            buffer->header.dwBufferLength = (DWORD)(buffer->samples.size() * 2);
            waveOutPrepareHeader(device, &buffer->header, sizeof(WAVEHDR));

            // Windows plays the buffers one after the other. One that was not accepted must not be waited for.
            if(waveOutWrite(device, &buffer->header, sizeof(WAVEHDR)) != MMSYSERR_NOERROR)
            {
                buffer->header.dwFlags |= WHDR_DONE;
            }

            buffers.push_back(std::move(buffer));
        });

        while(!isCanceled() && !buffers.empty() && !(buffers.back()->header.dwFlags & WHDR_DONE))
        {
            msleep(20);
        }

        waveOutReset(device);

        for(auto &buffer : buffers)
        {
            waveOutUnprepareHeader(device, &buffer->header, sizeof(WAVEHDR));
        }

        waveOutClose(device);

        if(!error.isEmpty() && !isCanceled())
        {
            emit failed(error);
        }
    }
}

Speech::Speech()
{
    speech = new QTextToSpeech(nullptr);
    connect(&aiVoicePlayer, &AiVoicePlayer::failed, this, &Speech::aiVoiceFailed);
}

void Speech::aiVoiceFailed(QString error)
{
    static bool shown = false;
    qDebug() << "AI voice:" << error;

    // Once, because each capture can speak
    if(!shown)
    {
        shown = true;
        QMessageBox::warning(nullptr, "Capture2Text - AI voice",
                             error + "\n\nYou can select a Windows voice in Settings, Speech.");
    }
}

bool Speech::isSpeechEnabledForCurrentLang()
{
    if(!Settings::getSpeechEnable())
    {
        return false;
    }

    QString locale;
    QString selectedVoice;
    int rate;
    int pitch;

    Settings::getSpeechInfo(Settings::getOcrLang(), locale, selectedVoice, rate, pitch);

    if(selectedVoice == "<Disabled>")
    {
        return false;
    }

    return true;
}

void Speech::sayText(QString text)
{
    if(!Settings::getSpeechEnable())
    {
        speech->stop();
        aiVoicePlayer.stop();
        return;
    }

    QString locale;
    QString selectedVoice;
    int rate;
    int pitch;

    Settings::getSpeechInfo(Settings::getOcrLang(), locale, selectedVoice, rate, pitch);
    sayText(text, Settings::getOcrLang(), locale, selectedVoice, Settings::getSpeechVolume(), rate, pitch);
}

void Speech::sayText(QString text, QString ocrLang, QString locale, QString selectedVoice, int volume, int rate, int pitch)
{
    speech->stop();
    aiVoicePlayer.stop();

    if(selectedVoice == "<Disabled>")
    {
        return;
    }

    if(locale == aiLocale)
    {
        aiVoicePlayer.say(text, ocrLang, selectedVoice, volume, rate);
        return;
    }

    speech->setLocale(locale);

    auto voiceList = speech->availableVoices();
    foreach (const QVoice &voice, voiceList)
    {
       if(voice.name() == selectedVoice)
       {
           speech->setVoice(voice);
       }
    }

    speech->setVolume(volume / 100.0);
    speech->setRate(rate / 10.0);
    speech->setPitch(pitch / 10.0);

    speech->say(text);
}
