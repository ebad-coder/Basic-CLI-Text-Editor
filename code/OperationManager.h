#pragma once

#include "CommandManager.h"
#include "DoublyLinkedList.h"
#include <fstream>

class OperationManager {
    private:
        std::string file_name;
        void execute_create(CommandData& data, DoublyLinkedList& file_data);
        void execute_open(CommandData& data, DoublyLinkedList& file_data);
        void execute_save(DoublyLinkedList& file_data);
        void execute_close(DoublyLinkedList& file_data);
        void execute_saveas(CommandData& data, DoublyLinkedList& file_data);
        void execute_delete(CommandData& data, DoublyLinkedList& file_data);
        void execute_insert(CommandData& data, DoublyLinkedList& file_data);
        void execute_insert_line(CommandData& data, DoublyLinkedList& file_data);
        void execute_delete_line(CommandData& data, DoublyLinkedList& file_data);
        void execute_search(CommandData& data, DoublyLinkedList& file_data);
        void execute_replace(CommandData& data, DoublyLinkedList& file_data);
        void execute_replace_all(CommandData& data, DoublyLinkedList& file_data);
        void execute_undo(DoublyLinkedList& file_data);
        void execute_help();
    public:
        bool execute_command(CommandData& data, DoublyLinkedList& file_data);
        std::string get_file_name() const;
        void pause_screen();
};