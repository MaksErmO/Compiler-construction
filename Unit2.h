//---------------------------------------------------------------------------
#ifndef Unit2H
#define Unit2H
//---------------------------------------------------------------------------

enum class LexemType {PLUS, MINUS, MULTIPLY, DIVIDE, MORE, LESS,
                      LEFT_BRACKET, RIGHT_BRACKET, ASSIGN, IF, ELSE,
                      SEMICOLON, FOR, FOR_END, MORE_OR_EQUAL, LESS_OR_EQUAL,
                      EQUAL, INT, ID, UNKNOWN, COMMA, END};

struct table_element
{
    char* name;
    LexemType lexem_type;
};

const char* TERMINALS = "()+/;=,:>";

const int TERMINALS_COUNT = 9;

bool is_terminal(char possible_terminal);
bool is_english_letter(char possible_letter);
bool is_digit(char possible_number);
bool compare_next_chars(char* text, int text_len, int start, char* chars, int chars_len);
bool is_separator(char possible_separator);
table_element* get_next_table_element(char* text, int text_len, int start, int& chars_to_skip);

#endif
