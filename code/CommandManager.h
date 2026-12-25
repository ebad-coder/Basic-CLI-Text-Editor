#pragma once

#include <string>

enum class  SystemCommands {
    INSERT, DELETE, REPLACE, REPLACE_ALL, INSERT_LINE, DELETE_LINE, UNDO, SEARCH, CREATE, OPEN, SAVE, SAVE_AS, EXIT, HELP, CLOSE, INVALID
};


struct CommandData {
    SystemCommands command_name;
    std::string old_text;
    std::string new_text;
    std::string extra_string;
    int line_number;
    int character_number;
    int extra_int;

    CommandData()
    {
        command_name = SystemCommands::INVALID;
        old_text = "";
        new_text = "";
        extra_string = "";
        line_number = -1;
        character_number = -1;
        extra_int = -1;
    }

    CommandData(SystemCommands cn, const std::string& ot, const std::string& nt, const std::string& es, int r, int c, int ei)
    {
        command_name = cn;
        old_text = ot;
        new_text = nt;
        extra_string = es;
        line_number = r;
        character_number = c;
        extra_int = ei;
    }
};


class CommandManager {
    private:
        static SystemCommands check_commandName(const std::string& commandName);

        static void skip_spaces(const std::string& s, int n, int& i);
        static std::string extract_quoted_text(const std::string& s, int n, int& i);
        static int extract_number(const std::string& s, int n, int& i);
        static void check_format_validity(bool condition);
    public:
        static CommandData parse_command(const std::string& command);
};