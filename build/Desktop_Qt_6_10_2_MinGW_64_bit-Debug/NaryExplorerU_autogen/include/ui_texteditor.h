/********************************************************************************
** Form generated from reading UI file 'texteditor.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TEXTEDITOR_H
#define UI_TEXTEDITOR_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_TextEditor
{
public:
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *pushButton_2;
    QPushButton *pushButton_3;
    QPushButton *pushButton_4;
    QPushButton *pushButton_5;
    QPushButton *pushButton_6;
    QPushButton *pushButton;
    QWidget *widget_19;
    QWidget *widget_18;
    QWidget *widget_17;
    QWidget *widget_16;
    QWidget *widget_15;
    QWidget *widget_14;
    QWidget *widget_13;
    QWidget *widget_12;
    QWidget *widget_11;
    QWidget *widget_10;
    QVBoxLayout *verticalLayout;
    QPlainTextEdit *contentText;
    QHBoxLayout *horizontalLayout;
    QWidget *widget_5;
    QWidget *widget;
    QWidget *widget_4;
    QWidget *widget_2;
    QWidget *widget_3;
    QWidget *widget_6;
    QWidget *widget_7;
    QWidget *widget_8;
    QWidget *widget_20;
    QPushButton *deleteAllButton;
    QPushButton *SaveButton;
    QWidget *widget_21;
    QWidget *widget_9;

    void setupUi(QDialog *TextEditor)
    {
        if (TextEditor->objectName().isEmpty())
            TextEditor->setObjectName("TextEditor");
        TextEditor->resize(1036, 572);
        verticalLayout_2 = new QVBoxLayout(TextEditor);
        verticalLayout_2->setObjectName("verticalLayout_2");
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        pushButton_2 = new QPushButton(TextEditor);
        pushButton_2->setObjectName("pushButton_2");
        QIcon icon(QIcon::fromTheme(QIcon::ThemeIcon::FormatTextBold));
        pushButton_2->setIcon(icon);

        horizontalLayout_2->addWidget(pushButton_2);

        pushButton_3 = new QPushButton(TextEditor);
        pushButton_3->setObjectName("pushButton_3");
        QIcon icon1(QIcon::fromTheme(QIcon::ThemeIcon::FormatTextItalic));
        pushButton_3->setIcon(icon1);

        horizontalLayout_2->addWidget(pushButton_3);

        pushButton_4 = new QPushButton(TextEditor);
        pushButton_4->setObjectName("pushButton_4");
        QIcon icon2(QIcon::fromTheme(QIcon::ThemeIcon::FormatTextUnderline));
        pushButton_4->setIcon(icon2);

        horizontalLayout_2->addWidget(pushButton_4);

        pushButton_5 = new QPushButton(TextEditor);
        pushButton_5->setObjectName("pushButton_5");
        QIcon icon3(QIcon::fromTheme(QIcon::ThemeIcon::FormatJustifyLeft));
        pushButton_5->setIcon(icon3);

        horizontalLayout_2->addWidget(pushButton_5);

        pushButton_6 = new QPushButton(TextEditor);
        pushButton_6->setObjectName("pushButton_6");
        QIcon icon4(QIcon::fromTheme(QIcon::ThemeIcon::FormatJustifyCenter));
        pushButton_6->setIcon(icon4);

        horizontalLayout_2->addWidget(pushButton_6);

        pushButton = new QPushButton(TextEditor);
        pushButton->setObjectName("pushButton");
        QIcon icon5(QIcon::fromTheme(QIcon::ThemeIcon::FormatJustifyRight));
        pushButton->setIcon(icon5);

        horizontalLayout_2->addWidget(pushButton);

        widget_19 = new QWidget(TextEditor);
        widget_19->setObjectName("widget_19");

        horizontalLayout_2->addWidget(widget_19);

        widget_18 = new QWidget(TextEditor);
        widget_18->setObjectName("widget_18");

        horizontalLayout_2->addWidget(widget_18);

        widget_17 = new QWidget(TextEditor);
        widget_17->setObjectName("widget_17");

        horizontalLayout_2->addWidget(widget_17);

        widget_16 = new QWidget(TextEditor);
        widget_16->setObjectName("widget_16");

        horizontalLayout_2->addWidget(widget_16);

        widget_15 = new QWidget(TextEditor);
        widget_15->setObjectName("widget_15");

        horizontalLayout_2->addWidget(widget_15);

        widget_14 = new QWidget(TextEditor);
        widget_14->setObjectName("widget_14");

        horizontalLayout_2->addWidget(widget_14);

        widget_13 = new QWidget(TextEditor);
        widget_13->setObjectName("widget_13");

        horizontalLayout_2->addWidget(widget_13);

        widget_12 = new QWidget(TextEditor);
        widget_12->setObjectName("widget_12");

        horizontalLayout_2->addWidget(widget_12);

        widget_11 = new QWidget(TextEditor);
        widget_11->setObjectName("widget_11");

        horizontalLayout_2->addWidget(widget_11);

        widget_10 = new QWidget(TextEditor);
        widget_10->setObjectName("widget_10");

        horizontalLayout_2->addWidget(widget_10);


        verticalLayout_2->addLayout(horizontalLayout_2);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        contentText = new QPlainTextEdit(TextEditor);
        contentText->setObjectName("contentText");

        verticalLayout->addWidget(contentText);


        verticalLayout_2->addLayout(verticalLayout);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        widget_5 = new QWidget(TextEditor);
        widget_5->setObjectName("widget_5");

        horizontalLayout->addWidget(widget_5);

        widget = new QWidget(TextEditor);
        widget->setObjectName("widget");

        horizontalLayout->addWidget(widget);

        widget_4 = new QWidget(TextEditor);
        widget_4->setObjectName("widget_4");

        horizontalLayout->addWidget(widget_4);

        widget_2 = new QWidget(TextEditor);
        widget_2->setObjectName("widget_2");

        horizontalLayout->addWidget(widget_2);

        widget_3 = new QWidget(TextEditor);
        widget_3->setObjectName("widget_3");

        horizontalLayout->addWidget(widget_3);

        widget_6 = new QWidget(TextEditor);
        widget_6->setObjectName("widget_6");

        horizontalLayout->addWidget(widget_6);

        widget_7 = new QWidget(TextEditor);
        widget_7->setObjectName("widget_7");

        horizontalLayout->addWidget(widget_7);

        widget_8 = new QWidget(TextEditor);
        widget_8->setObjectName("widget_8");

        horizontalLayout->addWidget(widget_8);

        widget_20 = new QWidget(TextEditor);
        widget_20->setObjectName("widget_20");

        horizontalLayout->addWidget(widget_20);

        deleteAllButton = new QPushButton(TextEditor);
        deleteAllButton->setObjectName("deleteAllButton");
        QIcon icon6(QIcon::fromTheme(QIcon::ThemeIcon::EditDelete));
        deleteAllButton->setIcon(icon6);

        horizontalLayout->addWidget(deleteAllButton);

        SaveButton = new QPushButton(TextEditor);
        SaveButton->setObjectName("SaveButton");
        QIcon icon7(QIcon::fromTheme(QIcon::ThemeIcon::DocumentSave));
        SaveButton->setIcon(icon7);

        horizontalLayout->addWidget(SaveButton);

        widget_21 = new QWidget(TextEditor);
        widget_21->setObjectName("widget_21");

        horizontalLayout->addWidget(widget_21);

        widget_9 = new QWidget(TextEditor);
        widget_9->setObjectName("widget_9");

        horizontalLayout->addWidget(widget_9);


        verticalLayout_2->addLayout(horizontalLayout);


        retranslateUi(TextEditor);

        QMetaObject::connectSlotsByName(TextEditor);
    } // setupUi

    void retranslateUi(QDialog *TextEditor)
    {
        TextEditor->setWindowTitle(QCoreApplication::translate("TextEditor", "Dialog", nullptr));
        pushButton_2->setText(QString());
        pushButton_3->setText(QString());
        pushButton_4->setText(QString());
        pushButton_5->setText(QString());
        pushButton_6->setText(QString());
        pushButton->setText(QString());
        deleteAllButton->setText(QString());
        SaveButton->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class TextEditor: public Ui_TextEditor {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TEXTEDITOR_H
