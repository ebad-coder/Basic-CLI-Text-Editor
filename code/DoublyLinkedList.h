#pragma once

#include "DynamicArray.h"
#include <string>
#include <utility>

struct Node
{
    DynamicArray value;
    Node* next;
    Node* previous;

    Node() : next(nullptr), previous(nullptr) {}
    Node(const std::string& v) : value(v), next(nullptr), previous(nullptr) {}
};

class DoublyLinkedList
{
    private:
        Node* head;
        Node* tail;
        int length;
        
    public:
        DoublyLinkedList();
        ~DoublyLinkedList();
        
        bool is_empty() const;
        Node* get_head() const;
        void insert_front(const std::string& text);
        void insert_back(const std::string& info);
        void insert_node(int position, const std::string& info = "");
        void delete_node(int start_position, int end_position, bool undo = false);
        std::vector<std::pair<int, int>> search_document(const std::string& pattern);
        std::vector<std::pair<int, int>> replace_text(const std::string& old_text, const std::string& new_text, int occurrence, bool replace_all);
        int get_length() const;
        Node* get_node(int position) const;
        void make_empty();
        int count_words() const;
};