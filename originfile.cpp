#include "originfile.h"

OriginFile::OriginFile(string name, bool isDirectory, OriginFile* parent) {
    this->name = name;
    this->isDirectory = isDirectory;
    this->parent = parent;
    this->content =  "";
    creationDate = QDateTime::currentDateTime();
    this->modificationDate = QDateTime::currentDateTime();
}

string OriginFile::getName(){
    return this->name;
}

void OriginFile::setName(string newName){
    this->name = newName;
    this->modificationDate = QDateTime::currentDateTime();

}

string OriginFile::getContent(){
    return this->content;
}

void OriginFile::setContent(string newContent){
    this->content = newContent;
    this->modificationDate = QDateTime::currentDateTime();
}
QString OriginFile::getModDateTime() {
    return modificationDate.toString("dd/MM/yyyy hh:mm ap");
}

bool OriginFile::getIsDirectory(){
    return isDirectory;
}

OriginFile* OriginFile::getParent(){
    return parent;
}

void OriginFile::setParent(OriginFile* newParent){
    this->parent = newParent;
}
vector<OriginFile*>& OriginFile::getChildren() {
    return this->children;
}

void OriginFile::addChild(OriginFile* child){
    children.push_back(child);
}

OriginFile* OriginFile::searchFileDir(string fileDirName){

    string searching;

    for(OriginFile* of : this->children){
        searching = of->getName();
        if(searching == fileDirName){
            return of;
        }
    }
    return nullptr;
}

QString OriginFile::getDateTime(){
    return creationDate.toString("dd/MM/yyyy hh:mm ap");
}

long OriginFile::getSize(){
    if(!isDirectory){
        return content.size();
    }else{
        if(children.size() == 0){
            return 0;
        }
        long total = 0;
        for(OriginFile* of : children){
            total += of->getSize();
        }
        return total;
    }

}
string OriginFile::getPath() {
    string path = name;
    OriginFile* current = parent;
    while (current != nullptr) {
        path = current->getName() + "/" + path;
        current = current->getParent();
    }
    return path;
}

OriginFile* OriginFile::getOldParent(){
    return oldParent;
}
void OriginFile::setOldParent(OriginFile* oldParent){
    this->oldParent = oldParent;
}

void OriginFile::serialize(ofstream& out){
    size_t nameSize = name.size();
    out.write(reinterpret_cast<const char*>(&nameSize), sizeof(nameSize));
    out.write(name.c_str(), nameSize);

    out.write(reinterpret_cast<const char*>(&isDirectory), sizeof(isDirectory));

    string dateStr = getDateTime().toStdString();
    size_t dateSize = dateStr.size();
    out.write(reinterpret_cast<const char*>(&dateSize), sizeof(dateSize));
    out.write(dateStr.c_str(), dateSize);

    string modDateStr = getModDateTime().toStdString();
    size_t modDateSize = modDateStr.size();
    out.write(reinterpret_cast<const char*>(&modDateSize), sizeof(modDateSize));
    out.write(modDateStr.c_str(), modDateSize);


    if (!isDirectory) {
        size_t contentSize = content.size();
        out.write(reinterpret_cast<const char*>(&contentSize), sizeof(contentSize));
        out.write(content.c_str(), contentSize);
    }

    string pPath = "";
    if (oldParent != nullptr) {
        pPath = oldParent->getPath();
    } else if (parent != nullptr) {
        pPath = parent->getPath();
    }

    size_t pPathSize = pPath.size();
    out.write(reinterpret_cast<const char*>(&pPathSize), sizeof(pPathSize));
    out.write(pPath.c_str(), pPathSize);


    size_t childrenCount = children.size();
    out.write(reinterpret_cast<const char*>(&childrenCount), sizeof(childrenCount));

    for (OriginFile* child : children) {
        child->serialize(out);
    }
}

void OriginFile::deserialize(ifstream& in){
    size_t nameSize;
    in.read(reinterpret_cast<char*>(&nameSize), sizeof(nameSize));
    name.resize(nameSize);
    in.read(&name[0], nameSize);

    in.read(reinterpret_cast<char*>(&isDirectory), sizeof(isDirectory));

    size_t dateSize;
    in.read(reinterpret_cast<char*>(&dateSize), sizeof(dateSize));
    string dateStr(dateSize, ' ');
    in.read(&dateStr[0], dateSize);
    this->creationDate = QDateTime::fromString(QString::fromStdString(dateStr), "dd/MM/yyyy hh:mm ap");

    size_t modDateSize;
    in.read(reinterpret_cast<char*>(&modDateSize), sizeof(modDateSize));
    string modStr(modDateSize, ' ');
    in.read(&modStr[0], modDateSize);
    this->modificationDate = QDateTime::fromString(QString::fromStdString(modStr), "dd/MM/yyyy hh:mm ap");

    if (!isDirectory) {
        size_t contentSize;
        in.read(reinterpret_cast<char*>(&contentSize), sizeof(contentSize));
        content.resize(contentSize);
        in.read(&content[0], contentSize);
    }

    size_t pPathSize;
    in.read(reinterpret_cast<char*>(&pPathSize), sizeof(pPathSize));
    string pPath(pPathSize, ' ');
    in.read(&pPath[0], pPathSize);

    this->oldParentPath = pPath;

    size_t childrenCount;
    in.read(reinterpret_cast<char*>(&childrenCount), sizeof(childrenCount));

    for (size_t i = 0; i < childrenCount; ++i) {
        OriginFile* child = new OriginFile("", false, this);
        child->deserialize(in);
        this->addChild(child);
    }

}

string OriginFile::getOldParentPath(){
    return oldParentPath;
}

OriginFile::~OriginFile() {
    for(OriginFile* of : children){
        delete of;
    }
}

