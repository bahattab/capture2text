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

#include <QDesktopServices>
#include <QUrl>

#include "AiPresetDialog.h"
#include "AiSettingsWidget.h"
#include "Settings.h"
#include "ui_AiSettingsWidget.h"

AiSettingsWidget::AiSettingsWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::AiSettingsWidget)
{
    ui->setupUi(this);

    for(const AiEngine &engine : AiClient::getEngines())
    {
        ui->comboBoxEngine->addItem(engine.name, engine.id);
    }

    connect(&client, &AiClient::modelsFetched, this, &AiSettingsWidget::modelsFetched);
}

AiSettingsWidget::~AiSettingsWidget()
{
    delete ui;
}

void AiSettingsWidget::load()
{
    for(const AiEngine &engine : AiClient::getEngines())
    {
        apiKeys[engine.id] = Settings::getAiApiKey(engine.id);
        models[engine.id] = Settings::getAiModels(engine.id);
    }

    int index = ui->comboBoxEngine->findData(Settings::getAiEngine());
    ui->comboBoxEngine->setCurrentIndex(qMax(index, 0));
    on_comboBoxEngine_currentIndexChanged(ui->comboBoxEngine->currentIndex());

    ui->spinBoxTimeout->setValue(Settings::getAiTimeout() / 1000);
    ui->plainTextEditAboutUser->setPlainText(Settings::getAiAboutUser());
    ui->plainTextEditResponseStyle->setPlainText(Settings::getAiResponseStyle());

    presets = Settings::getAiPresets();
    showPresets(0);
}

void AiSettingsWidget::save()
{
    Settings::setAiEngine(getEngineId());

    for(const AiEngine &engine : AiClient::getEngines())
    {
        Settings::setAiApiKey(engine.id, apiKeys[engine.id].trimmed());
        Settings::setAiModels(engine.id, models[engine.id]);
    }

    Settings::setAiTimeout(ui->spinBoxTimeout->value() * 1000);
    Settings::setAiAboutUser(ui->plainTextEditAboutUser->toPlainText());
    Settings::setAiResponseStyle(ui->plainTextEditResponseStyle->toPlainText());
    Settings::setAiPresets(presets);
}

QString AiSettingsWidget::getEngineId() const
{
    return ui->comboBoxEngine->currentData().toString();
}

void AiSettingsWidget::on_comboBoxEngine_currentIndexChanged(int)
{
    AiEngine engine = AiClient::getEngine(getEngineId());

    client.cancel();
    ui->pushButtonRefresh->setEnabled(true);
    ui->labelStatus->clear();
    ui->pushButtonVisit->setText(tr("Visit %1").arg(engine.name));
    ui->labelApiKey->setVisible(engine.needsKey);
    ui->lineEditApiKey->setVisible(engine.needsKey);
    ui->lineEditApiKey->setText(apiKeys[engine.id]);
    showModels();
}

void AiSettingsWidget::on_pushButtonVisit_clicked()
{
    QDesktopServices::openUrl(QUrl(AiClient::getEngine(getEngineId()).website));
}

void AiSettingsWidget::on_lineEditApiKey_textEdited(const QString &text)
{
    apiKeys[getEngineId()] = text;
    ui->labelStatus->clear();
}

void AiSettingsWidget::on_pushButtonRefresh_clicked()
{
    AiConfig config = Settings::getAiConfig(getEngineId());
    config.apiKey = apiKeys[getEngineId()];
    config.timeoutMillisec = ui->spinBoxTimeout->value() * 1000;

    ui->pushButtonRefresh->setEnabled(false);
    ui->labelStatus->setText(tr("Connecting..."));
    client.fetchModels(config);
}

void AiSettingsWidget::modelsFetched(QStringList fetchedModels, QString error)
{
    ui->pushButtonRefresh->setEnabled(true);

    if(!error.isEmpty())
    {
        ui->labelStatus->setText(error);
        return;
    }

    ui->labelStatus->setText(QString(QChar(0x2714)) + " " + tr("Connected"));
    models[getEngineId()] = fetchedModels;
    showModels();
}

void AiSettingsWidget::showModels()
{
    ui->plainTextEditModels->setPlainText(models[getEngineId()].join(", "));
}

void AiSettingsWidget::showPresets(int currentRow)
{
    ui->listWidgetPresets->clear();

    for(const AiPreset &preset : presets)
    {
        ui->listWidgetPresets->addItem(preset.label);
    }

    ui->listWidgetPresets->setCurrentRow(qMin(currentRow, presets.size() - 1));
    on_listWidgetPresets_currentRowChanged(ui->listWidgetPresets->currentRow());
}

void AiSettingsWidget::on_listWidgetPresets_currentRowChanged(int row)
{
    ui->pushButtonPresetEdit->setEnabled(row >= 0);
    ui->pushButtonPresetDelete->setEnabled(row >= 0);
}

void AiSettingsWidget::on_listWidgetPresets_doubleClicked(const QModelIndex &)
{
    on_pushButtonPresetEdit_clicked();
}

void AiSettingsWidget::on_pushButtonPresetAdd_clicked()
{
    AiPresetDialog dialog(AiPreset(), models[getEngineId()], this);

    if(dialog.exec() == QDialog::Accepted)
    {
        presets.append(dialog.getPreset());
        showPresets(presets.size() - 1);
    }
}

void AiSettingsWidget::on_pushButtonPresetEdit_clicked()
{
    int row = ui->listWidgetPresets->currentRow();

    if(row < 0)
    {
        return;
    }

    AiPresetDialog dialog(presets[row], models[getEngineId()], this);

    if(dialog.exec() == QDialog::Accepted)
    {
        presets[row] = dialog.getPreset();
        showPresets(row);
    }
}

void AiSettingsWidget::on_pushButtonPresetDelete_clicked()
{
    int row = ui->listWidgetPresets->currentRow();

    if(row >= 0)
    {
        presets.removeAt(row);
        showPresets(row);
    }
}

void AiSettingsWidget::on_labelPresetsReset_linkActivated(const QString &)
{
    presets = AiPreset::getDefaults();
    showPresets(0);
}
