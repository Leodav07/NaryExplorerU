/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_6;
    QVBoxLayout *verticalLayout;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *goToHome;
    QPushButton *goToFatherButton_2;
    QPushButton *backButton;
    QPushButton *ForwardButton;
    QLineEdit *pathLineTool;
    QPushButton *goButton_2;
    QHBoxLayout *horizontalLayout_5;
    QWidget *widget_13;
    QWidget *widget_14;
    QWidget *widget_15;
    QWidget *widget_16;
    QWidget *widget_17;
    QWidget *widget_18;
    QPushButton *listModeButton;
    QPushButton *iconlistButton;
    QPushButton *bigiconButton;
    QWidget *widget_19;
    QWidget *widget_20;
    QWidget *widget_21;
    QWidget *widget_22;
    QWidget *widget_23;
    QWidget *widget_24;
    QHBoxLayout *horizontalLayout_6;
    QVBoxLayout *verticalLayout_2;
    QLabel *labelFav;
    QListWidget *favoriteList;
    QPushButton *recycleButton;
    QListWidget *listWidget;
    QVBoxLayout *verticalLayout_5;
    QLabel *iconlabel;
    QPlainTextEdit *plainTextEdit_2;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1169, 725);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout_6 = new QVBoxLayout(centralwidget);
        verticalLayout_6->setObjectName("verticalLayout_6");
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName("verticalLayout_3");
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        goToHome = new QPushButton(centralwidget);
        goToHome->setObjectName("goToHome");
        QIcon icon(QIcon::fromTheme(QIcon::ThemeIcon::GoHome));
        goToHome->setIcon(icon);

        horizontalLayout_2->addWidget(goToHome);

        goToFatherButton_2 = new QPushButton(centralwidget);
        goToFatherButton_2->setObjectName("goToFatherButton_2");
        QIcon icon1(QIcon::fromTheme(QIcon::ThemeIcon::GoUp));
        goToFatherButton_2->setIcon(icon1);

        horizontalLayout_2->addWidget(goToFatherButton_2);

        backButton = new QPushButton(centralwidget);
        backButton->setObjectName("backButton");
        QIcon icon2(QIcon::fromTheme(QIcon::ThemeIcon::GoPrevious));
        backButton->setIcon(icon2);

        horizontalLayout_2->addWidget(backButton);

        ForwardButton = new QPushButton(centralwidget);
        ForwardButton->setObjectName("ForwardButton");
        QIcon icon3(QIcon::fromTheme(QIcon::ThemeIcon::GoNext));
        ForwardButton->setIcon(icon3);

        horizontalLayout_2->addWidget(ForwardButton);

        pathLineTool = new QLineEdit(centralwidget);
        pathLineTool->setObjectName("pathLineTool");

        horizontalLayout_2->addWidget(pathLineTool);

        goButton_2 = new QPushButton(centralwidget);
        goButton_2->setObjectName("goButton_2");
        QIcon icon4(QIcon::fromTheme(QIcon::ThemeIcon::MailSend));
        goButton_2->setIcon(icon4);

        horizontalLayout_2->addWidget(goButton_2);


        verticalLayout_3->addLayout(horizontalLayout_2);


        verticalLayout->addLayout(verticalLayout_3);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        widget_13 = new QWidget(centralwidget);
        widget_13->setObjectName("widget_13");

        horizontalLayout_5->addWidget(widget_13);

        widget_14 = new QWidget(centralwidget);
        widget_14->setObjectName("widget_14");

        horizontalLayout_5->addWidget(widget_14);

        widget_15 = new QWidget(centralwidget);
        widget_15->setObjectName("widget_15");

        horizontalLayout_5->addWidget(widget_15);

        widget_16 = new QWidget(centralwidget);
        widget_16->setObjectName("widget_16");

        horizontalLayout_5->addWidget(widget_16);

        widget_17 = new QWidget(centralwidget);
        widget_17->setObjectName("widget_17");

        horizontalLayout_5->addWidget(widget_17);

        widget_18 = new QWidget(centralwidget);
        widget_18->setObjectName("widget_18");

        horizontalLayout_5->addWidget(widget_18);

        listModeButton = new QPushButton(centralwidget);
        listModeButton->setObjectName("listModeButton");
        QIcon icon5(QIcon::fromTheme(QIcon::ThemeIcon::FormatJustifyCenter));
        listModeButton->setIcon(icon5);

        horizontalLayout_5->addWidget(listModeButton);

        iconlistButton = new QPushButton(centralwidget);
        iconlistButton->setObjectName("iconlistButton");
        QIcon icon6(QIcon::fromTheme(QIcon::ThemeIcon::EditSelectAll));
        iconlistButton->setIcon(icon6);

        horizontalLayout_5->addWidget(iconlistButton);

        bigiconButton = new QPushButton(centralwidget);
        bigiconButton->setObjectName("bigiconButton");
        QIcon icon7(QIcon::fromTheme(QIcon::ThemeIcon::MediaPlaybackStop));
        bigiconButton->setIcon(icon7);

        horizontalLayout_5->addWidget(bigiconButton);

        widget_19 = new QWidget(centralwidget);
        widget_19->setObjectName("widget_19");

        horizontalLayout_5->addWidget(widget_19);

        widget_20 = new QWidget(centralwidget);
        widget_20->setObjectName("widget_20");

        horizontalLayout_5->addWidget(widget_20);

        widget_21 = new QWidget(centralwidget);
        widget_21->setObjectName("widget_21");

        horizontalLayout_5->addWidget(widget_21);

        widget_22 = new QWidget(centralwidget);
        widget_22->setObjectName("widget_22");

        horizontalLayout_5->addWidget(widget_22);

        widget_23 = new QWidget(centralwidget);
        widget_23->setObjectName("widget_23");

        horizontalLayout_5->addWidget(widget_23);

        widget_24 = new QWidget(centralwidget);
        widget_24->setObjectName("widget_24");

        horizontalLayout_5->addWidget(widget_24);


        verticalLayout->addLayout(horizontalLayout_5);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName("verticalLayout_2");
        labelFav = new QLabel(centralwidget);
        labelFav->setObjectName("labelFav");
        QFont font;
        font.setFamilies({QString::fromUtf8("Microsoft PhagsPa")});
        font.setPointSize(16);
        font.setBold(true);
        labelFav->setFont(font);
        labelFav->setTextFormat(Qt::TextFormat::AutoText);
        labelFav->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_2->addWidget(labelFav);

        favoriteList = new QListWidget(centralwidget);
        favoriteList->setObjectName("favoriteList");

        verticalLayout_2->addWidget(favoriteList);

        recycleButton = new QPushButton(centralwidget);
        recycleButton->setObjectName("recycleButton");

        verticalLayout_2->addWidget(recycleButton);


        horizontalLayout_6->addLayout(verticalLayout_2);

        listWidget = new QListWidget(centralwidget);
        listWidget->setObjectName("listWidget");
        listWidget->setEnabled(true);
        listWidget->setMinimumSize(QSize(0, 0));
        listWidget->setSizeIncrement(QSize(0, 0));
        listWidget->setBaseSize(QSize(0, 0));
        listWidget->setAutoFillBackground(false);
        listWidget->setFrameShape(QFrame::Shape::VLine);
        listWidget->setProperty("showDropIndicator", QVariant(true));
        listWidget->setResizeMode(QListView::ResizeMode::Fixed);
        listWidget->setLayoutMode(QListView::LayoutMode::SinglePass);
        listWidget->setSpacing(0);
        listWidget->setGridSize(QSize(0, 0));

        horizontalLayout_6->addWidget(listWidget);

        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setObjectName("verticalLayout_5");
        iconlabel = new QLabel(centralwidget);
        iconlabel->setObjectName("iconlabel");
        iconlabel->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_5->addWidget(iconlabel);

        plainTextEdit_2 = new QPlainTextEdit(centralwidget);
        plainTextEdit_2->setObjectName("plainTextEdit_2");

        verticalLayout_5->addWidget(plainTextEdit_2);

        verticalLayout_5->setStretch(0, 1);
        verticalLayout_5->setStretch(1, 2);

        horizontalLayout_6->addLayout(verticalLayout_5);

        horizontalLayout_6->setStretch(0, 2);
        horizontalLayout_6->setStretch(1, 5);
        horizontalLayout_6->setStretch(2, 3);

        verticalLayout->addLayout(horizontalLayout_6);


        verticalLayout_6->addLayout(verticalLayout);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        listWidget->setCurrentRow(-1);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        goToHome->setText(QString());
        goToFatherButton_2->setText(QString());
        backButton->setText(QString());
        ForwardButton->setText(QString());
        goButton_2->setText(QString());
        listModeButton->setText(QString());
        iconlistButton->setText(QString());
        bigiconButton->setText(QString());
        labelFav->setText(QCoreApplication::translate("MainWindow", "Favorites", nullptr));
        recycleButton->setText(QCoreApplication::translate("MainWindow", "Recycle Bin", nullptr));
        iconlabel->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
