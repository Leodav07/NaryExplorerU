#include "originfile.h"

OriginFile::OriginFile(string name, bool isDirectory, OriginFile* parent) {
    this->name = name;
    this->isDirectory = isDirectory;
    this->parent = parent;
    this->content =  "";
    creationDate = QDateTime::currentDateTime();
}

string OriginFile::getName(){
    return this->name;
}

void OriginFile::setName(string newName){
    this->name = newName;
}

string OriginFile::getContent(){
    return this->content;
}

void OriginFile::setContent(string newContent){
    this->content = newContent;
}

bool OriginFile::getIsDirectory(){
    return isDirectory;
}

OriginFile* OriginFile::getParent(){
    return parent;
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

OriginFile* OriginFile::getOldParent(){
    return oldParent;
}
void OriginFile::setOldParent(OriginFile* oldParent){
    this->oldParent = oldParent;
}


OriginFile::~OriginFile() {
    for(OriginFile* of : children){
        delete of;
    }
}

