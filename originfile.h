#ifndef ORIGINFILE_H
#define ORIGINFILE_H
#include <string>
#include <vector>
#include <QDateTime>

using std::string;
using std::vector;

class OriginFile
{
private:
    string name;
    string content;
    bool isDirectory;
    QDateTime creationDate;

    OriginFile* parent;
    OriginFile* oldParent = nullptr;
    vector<OriginFile*> children;

public:

    OriginFile(string name, bool isDirectory, OriginFile* parent = nullptr);

    string getName();
    void setName(string newName);

    string getContent();
    void setContent(string newContent);

    bool getIsDirectory();

    OriginFile* getParent();
    vector<OriginFile*>& getChildren();

    OriginFile* getOldParent();
    void setOldParent(OriginFile* oldParent);

    void addChild(OriginFile* child);
    OriginFile* searchFileDir(string fileDirName);

    QString getDateTime();

    long getSize();
    QString getSizeString(long bytes);

    ~OriginFile();

};

#endif // ORIGINFILE_H
