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

#ifndef POPUPDIALOG_H
#define POPUPDIALOG_H

#include <QDialog>
#include <QTextCursor>
#include "AiClient.h"
#include "Translate.h"

namespace Ui {
class PopupDialog;
}

class PopupDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PopupDialog(QWidget *parent = 0);
    ~PopupDialog();
    void setText(QString ocrText, QString translation);
    QString getOcrText();
    void setTopmost(bool topmost);
    void reloadAiPresets();

private slots:
    void on_PopupDialog_accepted();
    void on_PopupDialog_finished(int result);
    void on_checkBoxTopmost_toggled(bool checked);

    void on_labelFont_linkActivated(const QString &link);

    void on_pushButtonTranslate_clicked();

    void on_pushButtonSpeech_clicked();

    void on_pushButtonAiRun_clicked();

    void on_pushButtonAiCopy_clicked();

    void on_pushButtonAiReplace_clicked();

protected:
    void showEvent(QShowEvent *event);

private:
    void translationComplete(QString phrase, QString translation, bool error);
    void aiProcessed(QString result, QString error);
    void setAiResult(QString result, QString status);
    void resetAi();

    Ui::PopupDialog *ui;
    bool settingTopmost;
    Translate translate;
    AiClient aiClient;
    QList<AiPreset> aiPresets;
    QTextCursor aiCursor; // The part of the captured text that was sent to the AI
};

#endif // POPUPDIALOG_H
