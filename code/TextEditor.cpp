#include "TextEditor.h"
#include "CommandManager.h"
#include <cstdlib>
#include <iostream>


/**********************************************************************************************************************************/


void TextEditor::run()
{
    bool exit = false;

    while (!exit)
    {
        // clear screen
        clear_screen();
        // print text document
        print_document();
        // enter command
        std::string command = get_string_input("editor>> ");
        // interpret command
        try
        {
            CommandData data = CommandManager::parse_command(command);
            // execute command
            exit = operation_manager.execute_command(data, file_data);
        }
        catch(const std::exception& e)
        {
            std::cout << e.what();
            operation_manager.pause_screen();
        }
        // repeat.
    }
}


/**********************************************************************************************************************************/


void TextEditor::clear_screen()
{
    #ifdef _WIN32
        std::system("cls"); // for windows
    #else
        std::system("clear"); // for linux, macOS
    #endif
}


/**********************************************************************************************************************************/


std::string TextEditor::get_string_input(const char *prompt)
{
    std::cout << prompt;
    std::string input;
    std::getline(std::cin >> std::ws, input);
    return input;
}


/**********************************************************************************************************************************/


void TextEditor::print_document()
{
    std::cout << "\n==================================================================================================\n";

    if (file_data.is_empty())
    {
        std::cout << "No file opened. Enter \"create\" to open a new file or \"open\" to open an existing file.\n";
    }
    else
    {
        int total_words = file_data.count_words();
        std::string file_name = operation_manager.get_file_name();
        std::cout << "File Name: " << file_name << " | Words: " << total_words << "\n";
        std::cout << "---------------------------------------------------------------------------------------------------\n";

        int line_number = 1;
        Node* temp = file_data.get_head();
        while (line_number <= file_data.get_length())
        {
            std::cout << line_number << "|" << temp->value << '\n';
            temp = temp->next;
            ++line_number;
        }
    }
    std::cout << "==================================================================================================\n\n";
}


/**********************************************************************************************************************************/

