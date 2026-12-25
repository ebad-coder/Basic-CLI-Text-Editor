#pragma once

#include <string>
#include "DoublyLinkedList.h"
#include "OperationManager.h"

class TextEditor
{
    public:
        void run();
    
    private:
        DoublyLinkedList file_data;
        OperationManager operation_manager;

        void clear_screen();
        std::string get_string_input(const char* prompt);
        void print_document();
};