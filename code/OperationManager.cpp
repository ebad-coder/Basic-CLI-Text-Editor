#include "OperationManager.h"
#include "HistoryManager.h"
#include <stdexcept>
#include <iostream>
#include <limits>


/******************************************************************************************************************************************************/


bool OperationManager::execute_command(CommandData &command_data, DoublyLinkedList &file_data)
{
    if (command_data.command_name == SystemCommands::EXIT)
    {
        return true;
    }

    if (file_name == "" && (command_data.command_name != SystemCommands::CREATE && command_data.command_name != SystemCommands::OPEN && command_data.command_name != SystemCommands::HELP))
    {
        throw std::invalid_argument("\nOperation failed: No file opened");
    }

    ////////////////////////////////////////////////////////////////////////////////////

    if (command_data.command_name == SystemCommands::INSERT)
    {
        execute_insert(command_data, file_data);
    }

    else if (command_data.command_name == SystemCommands::DELETE)
    {
        execute_delete(command_data, file_data);
    }

    else if (command_data.command_name == SystemCommands::INSERT_LINE)
    {
        execute_insert_line(command_data, file_data);
    }

    else if (command_data.command_name == SystemCommands::DELETE_LINE)
    {
        execute_delete_line(command_data, file_data);
    }

    else if (command_data.command_name == SystemCommands::SEARCH)
    {
        execute_search(command_data, file_data);   
    }

    else if (command_data.command_name == SystemCommands::REPLACE)
    {
        execute_replace(command_data, file_data);
    }

    else if (command_data.command_name == SystemCommands::REPLACE_ALL)
    {
        execute_replace_all(command_data, file_data);
    }

    else if (command_data.command_name == SystemCommands::UNDO)
    {
        execute_undo(file_data);
    }

    else if (command_data.command_name == SystemCommands::CREATE)
    {
        if (file_name == "")
        {
            execute_create(command_data, file_data);
        }
        else
        {
            throw std::invalid_argument("\nOperation failed: There is already a file opened.");
        }
    }

    else if (command_data.command_name == SystemCommands::OPEN)
    {
        if (file_name == "")
        {
            execute_open(command_data, file_data);
        }
        else
        {
            throw std::invalid_argument("\nOperation failed: There is already a file opened.");
        }
    }

    else if (command_data.command_name == SystemCommands::SAVE)
    {
        if (file_name == "")
        {
            throw std::invalid_argument("\nOperation failed: No file opened currently.");
        }
        else
        {
            execute_save(file_data);
        }
    }

    else if (command_data.command_name == SystemCommands::CLOSE)
    {
        if (file_name == "")
        {
            throw std::invalid_argument("\nOperation failed: No file opened currently.");
        }
        else
        {
            execute_close(file_data);
        }
    }

    else if (command_data.command_name == SystemCommands::SAVE_AS)
    {
        if (file_name == "")
        {
            throw std::invalid_argument("\nOperation failed: No file opened currently.");
        }
        else
        {
            execute_saveas(command_data, file_data);
        }
    }

    else if (command_data.command_name == SystemCommands::HELP)
    {
        execute_help();
    }

    return false;
}


/******************************************************************************************************************************************************/


std::string OperationManager::get_file_name() const
{
    std::string short_name = "";

    for (int i = file_name.length() - 1; i >= 0; --i)
    {
        if (file_name[i] != '/' && file_name[i] != '\\')
        {
            short_name += file_name[i];
        }
        else break;
    }

    // reversing to get original form
    int i = 0, j = short_name.length() - 1;

    while (i < j)
    {
        char temp = short_name[i];
        short_name[i] = short_name[j];
        short_name[j] = temp;

        ++i, --j;
    }

    return short_name;
}


/******************************************************************************************************************************************************/


void OperationManager::pause_screen()
{
    std::cout << "\n\nPress Enter to refresh screen...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}


/******************************************************************************************************************************************************/


void OperationManager::execute_create(CommandData &data, DoublyLinkedList &file_data)
{
    file_name = data.extra_string;

    std::ifstream tempfile(file_name);

    if (tempfile.is_open())
    {
        file_name = "";
        tempfile.close();
        throw std::invalid_argument("\nOperation failed: A file with same name exist.");
    }
    
    std::ofstream file(file_name);

    if (!file.is_open())
    {
        file_name = "";
        throw std::invalid_argument("\nOperation failed: Unable to create a new file. Please try again later.");
    }

    file_data.insert_back("");
    file.close();
}


/******************************************************************************************************************************************************/


void OperationManager::execute_open(CommandData &data, DoublyLinkedList &file_data)
{
    file_name = data.extra_string;

    std::ifstream file(file_name);

    if (!file.is_open())
    {
        file_name = "";
        throw std::invalid_argument("\nOperation failed: Unable to open the file. Make sure the file exist.");
    }

    std::string line;
    while (std::getline(file, line))
    {
        file_data.insert_back(line);
    }

    if (file_data.is_empty())
    {
        file_data.insert_back("");
    }

    file.close();
}


/******************************************************************************************************************************************************/


void OperationManager::execute_save(DoublyLinkedList &file_data)
{
    std::ofstream file(file_name);

    if (!file.is_open())
    {
        std::cout << "\nOperation failed: Unable to open the file.";
        return;
    }

    int line_number = 1;
    Node* temp = file_data.get_head();
    while (line_number <= file_data.get_length())
    {
        file << temp->value << "\n";
        ++line_number;
        temp = temp->next;
    }

    file.close();
}


/******************************************************************************************************************************************************/


void OperationManager::execute_close(DoublyLinkedList &file_data)
{
    HistoryManager::make_history_empty();
    file_name = "";
    file_data.make_empty();
}


/******************************************************************************************************************************************************/


void OperationManager::execute_saveas(CommandData &data, DoublyLinkedList &file_data)
{
    std::string new_file_name = data.extra_string;

    std::ifstream temp_file(new_file_name);

    if (temp_file.is_open())
    {
        temp_file.close();
        throw std::invalid_argument("\nOperation failed: File with same name exists.");
    }

    std::ofstream file(new_file_name);

    if (!file.is_open())
    {
        std::cout << "\nOperation failed: Unable to open the file.";
        return;
    }

    int line_number = 1;
    Node* temp = file_data.get_head();

    while (line_number <= file_data.get_length())
    {
        file << temp->value << "\n";
        ++line_number;
        temp = temp->next;
    }

    file.close();
}


/******************************************************************************************************************************************************/


void OperationManager::execute_delete(CommandData &data, DoublyLinkedList &file_data)
{
    Node* row = file_data.get_node(data.line_number);

    if (!row)
    {
        throw std::invalid_argument("\nOperation failed: Invalid line number.");
    }
    else if (data.character_number > row->value.get_size() || data.character_number + data.extra_int > row->value.get_size() + 1)
    {
        throw std::overflow_error("\nOperation failed: Parameters out of bounds.");
    }
    else if (data.character_number <= 0 || data.extra_int <= 0 || data.line_number <= 0)
    {
        throw std::underflow_error("\nOperation failed: Parameters must be positive.");
    }

    data.old_text = row->value.delete_text(data.character_number, data.extra_int);
    HistoryManager::push(data);
}


/******************************************************************************************************************************************************/


void OperationManager::execute_insert(CommandData& command_data, DoublyLinkedList& file_data)
{
    Node* row = file_data.get_node(command_data.line_number);

    if (!row)
    {
        throw std::invalid_argument("\nOperation failed: Invalid line number.");
    }
    else if (command_data.character_number > row->value.get_size() + 1)
    {
        throw std::overflow_error("\nOperation failed: Parameters out of bounds.");
    }
    else if (command_data.character_number <= 0 || command_data.new_text == "" || command_data.line_number <= 0)
    {
        throw std::underflow_error("\nOperation failed: Parameters must be positive and non-empty.");
    }

    row->value.insert_text(command_data.character_number, command_data.new_text);
    HistoryManager::push(command_data);
}


/******************************************************************************************************************************************************/


void OperationManager::execute_insert_line(CommandData &data, DoublyLinkedList &file_data)
{
    if ((data.line_number != -1 && data.line_number <= 0) || data.line_number > file_data.get_length() + 1)
    {
        throw std::invalid_argument("\nOperation failed: Line number must be positive or in the range.");
    }

    file_data.insert_node(data.line_number);
    HistoryManager::push(data);
}


/******************************************************************************************************************************************************/


void OperationManager::execute_delete_line(CommandData &data, DoublyLinkedList &file_data)
{
    if ((data.line_number != -1 && data.line_number <= 0) || data.line_number > file_data.get_length() || (data.extra_int != -1 && data.extra_int < data.line_number) || data.extra_int > file_data.get_length())
    {
        throw std::invalid_argument("\nOperation failed: Invalid arguments. Parameters must be in range.");
    }
    else if (file_data.get_length() == 1 || (data.line_number == 1 && data.extra_int == file_data.get_length()))
    {
        throw std::underflow_error("\nOperation failed: Can't delete the one and only line or all the lines.");
    }

    file_data.delete_node(data.line_number, data.extra_int);
    HistoryManager::push(data);
}


/******************************************************************************************************************************************************/


void OperationManager::execute_search(CommandData &data, DoublyLinkedList &file_data)
{
    if (data.extra_string == "")
    {
        throw std::invalid_argument("\nOperation failed: Search text is empty.");
    }

    std::vector<std::pair<int, int>> matches = file_data.search_document(data.extra_string);

    if (matches.empty())
    {
        std::cout << "\nThe given text can not be found.";
    }
    else
    {
        std::cout << "\nSearch Results:";
        for (auto entry : matches)
        {
            std::cout << "\nLine number: " << entry.first << ", Start position: " << entry.second;
        }
    }

    pause_screen();
}


/******************************************************************************************************************************************************/


void OperationManager::execute_replace(CommandData &data, DoublyLinkedList &file_data)
{
    if (data.old_text == "" || data.new_text == "" || data.extra_int <= 0 || data.old_text == data.new_text)
    {
        throw std::invalid_argument("\nOperation failed: Parameters can't be empty or negative or same.");
    }

    std::vector<std::pair<int, int>> matches = file_data.replace_text(data.old_text, data.new_text, data.extra_int, false);

    if (matches.size() < data.extra_int)
    {
        std::cout << "\nThe text is not present, or invalid occurrence number.";
        pause_screen();
    }
    else
    {
        data.line_number = matches[data.extra_int - 1].first;
        data.character_number = matches[data.extra_int - 1].second;

        Node* row = file_data.get_node(data.line_number);

        row->value.delete_text(data.character_number, data.old_text.length());
        row->value.insert_text(data.character_number, data.new_text);

        HistoryManager::push(data);
    }
}


/******************************************************************************************************************************************************/


void OperationManager::execute_replace_all(CommandData &data, DoublyLinkedList &file_data)
{
    if (data.old_text == "" || data.new_text == "" || data.old_text == data.new_text)
    {
        throw std::invalid_argument("\nOperation failed: Parameters can't be empty or same.");
    }

    std::vector<std::pair<int, int>> matches = file_data.replace_text(data.old_text, data.new_text, -1, true);

    if (matches.empty())
    {
        std::cout << "\nThe given text can not be found.";
    }
    else
    {
        CommandData current_data(SystemCommands::REPLACE_ALL, "", "", "", -1, -1, matches.size());
        HistoryManager::push(current_data);

        std::cout << "\nReplaced " << matches.size() << " occurrence(s) of \"" << data.old_text << "\"";
    }

    pause_screen();
}


/******************************************************************************************************************************************************/


void OperationManager::execute_undo(DoublyLinkedList &file_data)
{
    HistoryManager::handle_undo(file_data);
}


/******************************************************************************************************************************************************/


void OperationManager::execute_help()
{
    std::cout << R"HELP(
COMMANDS  (command names are not case-sensitive; line and character numbers start at 1)

File commands
create "file name"                    Create a new file and open it
open "file name"                      Open an existing file
save                                  Save changes to the current file
saveas "file name"                    Save a copy under a new name
close                                 Close the current file
exit                                  Quit the editor

Editing commands
insert "text" <line> <char>           Insert text at the given line and character position
delete <line> <char> <length>         Delete <length> characters starting at <char> on <line>
insertline <line>                     Insert an empty line before <line> (no number = add at the end)
deleteline <start> <end>              Delete one line or a range of lines (no start = delete the last line)
replace "old" "new" <occurrence>      Replace the n-th occurrence of "old" with "new" in the whole document
replaceall "old" "new"                Replace every occurrence of "old" with "new"
undo                                  Undo the last change

Other commands
search "text"                         Show the line and position of every match
help                                  Show this list

Examples
insert "Hello world" 1 1              <--- Inserts "Hello world" at line 1 starting at position 1
delete 1 7 5                          <--- Deletes text present at line 1 starting at position 7 with length 5
deleteline 2 4                        <--- Deletes lines from 2 till 4.
replace "cat" "dog" 2                 <--- Replaces second occurrence of "cat" with "dog" in the whole document.

Notes: text must be inside double quotes and cannot contain a double quote itself.
    "create", "open" and "saveas" need a file name, and only one file can be open at a time.
)HELP";

    pause_screen();
}