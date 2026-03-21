#ifndef ORIGINFILE_H
#define ORIGINFILE_H
#include <string>
#include <vector>
#include <QDateTime>
#include <fstream>

using std::ofstream;
using std::ifstream;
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
    QDateTime modificationDate;

public:

    OriginFile(string name, bool isDirectory, OriginFile* parent = nullptr);

    string getName();
    void setName(string newName);

    string getContent();
    void setContent(string newContent);

    bool getIsDirectory();

    OriginFile* getParent();
    void setParent(OriginFile* parent);
    vector<OriginFile*>& getChildren();

    OriginFile* getOldParent();
    void setOldParent(OriginFile* oldParent);

    void addChild(OriginFile* child);
    OriginFile* searchFileDir(string fileDirName);

    QString getDateTime();
    QString getModDateTime();
    long getSize();
    QString getSizeString(long bytes);

    void serialize(ofstream& out);
    void deserialize(ifstream& in);
    string getPath();

    string oldParentPath = "";
    string getOldParentPath();

    ~OriginFile();

};
Q_DECLARE_METATYPE(OriginFile*)
#endif // ORIGINFILE_H
