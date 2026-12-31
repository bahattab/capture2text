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

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include "AiPreset.h"

QList<AiPreset> AiPreset::getDefaults()
{
    return QList<AiPreset>()
            << AiPreset("Correct grammar", "Correct the grammar, spelling and punctuation. Keep the original language, meaning and tone.")
            << AiPreset("Simplify", "Simplify the text so that it is easy to understand. Keep the original language and meaning.")
            << AiPreset("Summarize", "Summarize the text concisely in its original language.")
            << AiPreset("Change from passive to active language", "Rewrite the text using the active voice instead of the passive voice. Keep the original language.")
            << AiPreset("Create variation", "Write a variation of the text with different wording but the same meaning, language and approximate length.")
            << AiPreset("Rewrite more polite", "Rewrite the text in a more polite tone. Keep the original language.")
            << AiPreset("Rewrite more informal", "Rewrite the text in a more informal tone. Keep the original language.")
            << AiPreset("Change to first-person plural form", "Rewrite the text in the first-person plural (\"we\"). Keep the original language.")
            << AiPreset("Change to first-person form", "Rewrite the text in the first-person singular (\"I\"). Keep the original language.")
            << AiPreset("Change to male gender", "Rewrite the text using the male grammatical gender for the persons it refers to. Keep the original language.")
            << AiPreset("Change to female gender", "Rewrite the text using the female grammatical gender for the persons it refers to. Keep the original language.")
            << AiPreset("Change to plural", "Change the text from singular to plural. Keep the original language.")
            << AiPreset("Change to singular", "Change the text from plural to singular. Keep the original language.")
            << AiPreset("Create Effective Detailed AI Prompt", "Turn the text into an effective, detailed prompt for an AI assistant. State the role, the task, the context, the constraints and the expected output format.")
            << AiPreset("Translate to Arabic", "Translate the text into Modern Standard Arabic.")
            << AiPreset("Translate to English", "Translate the text into English.")
            << AiPreset("Change text to be short", "Shorten the text as much as possible without losing important information. Keep the original language.")
            << AiPreset("Rewrite in longer form", "Rewrite the text in a longer, more detailed form without inventing facts. Keep the original language.")
            << AiPreset("Fix Spelling", "Fix spelling mistakes and OCR recognition errors only. Do not change anything else.")
            << AiPreset("Create a perfect prompt", "Turn the text into a reusable skeleton of an advanced system prompt. Give it a role, a task and context, keep it general enough for any topic, and put brackets where information needs to be inserted.");
}

QString AiPreset::listToJson(const QList<AiPreset> &presets)
{
    QJsonArray array;

    for(const AiPreset &preset : presets)
    {
        QJsonObject obj;
        obj["label"] = preset.label;
        obj["instruction"] = preset.instruction;
        obj["model"] = preset.model;
        array.append(obj);
    }

    return QString::fromUtf8(QJsonDocument(array).toJson(QJsonDocument::Compact));
}

QList<AiPreset> AiPreset::jsonToList(const QString &json)
{
    QList<AiPreset> presets;

    for(const QJsonValue &value : QJsonDocument::fromJson(json.toUtf8()).array())
    {
        QJsonObject obj = value.toObject();
        AiPreset preset(obj["label"].toString(), obj["instruction"].toString(), obj["model"].toString());

        if(!preset.label.isEmpty() && !preset.instruction.isEmpty())
        {
            presets.append(preset);
        }
    }

    return presets;
}
