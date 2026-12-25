#pragma once

#include "Stack.h"
#include "DoublyLinkedList.h"

class HistoryManager
{
    private:
        static Stack history;

    public:
        static void push(CommandData& data);
        static void handle_undo(DoublyLinkedList& file_data);
        static void make_history_empty();
};