#include "HistoryManager.h"
#include <stdexcept>

Stack HistoryManager::history;

void HistoryManager::push(CommandData &data)
{
    history.push(data);
}


/******************************************************************************************************************************************************/


void HistoryManager::handle_undo(DoublyLinkedList &file_data)
{
    if (history.is_empty())
    {
        throw std::underflow_error("\nOperation failed: No history found.");
    }

    CommandData top_most = history.pop();

    if (top_most.command_name == SystemCommands::INSERT)
    {
        Node* row = file_data.get_node(top_most.line_number);
        row->value.delete_text(top_most.character_number, top_most.new_text.length());
    }

    else if (top_most.command_name == SystemCommands::DELETE)
    {
        Node* row = file_data.get_node(top_most.line_number);
        row->value.insert_text(top_most.character_number, top_most.old_text);
    }

    else if (top_most.command_name == SystemCommands::INSERT_LINE)
    {
        file_data.delete_node(top_most.line_number, -1, true);
    }

    else if (top_most.command_name == SystemCommands::DELETE_LINE)
    {
        int start_pos = top_most.line_number;
        int end_pos = top_most.extra_int == -1 ? start_pos : top_most.extra_int;

        for (int i = start_pos; i <= end_pos; ++i)
        {  
            top_most = history.pop();
            file_data.insert_node(start_pos, top_most.old_text);
        }
    }

    else if (top_most.command_name == SystemCommands::REPLACE)
    {
        Node* row = file_data.get_node(top_most.line_number);
        row->value.delete_text(top_most.character_number, top_most.new_text.length());
        row->value.insert_text(top_most.character_number, top_most.old_text);
    }

    else if (top_most.command_name == SystemCommands::REPLACE_ALL)
    {
        int number_of_changes = top_most.extra_int;

        for (int i = 1; i <= number_of_changes; ++i)
        {
            top_most = history.pop();
            Node* row = file_data.get_node(top_most.line_number);
            row->value.delete_text(top_most.character_number, top_most.new_text.length());
            row->value.insert_text(top_most.character_number, top_most.old_text);
        }
    }

}


/******************************************************************************************************************************************************/


void HistoryManager::make_history_empty()
{
    history.make_empty();
}
