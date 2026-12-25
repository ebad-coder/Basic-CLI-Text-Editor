#pragma once

#include "CommandManager.h"

struct HistoryNode {
    CommandData data;
    HistoryNode* next;

    HistoryNode(CommandData& d) : data(d), next(nullptr) {}
};

class Stack
{
    private:
        HistoryNode* top;
        int length;

    public:
        Stack();
        ~Stack();

        bool is_empty() const;
        void push(CommandData& data);
        CommandData pop();
        CommandData peek() const;
        int get_length() const;
        void make_empty();
};