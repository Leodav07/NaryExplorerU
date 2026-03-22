#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "texteditor.h"
#include <QDebug>
#include <QMenu>
#include <QPixmap>
#include <QDropEvent>
#include <QMimeData>
#include <queue>
#include <QMessageBox>
#include <sstream>
#include <QRegularExpression>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    std::ifstream archive("narysystem.dat", std::ios::binary);
    if (archive.is_open()) {

        root->deserialize(archive);
        recycleBin->deserialize(archive);
        size_t favCount = 0;
        if (archive.read(reinterpret_cast<char*>(&favCount), sizeof(favCount))) {
            for (size_t i = 0; i < favCount; ++i) {
                size_t pathSize;
                archive.read(reinterpret_cast<char*>(&pathSize), sizeof(pathSize));
                string path(pathSize, ' ');
                archive.read(&path[0], pathSize);

                OriginFile* found = findByPath(path);
                if (found) {
                    favorites.push_back(found);
                }
            }
        }
        refreshFavorite();
        archive.close();
    }
    ui->listWidget->installEventFilter(this);
    ui->listWidget->setSpacing(0);
    ui->listWidget->setGridSize(QSize());
    ui->listWidget->setViewMode(QListView::ListMode);
    ui->listWidget->setFlow(QListView::TopToBottom);
    ui->listWidget->setMovement(QListView::Static);
    ui->listWidget->setDragDropMode(QAbstractItemView::DragDrop);
    ui->listWidget->setIconSize(QSize(24, 24));
    ui->listWidget->setDragDropMode(QAbstractItemView::DragDrop);
    ui->listWidget->setDefaultDropAction(Qt::MoveAction);
    ui->listWidget->setDragDropOverwriteMode(false);
    ui->listWidget->setAcceptDrops(true);
    ui->listWidget->setDragEnabled(true);
    ui->listWidget->setDropIndicatorShown(false);
    ui->listWidget->addAction(ui->actioncopy);
    ui->listWidget->addAction(ui->actionpaste);
    ui->listWidget->addAction(ui->actioncut);
    ui->listWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->favoriteList->setContextMenuPolicy(Qt::CustomContextMenu);

    currentDirectory = root;
    refreshWindow();



    isCutting = false;

}

MainWindow::~MainWindow()
{
    std::ofstream archive("narysystem.dat", std::ios::binary);

    if (archive.is_open()) {
        root->serialize(archive);
        recycleBin->serialize(archive);

        size_t favCount = favorites.size();
        archive.write(reinterpret_cast<const char*>(&favCount), sizeof(favCount));

        for (OriginFile* fav : favorites) {
            string path = fav->getPath();
            size_t pathSize = path.size();
            archive.write(reinterpret_cast<const char*>(&pathSize), sizeof(pathSize));
            archive.write(path.c_str(), pathSize);
        }
        archive.close();
    }
    delete ui;
}

bool MainWindow::isInRecycleBin(OriginFile* file) {
    OriginFile* temp = file;
    while (temp != nullptr) {
        if (temp == recycleBin) {
            return true;
        }
        temp = temp->getParent();
    }
    return false;
}

OriginFile* MainWindow::findByPath(string path) {
    std::stringstream ss(path);
    string segment;
    OriginFile* current = root;

    std::getline(ss, segment, '/');

    while (std::getline(ss, segment, '/')) {
        if (segment.empty()) continue;

        bool foundChild = false;
        for (OriginFile* child : current->getChildren()) {
            if (child->getName() == segment) {
                current = child;
                foundChild = true;
                break;
            }
        }

        if (!foundChild) return nullptr;
    }

    return current;
}

void MainWindow::refreshWindow() {

    if(currentDirectory == nullptr) {
        currentDirectory = root;

    }

    ui->listWidget->clear();

    for (OriginFile* of : currentDirectory->getChildren()) {
        QListWidgetItem* item = new QListWidgetItem(QString::fromStdString(of->getName()));

        QIcon icon;
        if (of->getIsDirectory()) {
            icon = QIcon(":/icons/images/folder.png");
        } else {
            icon = QIcon(":/icons/images/file.png");
        }

        item->setIcon(icon);

        ui->listWidget->addItem(item);
    }

    string pathLine = "";
    OriginFile* tmp = currentDirectory;
    while(tmp->getParent() != nullptr){
        pathLine = "/" + tmp->getName() + pathLine;
        tmp = tmp->getParent();
    }
    pathLine = "C:/" + pathLine;
    ui->pathLineTool->setText(QString::fromStdString(pathLine));

    QString iconPath;

    if (currentDirectory == root) {
        iconPath = ":/icons/images/home.png";
    } else if (currentDirectory == recycleBin) {
        iconPath = ":/icons/images/recycle-bin.png";
    } else if (currentDirectory->getIsDirectory()) {
        iconPath = ":/icons/images/folder.png";
    } else {
        iconPath = ":/icons/images/file.png";
    }

    ui->iconlabel->setPixmap(QPixmap(iconPath).scaled(200, 200, Qt::KeepAspectRatio));

}


void MainWindow::refreshFavorite(){
     ui->favoriteList->clear();

    for (OriginFile* of : favorites) {
         if (isInRecycleBin(of)) {
             continue;
         }

        QListWidgetItem* item = new QListWidgetItem(QString::fromStdString(of->getName()));

        QIcon icon;
        icon = QIcon(":/icons/images/folder.png");

        QVariant data = QVariant::fromValue(of);
        item->setData(Qt::UserRole, data);

        item->setIcon(icon);

        ui->favoriteList->addItem(item);
    }

}

bool MainWindow::createDir(string dirName){
    int n = 0;
    string newName = dirName;

    while(currentDirectory->searchFileDir(newName) != nullptr){
        n = n + 1;
        newName = dirName + " (" + std::to_string(n) + ")";
    }


    OriginFile* newDir = new OriginFile(newName, true, currentDirectory);
    currentDirectory->addChild(newDir);

    return true;

}

bool MainWindow::enterDirectory(string dirName){
    OriginFile* dirToEnter = currentDirectory->searchFileDir(dirName);
    if(dirToEnter != nullptr && dirToEnter->getIsDirectory() == true) {
        currentDirectory = dirToEnter;
        HistoryNode* newDir = new HistoryNode(currentDirectory);
        this->currentHistoryNode->next = newDir;
        newDir->prev = currentHistoryNode;
        currentHistoryNode = newDir;
        return true;
    }
    return false;
}

bool MainWindow::goBack(){
    if(currentHistoryNode->prev == nullptr) return false;
    HistoryNode* tmp = currentHistoryNode;
    currentHistoryNode = tmp->prev;
    currentDirectory = currentHistoryNode->value;
    return true;
}

bool MainWindow::goForward(){
    if(currentHistoryNode->next == nullptr) return false;
    HistoryNode* tmp = currentHistoryNode;
    currentHistoryNode = tmp->next;
    currentDirectory = currentHistoryNode->value;
    return true;
}

bool MainWindow::goToFather(){
    if(currentDirectory->getParent() == nullptr) return false;
    currentDirectory = currentDirectory->getParent();
    HistoryNode* fatherDir = new HistoryNode(currentDirectory);
    currentHistoryNode->next = fatherDir;
    fatherDir->prev = currentHistoryNode;
    currentHistoryNode = fatherDir;


    return true;
}

bool MainWindow::createFile(string fileName, string fileContent){

    int n = 0;
    string newName = fileName;
    newName = fileName + ".txt";
    while(currentDirectory->searchFileDir(newName) != nullptr){
        n = n + 1;
        newName = fileName + " (" + std::to_string(n) + ").txt";
    }


        OriginFile* newFile = new OriginFile(newName, false, currentDirectory);
        newFile->setContent(fileContent);
        currentDirectory->addChild(newFile);
   return true;

}

bool MainWindow::isValidFileName(const QString &name) {
    if (name.trimmed().isEmpty()) {
        QMessageBox::warning(this, "Error", "The name can't be empty or contain only spaces.");
        return false;
    }

    if (name == "." || name == "..") {
        QMessageBox::warning(this, "Error", "The name '.' and '..' are invalid.");
        return false;
    }

    if (name.toLower().endsWith(".txt")) {
        QMessageBox::warning(this, "Error", "Do not include '.txt' in the name.");
        return false;
    }

    QRegularExpression re("[\\\\/:*?\"<>|]");
    QRegularExpressionMatch match = re.match(name);

    if (match.hasMatch()) {
        QMessageBox::warning(this, "Error", "The name contains invalid characters: \\ / : * ? \" < > |");
        return false;
    }

    return true;
}

string MainWindow::verifyName(string fileName, OriginFile* parent) {
    QString fullFileName = QString::fromStdString(fileName);
    int lastDot = fullFileName.lastIndexOf('.');

    QString baseName;
    QString extension;

    if (lastDot != -1 && lastDot > 0) {
        baseName = fullFileName.left(lastDot);
        extension = fullFileName.mid(lastDot);
    } else {
        baseName = fullFileName;
        extension = "";
    }

    int n = 0;
    QString finalName = fullFileName;

    while (parent->searchFileDir(finalName.toStdString()) != nullptr) {
        n++;
        finalName = baseName + " (" + QString::number(n) + ")" + extension;
    }

    return finalName.toStdString();
}

bool MainWindow::removeChild(OriginFile* childToRemove){
    if(childToRemove == nullptr) return false;
    OriginFile* actualParent = childToRemove->getParent();
    if(actualParent == nullptr) return false;

    int cont = 0;
    for(OriginFile* of : actualParent->getChildren()){
        if(of == childToRemove){
            break;
        }
        cont++;
    }
    if(cont < actualParent->getChildren().size()){

    childToRemove->setOldParent(actualParent);
    childToRemove->setParent(recycleBin);
    recycleBin->addChild(childToRemove);

    actualParent->getChildren().erase(actualParent->getChildren().begin() + cont);
    refreshWindow();
    refreshFavorite();
    return true;
    }else{
        return false;
    }
}

bool MainWindow::removeChildCut(OriginFile* childToRemove){
    if(childToRemove == nullptr) return false;
    OriginFile* actualParent = childToRemove->getParent();
    if(actualParent == nullptr) return false;

    int cont = 0;
    for(OriginFile* of : actualParent->getChildren()){
        if(of == childToRemove){
            break;
        }
        cont++;
    }
    if(cont < actualParent->getChildren().size()){

        childToRemove->setOldParent(actualParent);

        actualParent->getChildren().erase(actualParent->getChildren().begin() + cont);
        refreshWindow();
        refreshFavorite();
        return true;
    }else{
        return false;
    }
}

bool MainWindow::restore(OriginFile* childToRestore) {
    if (childToRestore == nullptr) return false;

    OriginFile* destination = childToRestore->getOldParent();

    if (destination == nullptr) {
        string pathBusqueda = childToRestore->getOldParentPath();

        vector<OriginFile*> resultados = searchFileTree(root, pathBusqueda);

        if (!resultados.empty()) {
            for(OriginFile* res : resultados) {
                if(res->getPath() == pathBusqueda) {
                    destination = res;
                    break;
                }
            }
        }
    }

    if (destination == nullptr) {
        destination = root;
    }

    int cont = 0;
    bool found = false;
    for(OriginFile* of : recycleBin->getChildren()){
        if(of == childToRestore){
            found = true;
            break;
        }
        cont++;
    }

    if(found){
        string safeName = verifyName(childToRestore->getName(), destination);
        childToRestore->setName(safeName);
        childToRestore->setParent(destination);
        childToRestore->setOldParent(nullptr);
        destination->addChild(childToRestore);
        recycleBin->getChildren().erase(recycleBin->getChildren().begin() + cont);

        refreshWindow();
        refreshFavorite();
        return true;
    }

    return false;
}

bool MainWindow::permanentlyDelete(OriginFile* childToDelete) {
    if (childToDelete == nullptr) return false;

    removeFavorite(childToDelete);

    int cont = 0;
    bool found = false;
    for (OriginFile* of : recycleBin->getChildren()) {
        if (of == childToDelete) {
            found = true;
            break;
        }
        cont++;
    }

    if (found) {
        HistoryNode* nodeToClean = currentHistoryNode;
        while (nodeToClean != nullptr && nodeToClean->prev != nullptr) {
            nodeToClean = nodeToClean->prev;
        }

        while (nodeToClean != nullptr) {
            HistoryNode* nextNode = nodeToClean->next;

            bool pointsToDeletedContent = false;
            OriginFile* temp = nodeToClean->value;
            while (temp != nullptr) {
                if (temp == childToDelete) {
                    pointsToDeletedContent = true;
                    break;
                }
                temp = temp->getParent();
            }

            if (pointsToDeletedContent) {
                if (nodeToClean == currentHistoryNode) {
                    if (nodeToClean->prev != nullptr) currentHistoryNode = nodeToClean->prev;
                    else currentHistoryNode = nodeToClean->next;
                }

                if (nodeToClean->prev != nullptr) nodeToClean->prev->next = nodeToClean->next;
                if (nodeToClean->next != nullptr) nodeToClean->next->prev = nodeToClean->prev;

                delete nodeToClean;
            }
            nodeToClean = nextNode;
        }

        recycleBin->getChildren().erase(recycleBin->getChildren().begin() + cont);
        delete childToDelete;

        if (currentHistoryNode == nullptr) {
            currentHistoryNode = new HistoryNode(root);
        }

        currentDirectory = currentHistoryNode->value;
        refreshWindow();
        return true;
    }
    return false;
}
void MainWindow::on_backButton_clicked()
{
    if(goBack()){
        refreshWindow();
    }
    return;
}


void MainWindow::on_ForwardButton_clicked()
{
    if(goForward()){
        refreshWindow();
    }
    return;
}


void MainWindow::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    QVariant data = item->data(Qt::UserRole);

    if (data.isValid()) {
        OriginFile* seleccionado = data.value<OriginFile*>();
        if (seleccionado) {
            OriginFile* padre = seleccionado->getParent();
            if (padre) {
                currentDirectory = padre;
                refreshWindow();
                QList<QListWidgetItem*> itemsFound = ui->listWidget->findItems(
                    QString::fromStdString(seleccionado->getName()),
                    Qt::MatchExactly
                    );

                if (!itemsFound.isEmpty()) {
                    QListWidgetItem* target = itemsFound.first();
                    target->setSelected(true);
                    ui->listWidget->scrollToItem(target);
                    ui->listWidget->setCurrentItem(target);
                }
                return;
            }
        }
    }

    string name = item->text().toStdString();

    if(enterDirectory(name)){
        refreshWindow();
    } else {
        OriginFile* file = currentDirectory->searchFileDir(name);
        if(file != nullptr && !file->getIsDirectory()){
            TextEditor editor(this);
            editor.setText(QString::fromStdString(file->getContent()));

            if (editor.exec() == QDialog::Accepted) {
                file->setContent(editor.getText());
            }
        }
    }
}





void MainWindow::on_iconlistButton_clicked()
{
    ui->listWidget->setViewMode(QListView::IconMode);
    ui->listWidget->setFlow(QListView::LeftToRight);
    ui->listWidget->setIconSize(QSize(72, 72));
    ui->listWidget->setResizeMode(QListView::Adjust);
    ui->listWidget->setWordWrap(true);
}


void MainWindow::on_listModeButton_clicked()
{
    ui->listWidget->setViewMode(QListView::ListMode);
    ui->listWidget->setFlow(QListView::TopToBottom);
    ui->listWidget->setMovement(QListView::Static);

    ui->listWidget->setResizeMode(QListView::Adjust);
    ui->listWidget->setGridSize(QSize());

    ui->listWidget->setUniformItemSizes(true);

    ui->listWidget->setIconSize(QSize(24, 24));
    ui->listWidget->setSpacing(0);
    ui->listWidget->setWrapping(false);
    ui->listWidget->setWordWrap(false);

    ui->listWidget->doItemsLayout();

}


void MainWindow::on_bigiconButton_clicked()
{
    ui->listWidget->setViewMode(QListView::IconMode);
    ui->listWidget->setFlow(QListView::LeftToRight);
    ui->listWidget->setWrapping(true);
    ui->listWidget->setResizeMode(QListView::Adjust);
    ui->listWidget->setIconSize(QSize(128, 128));
    ui->listWidget->setSpacing(10);
}


void MainWindow::on_goToFatherButton_2_clicked()
{
    if(goToFather()){
        refreshWindow();
    }
    return;
}




void MainWindow::on_listWidget_itemClicked(QListWidgetItem *item)
{
     QVariant data = item->data(Qt::UserRole);
     OriginFile* selected = nullptr;
    if (data.isValid()) {
        selected = data.value<OriginFile*>();
    }else{
        string fileName = item->text().toStdString();
        selected = findFileInCurrentDir(fileName);
    }
    QString iconPath;

    if (selected == nullptr) {
        if (currentDirectory == root) iconPath = ":/icons/images/home.png";
        else if (currentDirectory == recycleBin) iconPath = ":/icons/images/recycle-bin.png";
        else iconPath = ":/icons/images/folder.png";

        ui->plainTextEdit_2->setPlainText("No file selected.");
    }
    else {
        if (selected == root) iconPath = ":/icons/images/home.png";
        else if (selected == recycleBin) iconPath = ":/icons/images/recycle-bin.png";
        else if (selected->getIsDirectory()) iconPath = ":/icons/images/folder.png";
        else iconPath = ":/icons/images/file.png";

        QString info = "Name: " + QString::fromStdString(selected->getName()) + "<br>";
        info += "Type: " + QString(selected->getIsDirectory() ? "Directory" : "File") + "<br>";

        double bytes = static_cast<double>(selected->getSize());
        static const char* units[] = {"B", "KB", "MB", "GB", "TB"};
        int i = 0;

        while (bytes >= 1024 && i < 4) {
            bytes /= 1024.0;
            i++;
        }
        QString sizeStr = (i == 0) ? QString::number(bytes, 'f', 0) + " " + units[i]: QString::number(bytes, 'f', 2) + " " + units[i];

        info += "Size: " + sizeStr + "\n";

        if (selected->getIsDirectory()) {
            info += "Items: " + QString::number(selected->getChildren().size()) + " elements<br>";
        }

        info += "Created: " + selected->getDateTime() + "<br>";
        if (!selected->getIsDirectory()) {
            info += "Modified: " + selected->getModDateTime() + "<br>";
        }

        info += "Path: " + selected->getPath() + "<br>";

       ui->plainTextEdit_2->setPlainText(info.replace("<br>", "\n"));

    }

    if (!iconPath.isEmpty()) {
        ui->iconlabel->setPixmap(QPixmap(iconPath).scaled(200, 200, Qt::KeepAspectRatio));
    }
}

void MainWindow::on_listWidget_customContextMenuRequested(const QPoint &pos)
{
    QListWidgetItem *clickedItem = ui->listWidget->itemAt(pos);
    QMenu contextMenu(this);

    QAction *actionCreate = new QAction("Create File", this);
    QAction *actionCreateDir = new QAction("New Directory", this);
    QAction *actionCopy = new QAction("Copy", this);
    QAction *actionPaste = new QAction("Paste", this);
    QAction *actionDelete = new QAction("Delete", this);
    QAction *actionRestore = new QAction("Restore", this);
    QAction *actionDeletePerm = new QAction("Delete Permanently", this);
    QAction *actionFavorite = new QAction("Add to Favorites", this);
    QAction *actionRename = new QAction("Rename ", this);



    if(clickedItem == nullptr){
        if(currentDirectory != recycleBin){
        actionCreate->setEnabled(true);
        actionCreateDir->setEnabled(true);
        actionCopy->setEnabled(false);
        this->clipboard!=nullptr ? actionPaste->setEnabled(true) : actionPaste->setEnabled(false);
        actionDelete->setEnabled(false);
        actionRestore->setEnabled(false);
        actionDeletePerm->setEnabled(false);
        actionFavorite->setEnabled(false);
        actionRename->setEnabled(false);
        }else{
            actionCreate->setEnabled(false);
            actionCreateDir->setEnabled(false);
            actionCopy->setEnabled(false);
            actionPaste->setEnabled(false);
            actionDelete->setEnabled(false);
            actionRestore->setEnabled(false);
            actionDeletePerm->setEnabled(false);
            actionFavorite->setEnabled(false);
            actionRename->setEnabled(false);

        }

    }else{
        if(currentDirectory != recycleBin){
        actionCreate->setEnabled(false);
        actionCreateDir->setEnabled(false);
        actionCopy->setEnabled(true);
        actionPaste->setEnabled(true);
        actionDelete->setEnabled(true);
        actionRestore->setEnabled(false);
        actionDeletePerm->setEnabled(false);
        actionRename->setEnabled(true);

        string fileName = clickedItem->text().toStdString();
        OriginFile* selected = findFileInCurrentDir(fileName);
        selected->getIsDirectory() ?  actionFavorite->setEnabled(true) : actionFavorite->setEnabled(false);

        }else{
            actionCreate->setEnabled(false);
            actionCreateDir->setEnabled(false);
            actionCopy->setEnabled(false);
            actionPaste->setEnabled(false);
            actionDelete->setEnabled(false);
            actionRestore->setEnabled(true);
            actionDeletePerm->setEnabled(true);
            actionFavorite->setEnabled(false);
            actionRename->setEnabled(false);

        }
    }

    contextMenu.addAction(actionCreate);
    contextMenu.addAction(actionCreateDir);
    contextMenu.addAction(actionCopy);
    contextMenu.addAction(actionPaste);
    contextMenu.addAction(actionRename);
    contextMenu.addAction(actionDelete);
    contextMenu.addAction(actionRestore);
    contextMenu.addAction(actionDeletePerm);
    contextMenu.addAction(actionFavorite);

    QAction *selectedAction = contextMenu.exec(ui->listWidget->mapToGlobal(pos));


    if(selectedAction == actionCreate){
        TextEditor editor(this);
        if (editor.exec() == QDialog::Accepted) {
            bool ok;
            QString fileName;
            bool nameIsValid = false;

            while (!nameIsValid) {
                fileName = QInputDialog::getText(this, "New File", "File name:", QLineEdit::Normal, "", &ok);

                if (!ok) break;

                if (isValidFileName(fileName)) {
                    string content = editor.getText();
                    createFile(fileName.toStdString(), content);
                    refreshWindow();
                    nameIsValid = true;
                }
            }
        }
    }

    if(selectedAction == actionCreateDir){
        bool ok;
        QString dirName;
        bool nameIsValid = false;

        while (!nameIsValid) {
            dirName = QInputDialog::getText(this, "New Directory", "Directory name:", QLineEdit::Normal, "New Directory", &ok);

            if (!ok) break;
            if (isValidFileName(dirName)) {
                createDir(dirName.toStdString());
                refreshWindow();
                nameIsValid = true;
            }
        }
    }

    if(selectedAction == actionCopy){
        string fileName = clickedItem->text().toStdString();
        OriginFile* selected = findFileInCurrentDir(fileName);
        if(selected != nullptr){
        copy(selected);
        }

    }

    if(selectedAction == actionPaste){
        paste();
    }

    if(selectedAction == actionDelete){
        string fileName = clickedItem->text().toStdString();
        OriginFile* selected = findFileInCurrentDir(fileName);
        if(selected != nullptr){
            removeChild(selected);
        }
    }

    if(selectedAction == actionRestore){
        string fileName = clickedItem->text().toStdString();
        OriginFile* selected = findFileInCurrentDir(fileName);
        if(selected != nullptr){
            restore(selected);
        }
    }

    if(selectedAction == actionDeletePerm){
        string fileName = clickedItem->text().toStdString();
        OriginFile* selected = findFileInCurrentDir(fileName);
        if(selected != nullptr){
            permanentlyDelete(selected);
        }
    }

    if(selectedAction == actionFavorite){

        if(clickedItem != nullptr){
        bool ok = false;
        string fileName = clickedItem->text().toStdString();
        OriginFile* selected = findFileInCurrentDir(fileName);
        for(OriginFile* of : favorites){
            if(of == selected){
                ok = true;
                break;
            }
        }

        if(!ok){
            favorites.push_back(selected);
            refreshFavorite();
        }

        }
    }
    if(selectedAction == actionRename){
        bool ok;
        string fileName = clickedItem->text().toStdString();
        OriginFile* selected = findFileInCurrentDir(fileName);
        QString newName = QInputDialog::getText(this, "Rename","New Name:", QLineEdit::Normal,QString::fromStdString(selected->getName()), &ok);

        if(!selected->getIsDirectory()){
        if(!newName.endsWith(".txt")){
            newName += ".txt";
        }
        }
        if (ok && !newName.isEmpty()) {
            if (newName.toStdString() == selected->getName()) {
                return;
            }

            if (isValidName(newName, currentDirectory)) {
                selected->setName(newName.toStdString());


                refreshWindow();
                refreshFavorite();
            } else {
                QMessageBox::warning(this, "Error", "The name already exists or is invalid.");
            }
        }
    }
}

void MainWindow::removeFavorite(OriginFile* file) {
    for (auto it = favorites.begin(); it != favorites.end(); ++it) {
        if (*it == file) {
            favorites.erase(it);
            refreshFavorite();
            break;
        }
    }
}

OriginFile* MainWindow::findFileInCurrentDir(string fileName){
    OriginFile* selected = nullptr;
    for(OriginFile* of : currentDirectory->getChildren()){
        if(of->getName() == fileName){
            selected = of;
            break;
        }
    }
    return selected;
}

bool MainWindow::copy(OriginFile* clipboard){
    this->clipboard = clipboard;
    this->isCutting = false;
    return true;
}

void MainWindow::paste(){
    if(clipboard == nullptr) return;
    int n = 0;
    string newName = clipboard->getName();
    string nameAuxiliar = clipboard->getName();
    if(!clipboard->getIsDirectory()){
    int pos = nameAuxiliar.rfind('.');
        nameAuxiliar = nameAuxiliar.substr(0, pos);
    }

    while(currentDirectory->searchFileDir(newName) != nullptr){
        n = n + 1;
        newName = nameAuxiliar + " (" + std::to_string(n) + (clipboard->getIsDirectory() ? ")" : ").txt");
    }

    if(!clipboard->getIsDirectory()){
    OriginFile* newCopy = new OriginFile(newName, false, currentDirectory);

    newCopy->setContent(clipboard->getContent());
    currentDirectory->addChild(newCopy);
    }else{
     OriginFile* newCopy = new OriginFile(newName, true, currentDirectory);
     currentDirectory->addChild(newCopy);
     for(OriginFile* of : clipboard->getChildren()){
         pasteAuxiliar(of, newCopy);
     }
    }

    if(isCutting){
        removeChildCut(clipboard);
        this->clipboard = nullptr;
        isCutting = false;
    }

    refreshWindow();

}

void MainWindow::pasteAuxiliar(OriginFile* nodeSource, OriginFile* destination){
    OriginFile* newSource = new OriginFile(nodeSource->getName(), nodeSource->getIsDirectory(), destination);
    destination->addChild(newSource);

    if(newSource->getIsDirectory()){
        for(OriginFile* of : nodeSource->getChildren()){
                pasteAuxiliar(of, newSource);
        }
    }else{
        newSource->setContent(nodeSource->getContent());
    }
}

void MainWindow::on_recycleButton_clicked()
{
    addHistoryNode(recycleBin);
    currentDirectory = recycleBin;
    refreshWindow();
}


void MainWindow::on_goToHome_clicked()
{
    addHistoryNode(root);
    currentDirectory = root;
    refreshWindow();
}

HistoryNode* MainWindow::addHistoryNode(OriginFile* node){
    HistoryNode* newNode = new HistoryNode(node);
    newNode->prev = currentHistoryNode;
    currentHistoryNode = newNode;
    return newNode;
}

void MainWindow::on_favoriteList_itemClicked(QListWidgetItem *item)
{
    QVariant data = item->data(Qt::UserRole);

    if (data.isValid()) {
        OriginFile* selected = data.value<OriginFile*>();

        if (selected != nullptr) {
            currentDirectory = selected;
            refreshWindow();

            on_listWidget_itemClicked(item);
        }
    }
}


void MainWindow::on_favoriteList_customContextMenuRequested(const QPoint &pos)
{
    QListWidgetItem *clickedItem = ui->favoriteList->itemAt(pos);
    QMenu contextMenu(this);

    QAction *actionRemove = new QAction("Remove from favorites", this);

    if(clickedItem != nullptr){
        actionRemove->setEnabled(true);
    }else{
        actionRemove->setEnabled(false);
    }

    contextMenu.addAction(actionRemove);

    QAction *selectedAction = contextMenu.exec(ui->favoriteList->mapToGlobal(pos));

    if(selectedAction == actionRemove){
        bool ok = false;
        string fileName = clickedItem->text().toStdString();
        OriginFile* selected = nullptr;
        for(OriginFile* of : favorites){
            if(of->getName() == fileName){
                ok = true;
                selected = of;
                break;
            }
        }

        if(ok){
            removeFavorite(selected);
            refreshFavorite();
        }
    }
}


void MainWindow::on_actionpaste_triggered()
{
    paste();
}


void MainWindow::on_actioncopy_triggered()
{
    QListWidgetItem *clickedItem = ui->listWidget->currentItem();
    string fileName = clickedItem->text().toStdString();
    OriginFile* selected = findFileInCurrentDir(fileName);
    if(selected != nullptr){
        copy(selected);
    }

}

void MainWindow::on_actioncut_triggered()
{
    QListWidgetItem *clickedItem = ui->listWidget->currentItem();
    string fileName = clickedItem->text().toStdString();
    OriginFile* selected = findFileInCurrentDir(fileName);
    if(selected != nullptr){
        copy(selected);
        isCutting = true;

    }

}


bool MainWindow::isChild(OriginFile* destination, OriginFile* dragged){
    OriginFile* tmp = destination;

    while(tmp != nullptr){
        if(tmp == dragged){
            return true;
        }
        tmp = tmp->getParent();
    }
    return false;
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event) {
    if (obj == ui->listWidget) {

        if (event->type() == QEvent::DragEnter) {
            QDragEnterEvent *dragEvent = static_cast<QDragEnterEvent*>(event);
            dragEvent->acceptProposedAction();
            return true;
        }

        if (event->type() == QEvent::DragMove) {
            QDragMoveEvent *dragEvent = static_cast<QDragMoveEvent*>(event);
            QPoint pos = dragEvent->position().toPoint();
            QListWidgetItem *targetItem = ui->listWidget->itemAt(pos);

            if (targetItem) {
                OriginFile* targetFile = findFileInCurrentDir(targetItem->text().toStdString());
                if (targetFile && targetFile->getIsDirectory() &&
                    targetItem != ui->listWidget->currentItem()) {
                    dragEvent->acceptProposedAction();
                } else {
                    dragEvent->ignore();
                }
            } else {
                dragEvent->ignore();
            }
            return true;
        }

        if (event->type() == QEvent::Drop) {
            QDropEvent *dropEvent = static_cast<QDropEvent*>(event);
            QPoint pos = dropEvent->position().toPoint();

            QListWidgetItem* itemDrag = ui->listWidget->currentItem();
            QListWidgetItem* itemDestination = ui->listWidget->itemAt(pos);

            if (!itemDrag || !itemDestination || itemDestination == itemDrag) {
                dropEvent->ignore();
                return true;
            }

            string dragName = itemDrag->text().toStdString();
            string destName = itemDestination->text().toStdString();

            if (dragName == destName) {
                dropEvent->ignore();
                return true;
            }

            OriginFile* fileToMove = findFileInCurrentDir(dragName);
            OriginFile* folderDestination = findFileInCurrentDir(destName);

            if (folderDestination && folderDestination->getIsDirectory() && fileToMove) {
                string safeName = verifyName(fileToMove->getName(), folderDestination);
                fileToMove->setName(safeName);
                if (execMovement(fileToMove, folderDestination)) {
                    dropEvent->acceptProposedAction();
                    refreshWindow();
                } else {
                    dropEvent->ignore();
                }
            } else {
                dropEvent->ignore();
            }
            return true;
        }
    }
    return QMainWindow::eventFilter(obj, event);
}


bool MainWindow::execMovement(OriginFile* fileToMove, OriginFile*folderDestination){
    if(fileToMove == nullptr || folderDestination == nullptr) return false;

    if(isChild(folderDestination, fileToMove)){
        return false;
    }

    OriginFile* actualParent = fileToMove->getParent();
    if(actualParent == nullptr) return false;

    int cont = 0;
    bool found = false;
    for(OriginFile* of : actualParent->getChildren()){
        if(of == fileToMove){
            found = true;
            break;
        }
        cont++;
    }
    if(found){
        actualParent->getChildren().erase(actualParent->getChildren().begin() + cont);

        folderDestination->addChild(fileToMove);
        fileToMove->setParent(folderDestination);
        refreshWindow();
        return true;
    }else{
        return false;
    }
}

vector<OriginFile*> MainWindow::searchFileTree(OriginFile* startNode, string targetName){
    vector<OriginFile*> results;
    std::queue<OriginFile*> cola;

    if(startNode->getName() == targetName){
        results.push_back(startNode);
    }
    cola.push(startNode);

    while(!cola.empty()){
        OriginFile* node = cola.front();
        cola.pop();



        for(OriginFile* child : node->getChildren()){
            QString nameChild = QString::fromStdString(child->getName());
            QString textToFind = QString::fromStdString(targetName);

            if(nameChild.contains(textToFind, Qt::CaseInsensitive)){
                results.push_back(child);
            }

            if(child->getIsDirectory()){
                cola.push(child);
            }
        }
    }
    return results;
}

void MainWindow::displaySearchResults(const std::vector<OriginFile*>& results) {
    ui->listWidget->clear();

    for (OriginFile* file : results) {
        QListWidgetItem* item = new QListWidgetItem(QString::fromStdString(file->getName()));

        QIcon icon = file->getIsDirectory() ?
                         QIcon(":/icons/images/folder.png") :
                         QIcon(":/icons/images/file.png");

        item->setIcon(icon);

        item->setData(Qt::UserRole, QVariant::fromValue(file));
        ui->listWidget->addItem(item);
    }

    ui->pathLineTool->setText("Search results...");
}

void MainWindow::on_searchButton_clicked()
{
    string text = ui->searchLine->text().toStdString();
    if(text.empty()){
        refreshWindow();
        return;
    }

    vector<OriginFile*> search = searchFileTree(root, text);

    if(search.empty()){
        QMessageBox::information(this, "No results", "The System didn't find any files or directories.");
        refreshWindow();
    }else{
    displaySearchResults(search);
    }
}

bool MainWindow::isValidName(QString newName, OriginFile* parent) {
    string nameStr = newName.toStdString();

    if (nameStr.empty()) return false;

    if (parent->searchFileDir(nameStr) != nullptr) {
        return false;
    }

    return true;
}

