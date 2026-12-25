#include "DynamicArray.h"
#include <stdexcept>


/******************************************************************************************************************************************************/


DynamicArray::DynamicArray()
{
    capacity = 10;
    num_of_elements = 0;
    data = new char[capacity];
}


/******************************************************************************************************************************************************/


DynamicArray::DynamicArray(const std::string& s)
{
    num_of_elements = s.length();
    capacity = num_of_elements < 10 ? 10 : num_of_elements * 2;

    data = new char[capacity];

    for (int i = 0; i < num_of_elements; ++i)
    {
        data[i] = s[i];
    }
}


/******************************************************************************************************************************************************/


DynamicArray::DynamicArray(const DynamicArray &other)
{
    num_of_elements = other.num_of_elements;
    capacity = other.capacity < 10 ? 10 : other.capacity * 2;

    data = new char[capacity];

    for (int i = 0; i < num_of_elements; ++i)
    {
        data[i] = other.data[i];
    }
}


/******************************************************************************************************************************************************/


DynamicArray& DynamicArray::operator=(const DynamicArray& other)
{
    if (this == &other) return *this;

    delete[] data;
    num_of_elements = other.num_of_elements;
    capacity = other.capacity < 10 ? 10 : other.capacity * 2;

    data = new char[capacity];

    for (int i = 0; i < num_of_elements; ++i)
    {
        data[i] = other.data[i];
    }

    return *this;
}


/******************************************************************************************************************************************************/


std::string DynamicArray::to_string()
{
    return std::string(data, num_of_elements);
}


/******************************************************************************************************************************************************/


DynamicArray::~DynamicArray()
{
    delete[] data;
}


/******************************************************************************************************************************************************/


int DynamicArray::get_size() const
{
    return num_of_elements;
}


/******************************************************************************************************************************************************/


char DynamicArray::get_value(int index)
{
    if (index >= capacity || index < 0)
    {
        throw std::out_of_range("\nIndex out of bounds.");
    }

    return data[index];
}


/******************************************************************************************************************************************************/


std::string DynamicArray::delete_text(int char_position, int length)
{
    int char_index = char_position - 1; // for 0-based indexing

    std::string deleted_text = "";
    for (int i = char_index; i < char_index + length; ++i)
    {
        deleted_text += data[i];
    }

    while (char_index + length < num_of_elements)
    {
        data[char_index] = data[char_index + length];
        ++char_index;
    }

    num_of_elements -= length;
    return deleted_text;
}


/******************************************************************************************************************************************************/


void DynamicArray::insert_text(int char_position, const std::string &text)
{
    int char_index = char_position - 1; // for 0-based indexing
    int length = text.length();

    while (num_of_elements + length > capacity)
    {
        resize();
    }

    for (int j = num_of_elements - 1; j >= char_index; --j)
    {
        data[j + length] = data[j]; // shifting the old text from character index till last character to "length" position forward.
    }

    for (int i = 0; i < length; ++i)
    {
        data[char_index + i] = text[i];
    }

    num_of_elements += length;
}


/******************************************************************************************************************************************************/


std::vector<int> DynamicArray::search_text(const std::string& pattern) {
    std::vector<int> matches;
    int n = num_of_elements;
    int m = pattern.length();

    if (n < m) return matches;

    int badCharTable[256];
    for (int i = 0; i < 256; ++i) {
        badCharTable[i] = m;
    }
    for (int i = 0; i < m - 1; ++i) {
        badCharTable[static_cast<unsigned char>(pattern[i])] = m - 1 - i;
    }

    int shift = 0;
    while (shift <= (n - m)) {
        int j = m - 1;

        while (j >= 0 && pattern[j] == data[shift + j]) {
            j--;
        }

        // If j < 0, a full match is found
        if (j < 0) {
            matches.push_back(shift);
            shift += m;
        }
        else {
            char mismatchedChar = data[shift + m - 1];
            shift += badCharTable[static_cast<unsigned char>(mismatchedChar)];
        }
    }

    return matches;
}


/******************************************************************************************************************************************************/


std::vector<int> DynamicArray::replace_text(const std::string &old_text, const std::string &new_text, int occurrence, bool replace_all)
{
    std::vector<int> matches;
    int n = num_of_elements;
    int m = old_text.length();

    if (n < m) return matches;

    int badCharTable[256];
    for (int i = 0; i < 256; ++i) {
        badCharTable[i] = m;
    }
    for (int i = 0; i < m - 1; ++i) {
        badCharTable[static_cast<unsigned char>(old_text[i])] = m - 1 - i;
    }

    int shift = 0;
    while (shift <= (n - m)) {
        int j = m - 1;

        while (j >= 0 && old_text[j] == data[shift + j]) {
            j--;
        }

        // If j < 0, a full match is found
        if (j < 0) {
            matches.push_back(shift);

            if (replace_all)
            {
                // insert and delete expecting 1 based indexing.
                delete_text(shift + 1, m);
                insert_text(shift + 1, new_text);
                n = num_of_elements;
                shift += new_text.length();
            }
            else
            {
                shift += m;
            }
        }
        else {
            char mismatchedChar = data[shift + m - 1];
            shift += badCharTable[static_cast<unsigned char>(mismatchedChar)];
        }

        if (matches.size() >= occurrence && occurrence != -1) break;
    }

    return matches;
}


/******************************************************************************************************************************************************/


int DynamicArray::count_words() const
{
    if (num_of_elements == 0) return 0;

    int words = 0;
    for (int i = 0; i < num_of_elements; ++i)
    {
        if (i < num_of_elements && !isspace(data[i]))
        {
            while (i < num_of_elements && !isspace(data[i++]));
            ++words;
        }
    }
    return words;
}


/******************************************************************************************************************************************************/


void DynamicArray::resize()
{
    capacity *= 2;

    char* new_data = new char[capacity];

    for (int i = 0; i < num_of_elements; ++i)
    {
        new_data[i] = data[i];
    }

    delete[] data;

    data = new_data;
}


/******************************************************************************************************************************************************/


std::ostream &operator<<(std::ostream &os, const DynamicArray &obj)
{
    for (int i = 0; i < obj.num_of_elements; ++i)
    {
        os << obj.data[i];
    }

    return os;
}


/******************************************************************************************************************************************************/