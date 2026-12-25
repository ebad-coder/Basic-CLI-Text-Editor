#include "DoublyLinkedList.h"
#include "HistoryManager.h"


/******************************************************************************************************************************************************/


bool DoublyLinkedList::is_empty() const
{
    return length == 0;
}


/******************************************************************************************************************************************************/


Node *DoublyLinkedList::get_head() const
{
    return head;
}


/******************************************************************************************************************************************************/


DoublyLinkedList::DoublyLinkedList()
{
    head = nullptr;
    tail = nullptr;
    length = 0;
}


/******************************************************************************************************************************************************/


DoublyLinkedList::~DoublyLinkedList()
{
    while (head)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}


/******************************************************************************************************************************************************/


void DoublyLinkedList::insert_front(const std::string& info)
{
    Node* new_node = new Node(info);
    new_node->next = head;

    if (is_empty())
    {
        tail = new_node;
    }
    else
    {
        head->previous = new_node;
    }

    head = new_node;
    ++length;
}


/******************************************************************************************************************************************************/


void DoublyLinkedList::insert_back(const std::string& info)
{
    Node* new_node = new Node(info);
    new_node->previous = tail;
   
    if (is_empty())
    {
        head = new_node;
    }
    else
    {
        tail->next = new_node;
    }

    tail = new_node;
    ++length;
}


/******************************************************************************************************************************************************/


void DoublyLinkedList::insert_node(int position, const std::string& info)
{
    if (position == -1 || position == length + 1) // -1 was the default value for indicating insertion at the end.
    {
        insert_back(info);
    }
    else if (position == 1)
    {
        insert_front(info);
    }
    else
    {
        Node* new_node = new Node(info);
        int count = 1;
        Node* temp = head;
    
        while (temp && count < position - 1)
        {
            temp = temp->next;
            ++count;
        }

        if (!temp)
        {
            delete new_node;
            throw std::overflow_error("\nOperation failed: Invalid line number");
        }

        new_node->next = temp->next;
        temp->next->previous = new_node;
        temp->next = new_node;
        new_node->previous = temp;
        ++length;
    }
}


/******************************************************************************************************************************************************/


void DoublyLinkedList::delete_node(int start_position, int end_position, bool undo)
{
    if (start_position == -1 || start_position == length)
    {
        Node* temp = tail;
        tail = tail->previous;

        if (tail) tail->next = nullptr;
        else head = nullptr;

        if (!undo)
        {
            CommandData new_data(SystemCommands::DELETE_LINE, temp->value.to_string(), "", "", start_position, -1, -1);
            HistoryManager::push(new_data);
        }

        temp->previous = nullptr;
        --length;
        delete temp;
    }
    else
    {
        if (end_position == -1) end_position = start_position;

        Node* current = head;

        for (int i = 1; i < start_position; ++i)
        {
            current = current->next;
        }

        // 1 -> 2 <-> 5

        Node* before = current->previous;

        for (int i = start_position; i <= end_position; ++i)
        {
            Node* to_delete = current;
            current = current->next;

            if (!undo)
            {
                CommandData new_data(SystemCommands::DELETE_LINE, to_delete->value.to_string(), "", "", i, -1, -1);
                HistoryManager::push(new_data);
            }

            delete to_delete;
            --length;
        }

        if (before) before->next = current;
        else head = current;

        if (current) current->previous = before;
        else tail = before;
    }
}


/******************************************************************************************************************************************************/


std::vector<std::pair<int, int>> DoublyLinkedList::search_document(const std::string& pattern)
{
    std::vector<std::pair<int, int>> all_matches;

    Node* current = head;
    int line_number = 1;

    while (current)
    {   
        std::vector<int> matches = current->value.search_text(pattern);

        for (int column : matches)
        {
            all_matches.push_back({line_number, column + 1});
        }

        current = current->next;
        ++line_number;
    }

    return all_matches;
}


/******************************************************************************************************************************************************/


std::vector<std::pair<int, int>> DoublyLinkedList::replace_text(const std::string &old_text, const std::string &new_text, int occurrence, bool replace_all)
{
    std::vector<std::pair<int, int>> all_matches;

    Node* current = head;
    int line_number = 1;

    while (current)
    {
        std::vector<int> matches = current->value.replace_text(old_text, new_text, occurrence, replace_all);

        for (int column : matches)
        {
            all_matches.push_back({line_number, column + 1});

            if (replace_all)
            {
                CommandData data(SystemCommands::REPLACE, old_text, new_text, "", line_number, column + 1, -1);
                HistoryManager::push(data);
            }
        }

        current = current->next;
        ++line_number;

        if (all_matches.size() >= occurrence && occurrence != -1) break;
    }

    return all_matches;
}


/******************************************************************************************************************************************************/


int DoublyLinkedList::get_length() const
{
    return length;
}


/******************************************************************************************************************************************************/


Node *DoublyLinkedList::get_node(int position) const
{
    Node* temp = head;
    int count = 1;

    while (temp != nullptr && count < position)
    {
        temp = temp->next;
        ++count;
    }

    return temp;
}


/******************************************************************************************************************************************************/


void DoublyLinkedList::make_empty()
{
    while (head)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
    length = 0;
}


/******************************************************************************************************************************************************/


int DoublyLinkedList::count_words() const
{
    Node* temp = head;
    int total_words = 0;


    while (temp)
    {
        total_words += temp->value.count_words();
        temp = temp->next;
    }

    return total_words;
}


/******************************************************************************************************************************************************/