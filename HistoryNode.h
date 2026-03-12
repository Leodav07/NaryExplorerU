#ifndef HISTORYNODE_H
#define HISTORYNODE_H
#include "originfile.h"

class HistoryNode
{
public:
    OriginFile* value;
    HistoryNode(OriginFile* value);
    HistoryNode* prev;
    HistoryNode* next;

};

#endif // HISTORYNODE_H
