#pragma once

#include <iostream>
#include <string>
#include <vector>

class DynamicArray
{
    private:
        int capacity;
        int num_of_elements;
        char* data;

        void resize();

    public:
        DynamicArray();
        DynamicArray(const std::string& s);
        DynamicArray(const DynamicArray& other);
        ~DynamicArray();

        int get_size() const;
        char get_value(int index);
        std::string delete_text(int char_position, int length);
        void insert_text(int char_position, const std::string& text);
        std::vector<int> search_text(const std::string& pattern);
        std::vector<int> replace_text(const std::string& old_text, const std::string& new_text, int occurrence, bool replace_all);
        int count_words() const;

        DynamicArray& operator=(const DynamicArray& other);
        friend std::ostream& operator<<(std::ostream& os, const DynamicArray& obj);
        std::string to_string();
};
