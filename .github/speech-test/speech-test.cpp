// Writes a text as speech to a WAV file, with the same code as the program.
// Usage: speech-test <OCR language> <voice> <rate> <text file> <WAV file>
// Copy it to the folder of the program, because it uses the "speech" folder next to it.
#include <QCoreApplication>
#include <QDataStream>
#include <QElapsedTimer>
#include <QFile>
#include <cstdio>

#include "../../AiVoice.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    const QStringList args = app.arguments();
    QFile in(args.value(4));

    if(args.length() != 6 || !in.open(QIODevice::ReadOnly))
    {
        return 2;
    }

    QElapsedTimer timer;
    timer.start();
    qint64 firstMillisec = -1;
    QVector<float> samples;
    AiVoice voice;

    const QString error = voice.synthesize(QString::fromUtf8(in.readAll()), args[1], args[2], args[3].toInt(), []{ return false; },
                                           [&](const QVector<float> &part)
    {
        firstMillisec = firstMillisec < 0 ? timer.elapsed() : firstMillisec;
        samples += part;
    });

    if(!error.isEmpty())
    {
        fprintf(stderr, "%s\n", qPrintable(error));
        return 1;
    }

    QFile file(args[5]);

    if(!file.open(QIODevice::WriteOnly))
    {
        return 2;
    }

    QDataStream out(&file);
    out.setByteOrder(QDataStream::LittleEndian);
    const quint32 size = samples.size() * 2;
    out.writeRawData("RIFF", 4);
    out << quint32(36 + size);
    out.writeRawData("WAVEfmt ", 8);
    out << quint32(16) << quint16(1) << quint16(1) << quint32(AiVoice::sampleRate) << quint32(AiVoice::sampleRate * 2) << quint16(2) << quint16(16);
    out.writeRawData("data", 4);
    out << size;

    for(float sample : samples)
    {
        out << qint16(qBound(-1.0f, sample, 1.0f) * 32767);
    }

    printf("%.1f s of speech in %.1f s, first part after %.1f s\n", samples.size() / double(AiVoice::sampleRate), timer.elapsed() / 1000.0, firstMillisec / 1000.0);
    return 0;
}
