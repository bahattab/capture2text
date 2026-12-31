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

#ifndef AISETTINGSWIDGET_H
#define AISETTINGSWIDGET_H

#include <QHash>
#include <QStringList>
#include <QWidget>

#include "AiClient.h"

namespace Ui {
class AiSettingsWidget;
}

// The AI page of the settings dialog
class AiSettingsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit AiSettingsWidget(QWidget *parent = 0);
    ~AiSettingsWidget();

    void load();
    void save();

private slots:
    void on_comboBoxEngine_currentIndexChanged(int index);
    void on_pushButtonVisit_clicked();
    void on_lineEditApiKey_textEdited(const QString &text);
    void on_pushButtonRefresh_clicked();
    void on_listWidgetPresets_currentRowChanged(int row);
    void on_listWidgetPresets_doubleClicked(const QModelIndex &);
    void on_pushButtonPresetAdd_clicked();
    void on_pushButtonPresetEdit_clicked();
    void on_pushButtonPresetDelete_clicked();
    void on_labelPresetsReset_linkActivated(const QString &);

private:
    void modelsFetched(QStringList models, QString error);
    void showModels();
    void showPresets(int currentRow);
    QString getEngineId() const;

    Ui::AiSettingsWidget *ui;
    AiClient client;
    QHash<QString, QString> apiKeys;    // Engine ID -> key
    QHash<QString, QStringList> models; // Engine ID -> models
    QList<AiPreset> presets;
};

#endif // AISETTINGSWIDGET_H
