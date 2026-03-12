#ifndef TEXTEDITOR_H
#define TEXTEDITOR_H
#include <string>
#include <QDialog>

using std::string;
namespace Ui {
class TextEditor;
}

class TextEditor : public QDialog
{
    Q_OBJECT

public:
    explicit TextEditor(QWidget *parent = nullptr);
    ~TextEditor();

    string getText();
    void setText(const QString &text);

private slots:
    void on_SaveButton_clicked();

private:
    Ui::TextEditor *ui;
};

#endif // TEXTEDITOR_H
