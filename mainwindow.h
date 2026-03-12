#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <vector>
#include <string>
#include <QListWidgetItem>
#include <QLineEdit>
#include "originfile.h"
#include "HistoryNode.h"
#include <QInputDialog>
#include <QLabel>

using std::string;
using std::vector;

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
private:
    OriginFile* clipboard = nullptr;
    vector<OriginFile*> favorites;
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    OriginFile* root = new OriginFile("", true, nullptr);
    OriginFile* recycleBin = new OriginFile("Recycle", true, nullptr);
    OriginFile* currentDirectory;
    bool createDir(string dirName);
    bool createFile(string fileName, string fileContent);
    bool removeChild(OriginFile* childToRemove);
    bool restore(OriginFile* childToRestore);
    bool permanentlyDelete(OriginFile* childToDelete);
    bool enterDirectory(string dirName);
    bool goBack();
    bool goForward();
    bool goToFather();
    HistoryNode* currentHistoryNode = new HistoryNode(root);
    void refreshWindow();
    void refreshFavorite();
    void removeFavorite(OriginFile* file);
    bool copy(OriginFile* clipboard);
    void paste();
    OriginFile* findFileInCurrentDir(string fileName);
    HistoryNode* addHistoryNode(OriginFile* node);

private slots:
    void on_backButton_clicked();

    void on_ForwardButton_clicked();

    void on_listWidget_itemDoubleClicked(QListWidgetItem *item);

    void on_createFileButton_clicked();

    void on_createDirButton_clicked();

    void on_iconlistButton_clicked();

    void on_listModeButton_clicked();

    void on_bigiconButton_clicked();

    void on_goToFatherButton_2_clicked();


    void on_listWidget_itemClicked(QListWidgetItem *item);

    void on_listWidget_customContextMenuRequested(const QPoint &pos);

    void on_recycleButton_clicked();

    void on_goToHome_clicked();

    void on_favoriteList_itemClicked(QListWidgetItem *item);

    void on_favoriteList_customContextMenuRequested(const QPoint &pos);

private:
    Ui::MainWindow *ui;


};
#endif // MAINWINDOW_H
