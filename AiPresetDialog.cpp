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

#include <QPushButton>

#include "AiPresetDialog.h"
#include "ui_AiPresetDialog.h"

static const char *AUTO_MODEL = "Auto";

AiPresetDialog::AiPresetDialog(const AiPreset &preset, const QStringList &models, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AiPresetDialog)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    ui->lineEditLabel->setText(preset.label);
    ui->plainTextEditInstruction->setPlainText(preset.instruction);
    ui->comboBoxModel->addItem(AUTO_MODEL);
    ui->comboBoxModel->addItems(models);
    ui->comboBoxModel->setCurrentText(preset.model.isEmpty() ? AUTO_MODEL : preset.model);

    ui->pushButtonAdvanced->setChecked(!preset.model.isEmpty());
    ui->widgetAdvanced->setVisible(ui->pushButtonAdvanced->isChecked());

    connect(ui->pushButtonAdvanced, &QPushButton::toggled, ui->widgetAdvanced, &QWidget::setVisible);
    connect(ui->lineEditLabel, &QLineEdit::textChanged, this, &AiPresetDialog::updateOkButton);
    connect(ui->plainTextEditInstruction, &QPlainTextEdit::textChanged, this, &AiPresetDialog::updateOkButton);
    updateOkButton();
}

AiPresetDialog::~AiPresetDialog()
{
    delete ui;
}

AiPreset AiPresetDialog::getPreset() const
{
    QString model = ui->comboBoxModel->currentText().trimmed();

    return AiPreset(ui->lineEditLabel->text().trimmed(),
                    ui->plainTextEditInstruction->toPlainText().trimmed(),
                    model.compare(AUTO_MODEL, Qt::CaseInsensitive) == 0 ? "" : model);
}

void AiPresetDialog::on_labelReset_linkActivated(const QString &)
{
    ui->comboBoxModel->setCurrentText(AUTO_MODEL);
}

void AiPresetDialog::updateOkButton()
{
    AiPreset preset = getPreset();
    ui->buttonBox->button(QDialogButtonBox::Ok)->setEnabled(!preset.label.isEmpty()
                                                            && !preset.instruction.isEmpty());
}
