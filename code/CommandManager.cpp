#include "CommandManager.h"
#include <cstring>
#include <stdexcept>


/******************************************************************************************************************************************************/


CommandData CommandManager::parse_command(const std::string &user_input)
{
    CommandData data;

    int n = user_input.length();
    // insertline
    
    std::string command_name = "";
    int i = 0;

    // "deleteline"
    skip_spaces(user_input, n, i);
    check_format_validity(i >= n || !isalpha(user_input[i]));

    while (i < n && user_input[i] != ' ') {
        command_name += tolower(user_input[i]);
        ++i;
    }

    data.command_name = check_commandName(command_name);

    if (data.command_name == SystemCommands::INVALID)
    {
        throw std::invalid_argument("\nInvalid command name. Type help to view all commands.");
    }


    if (data.command_name == SystemCommands::INSERT)
    {
        check_format_validity((i >= n || user_input[i] != ' ')); // there should be space after command name
        skip_spaces(user_input, n, i); // skip any number of spaces after command name

        data.new_text = extract_quoted_text(user_input, n, i); // read the text in double quotes

        check_format_validity((i >= n || user_input[i] != ' ')); // there should be space after the text
        skip_spaces(user_input, n, i); // skip spaces after text

        data.line_number = extract_number(user_input, n, i); // read the line number where we have to insert the text

        check_format_validity((i >= n || user_input[i] != ' ')); // there should be space
        skip_spaces(user_input, n, i);

        data.character_number = extract_number(user_input, n, i); // read the character number of the line where to insert

        skip_spaces(user_input, n, i); // skip spaces if there is any after the last parameter.
        check_format_validity((i < n)); // index 'i' should reach end to ensure validity.
    }
    else if (data.command_name == SystemCommands::DELETE) // delete 44 12 4
    {
        check_format_validity(i >= n || user_input[i] != ' ');
        skip_spaces(user_input, n, i);

        data.line_number = extract_number(user_input, n, i);

        check_format_validity(i >= n || user_input[i] != ' ');
        skip_spaces(user_input, n, i);

        data.character_number = extract_number(user_input, n, i);

        check_format_validity(i >= n || user_input[i] != ' ');
        skip_spaces(user_input, n, i);

        data.extra_int = extract_number(user_input, n, i);

        skip_spaces(user_input, n, i);
        check_format_validity(i < n);
    }
    else if (data.command_name == SystemCommands::REPLACE) 
    {
        check_format_validity(i >= n || user_input[i] != ' ');
        skip_spaces(user_input, n, i);

        data.old_text = extract_quoted_text(user_input, n, i);

        check_format_validity(i >= n || user_input[i] != ' ');
        skip_spaces(user_input, n, i);

        data.new_text = extract_quoted_text(user_input, n, i);

        check_format_validity(i >= n || user_input[i] != ' ');
        skip_spaces(user_input, n, i);

        data.extra_int = extract_number(user_input, n, i);

        skip_spaces(user_input, n, i);
        check_format_validity(i < n);
    }
    else if (data.command_name == SystemCommands::REPLACE_ALL)
    {
        check_format_validity(i >= n || user_input[i] != ' ');
        skip_spaces(user_input, n, i);

        data.old_text = extract_quoted_text(user_input, n, i);

        check_format_validity(i >= n || user_input[i] != ' ');
        skip_spaces(user_input, n, i);

        data.new_text = extract_quoted_text(user_input, n, i);
        check_format_validity(user_input[i-1] != '"');

        skip_spaces(user_input, n, i);
        check_format_validity(i < n);
    }
    else if (data.command_name == SystemCommands::INSERT_LINE) // insertline 
    {
        skip_spaces(user_input, n, i);

        if (i < n)
        {
            data.line_number = extract_number(user_input, n, i);
        }

        skip_spaces(user_input, n, i);
        check_format_validity(i < n);
    }
    else if (data.command_name == SystemCommands::DELETE_LINE) // deleteLine 3    10
    {
        skip_spaces(user_input, n, i);

        if (i < n)
        {
            data.line_number = extract_number(user_input, n, i);
        }

        skip_spaces(user_input, n, i);

        if (i < n)
        {
            data.extra_int = extract_number(user_input, n, i);
        }

        skip_spaces(user_input, n, i);
        check_format_validity(i < n);
    }
    else if(data.command_name == SystemCommands::UNDO || data.command_name == SystemCommands::SAVE || data.command_name == SystemCommands::EXIT || data.command_name == SystemCommands::HELP || data.command_name == SystemCommands::CLOSE)
    {
        skip_spaces(user_input, n, i);
        check_format_validity(i < n);
    }
    else if(data.command_name == SystemCommands::SEARCH || data.command_name == SystemCommands::OPEN || data.command_name == SystemCommands::SAVE_AS || data.command_name == SystemCommands::CREATE)
    {
        check_format_validity(i >= n || user_input[i] != ' ');
        skip_spaces(user_input, n, i);

        data.extra_string = extract_quoted_text(user_input, n, i); 
        check_format_validity(user_input[i-1] != '"' );

        skip_spaces(user_input, n, i);
        check_format_validity(  i < n);

        // validate_filename(data.extra_string);
    }

    return data;
}


/******************************************************************************************************************************************************/


SystemCommands CommandManager::check_commandName(const std::string& commandName)
{
    SystemCommands command;

    if (commandName == "insert")
    {
        command = SystemCommands::INSERT;
    }
    else if (commandName == "delete")
    {
        command = SystemCommands::DELETE;
    }
    else if (commandName == "undo")
    {
        command = SystemCommands::UNDO;
    }
    else if (commandName == "search")
    {
        command = SystemCommands::SEARCH;
    }
    else if (commandName == "replace")
    {
        command = SystemCommands::REPLACE;
    }
    else if (commandName == "replaceall")
    {
        command = SystemCommands::REPLACE_ALL;
    }
    else if (commandName == "insertline")
    {
        command = SystemCommands::INSERT_LINE;
    }
    else if (commandName == "deleteline")
    {
        command = SystemCommands::DELETE_LINE;
    }
    else if (commandName == "create")
    {
        command = SystemCommands::CREATE;
    }
    else if (commandName == "open")
    {
        command = SystemCommands::OPEN;
    }
    else if (commandName == "help")
    {
        command = SystemCommands::HELP;
    }
    else if (commandName ==  "save")
    {
        command = SystemCommands::SAVE;
    }
    else if (commandName == "saveas")
    {
        command = SystemCommands::SAVE_AS;
    }
    else if (commandName == "exit")
    {
        command = SystemCommands::EXIT;
    }
    else if (commandName == "close")
    {
        command = SystemCommands::CLOSE;
    }
    else
    {
        command = SystemCommands::INVALID;
    }


    return command;
}


/******************************************************************************************************************************************************/


void CommandManager::skip_spaces(const std::string &s, int n, int &i)
{
    while (i < n && s[i] == ' ') ++i;
}


/******************************************************************************************************************************************************/


std::string CommandManager::extract_quoted_text(const std::string &s, int n, int &i)
{
    // insert "hello" 
    if (i >= (n - 1) || s[i] != '"')
    {
        throw std::invalid_argument("\nInvalid command format. Type help to view all commands format.");
    }

    std::string text = "";
    ++i;

    while (i < n && s[i] != '"')
    {
        text += s[i];
        ++i;
    }

    ++i;

    return text;
}


/******************************************************************************************************************************************************/


int CommandManager::extract_number(const std::string &s, int n, int &i)
{
    if (i >= n || !isdigit(s[i]))
    {
        throw std::invalid_argument("\nInvalid command format. Type help to view all commands format.");
    }

    int line_number = 0;
    while (i < n && isdigit(s[i]))
    {   
        line_number = (line_number * 10) + (s[i] - '0');
        ++i;
    }

    return line_number;
}


/******************************************************************************************************************************************************/


void CommandManager::check_format_validity(bool condition)
{
    if (condition)
    {
        throw std::invalid_argument("\nInvalid command format. Type help to view all commands format.");
    }
}


/******************************************************************************************************************************************************/