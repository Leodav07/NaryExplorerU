#include "HistoryNode.h"

HistoryNode::HistoryNode(OriginFile* value) {
    this->value = value;
    this->next = nullptr;
    this->prev = nullptr;
}
