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

#ifndef AICLIENT_H
#define AICLIENT_H

#include <QHash>
#include <QList>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QObject>
#include <QStringList>
#include <QTimer>

#include "AiPreset.h"

struct AiEngine
{
    QString id;        // Used as settings key
    QString name;      // Display name
    QString website;   // Where to get an API key or the software
    QString baseUrl;   // Without trailing slash
    QString autoModel; // Model used for "Auto". Empty = pick from the models offered by the server
    bool needsKey;     // false for engines that run on the user's own computer
};

struct AiConfig
{
    QString engineId;
    QString apiKey;
    QString baseUrl; // Empty = default URL of the engine
    QString aboutUser;
    QString responseStyle;
    int timeoutMillisec;

    AiConfig() : timeoutMillisec(60000) { }
};

// Talks to the supported AI services. Handles one request at a time.
class AiClient : public QObject
{
    Q_OBJECT

public:
    explicit AiClient(QObject *parent = 0);

    static QList<AiEngine> getEngines();
    static AiEngine getEngine(const QString &id);

    void fetchModels(const AiConfig &config);
    void process(const AiConfig &config, const AiPreset &preset, const QString &text);
    void cancel();
    bool isBusy() const;

signals:
    // error is empty on success
    void modelsFetched(QStringList models, QString error);

    // When the response was cut off, both result and error are set
    void processed(QString result, QString error);

private:
    enum Step
    {
        STEP_NONE,
        STEP_CHECK_KEY,
        STEP_MODELS,
        STEP_CHAT
    };

    bool begin(const AiConfig &newConfig, QString &error);
    void send(Step newStep, const QString &path, const QByteArray &body = QByteArray());
    void sendChat(const QString &model);
    void replyFinished();
    void timedOut();
    void finish(const QStringList &models, const QString &result, const QString &error);
    QString buildSystemPrompt() const;
    QString getBaseUrl() const;
    QString getReplyError(QNetworkReply *finishedReply, const QByteArray &data) const;
    static QString pickAutoModel(const QString &engineId, const QStringList &models);
    static void parseChat(const QByteArray &data, bool anthropic, QString &result, QString &error);

    QNetworkAccessManager manager;
    QNetworkReply *reply;
    QTimer timer;

    Step step;
    bool processing; // true: process(), false: fetchModels()
    AiConfig config;
    AiEngine engine;
    AiPreset preset;
    QString text;
};

#endif // AICLIENT_H
