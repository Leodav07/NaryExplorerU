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
#include <QDragEnterEvent>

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
    void pasteAuxiliar(OriginFile* nodeSource, OriginFile* destination);
    OriginFile* findFileInCurrentDir(string fileName);
    HistoryNode* addHistoryNode(OriginFile* node);
    bool isCutting;
    bool isChild(OriginFile* destination, OriginFile* dragged);
    bool removeChildCut(OriginFile* childToRemove);
    bool execMovement(OriginFile* fileToMove, OriginFile*folderDestination);
    vector<OriginFile*> searchFileTree(OriginFile* startNode, string targetName);
    bool eventFilter(QObject *obj, QEvent *event);
    void displaySearchResults(const std::vector<OriginFile*>& results);
    bool isValidName(QString newName, OriginFile* parent);
    string verifyName(string fileName, OriginFile* parent);
    OriginFile* findByPath(string path);
    bool isInRecycleBin(OriginFile* file);
    bool isValidFileName(const QString &name);
private slots:
    void on_backButton_clicked();

    void on_ForwardButton_clicked();

    void on_listWidget_itemDoubleClicked(QListWidgetItem *item);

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

    void on_actionpaste_triggered();

    void on_actioncopy_triggered();

    void on_actioncut_triggered();


    void on_searchButton_clicked();

private:
    Ui::MainWindow *ui;


};
#endif // MAINWINDOW_H
