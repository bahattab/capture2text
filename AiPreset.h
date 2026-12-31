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

#ifndef AIPRESET_H
#define AIPRESET_H

#include <QList>
#include <QString>

// A reusable AI instruction, such as "Correct grammar"
struct AiPreset
{
    QString label;
    QString instruction;
    QString model; // Empty = Auto

    AiPreset() { }

    AiPreset(QString _label, QString _instruction, QString _model = "")
        : label(_label), instruction(_instruction), model(_model)
    {

    }

    static QList<AiPreset> getDefaults();
    static QString listToJson(const QList<AiPreset> &presets);
    static QList<AiPreset> jsonToList(const QString &json);
};

#endif // AIPRESET_H
