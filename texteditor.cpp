#include "texteditor.h"
#include "ui_texteditor.h"

TextEditor::TextEditor(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TextEditor)
{
    ui->setupUi(this);
}

TextEditor::~TextEditor()
{
    delete ui;
}

void TextEditor::on_SaveButton_clicked()
{
    accept();
}

string TextEditor::getText(){
    return ui->contentText->toPlainText().toStdString();
}

void TextEditor::setText(const QString &text) {
    ui->contentText->setPlainText(text);
}
