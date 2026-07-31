//---------------------------------------------------------------------------
#pragma hdrstop

#include "Unit2.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

bool is_terminal(char possible_terminal)
{
    for (int i = 0; i < TERMINALS_COUNT; i++)
        if (TERMINALS[i] == possible_terminal)
            return true;
    return false;
}

bool is_english_letter(char possible_letter)
{
    return (possible_letter >= 'a' && possible_letter <= 'z') || (possible_letter >= 'A' && possible_letter <= 'Z');
}

bool is_digit(char possible_number)
{
    return possible_number >= '0' && possible_number <= '9';
}

bool compare_next_chars(char* text, int text_len, int start, char* chars, int chars_len)
{
    if (start + chars_len > text_len + 1)
        return false;

    for (int i = 0; i < chars_len; i++)
    {
        if (text[i + start] != chars[i])
        {
            return false;
        }
    }
    return true;
}

bool is_separator(char possible_separator)
{
    return (possible_separator == '\r') || (possible_separator == '\n') || (possible_separator == ' ') || (possible_separator == '\t');
}

table_element* get_next_table_element(char* text, int text_len, int start, int& chars_to_skip)
{
    bool found_id = false;
    bool found_terminal = false;

    table_element* next_table_element = new table_element();

    char id[20];
    int id_len = 0;
    chars_to_skip = 0;

    while ((start + chars_to_skip) <= text_len && is_separator(text[start+chars_to_skip]))
      chars_to_skip++;

    start += chars_to_skip;

    if (text[start] == '\0')
    {
        next_table_element->lexem_type = LexemType::END;
        return next_table_element;
    }

    if (is_digit(text[start]))
    {
        found_id = true;
        next_table_element->lexem_type = LexemType::INT;
        while ((start < text_len) && (!is_separator(text[start])))
        {
            if (is_terminal(text[start]))
                break;
            id[id_len] = text[start];
            id_len++;

            chars_to_skip++;

            if (!is_digit(text[start]) || id_len == 20)
            {
                chars_to_skip = -1;
                return nullptr;
            }
        start++;
        }
    }

    if (!found_id && is_english_letter(text[start]))
    {
        found_id = true;
        next_table_element->lexem_type = LexemType::ID;
        while ((start < text_len) && (!is_separator(text[start])))
        {
            if (is_terminal(text[start]))
                break;
            id[id_len] = text[start];
            id_len++;

            chars_to_skip++;

            if ((!is_digit(text[start]) && !is_english_letter(text[start]) && text[start] != '_') || id_len == 20)
            {
                chars_to_skip = -1;
                return nullptr;
            }
        start++;
        }
    }

    if (!found_id)
    {
        next_table_element->lexem_type = LexemType::UNKNOWN;
        found_id = true;
        while ((start < text_len) && (!is_separator(text[start])))
        {
            if (found_terminal && text[start] == '=' && (id[0] == '>' || id[0] == '=' || id[0] == ':'))
            {
                id[id_len] = text[start];
                id_len++;
                chars_to_skip++;
                break;
            }

            if (is_terminal(text[start]) && id_len == 0)
            {
                id[id_len] = text[start];
                id_len++;
                start++;
                chars_to_skip++;
                found_terminal = true;
                continue;
            }

            if (is_terminal(text[start]) && id_len > 0)
                break;

            if ((!is_terminal(text[start]) && found_terminal))
                break;

            id[id_len] = text[start];
            id_len++;

            if (id_len == 20)
            {
                chars_to_skip = -1;
                return nullptr;
            }
            chars_to_skip++;
            start++;
        }
    }

    id[id_len] = '\0';
    next_table_element->name = new char[20];
    strcpy(next_table_element->name, id);

    // Определяем тип лексемы
    if (compare_next_chars(id, id_len, 0, "if", 2))
        next_table_element->lexem_type = LexemType::IF;

    else if (compare_next_chars(id, id_len, 0, "else", 4))
        next_table_element->lexem_type = LexemType::ELSE;

    else if (compare_next_chars(id, id_len, 0, "for", 3))
        next_table_element->lexem_type = LexemType::FOR;

    else if (compare_next_chars(id, id_len, 0, "end_for", 7))
        next_table_element->lexem_type = LexemType::FOR_END;

    else if (compare_next_chars(id, id_len, 0, ">=", 2))
        next_table_element->lexem_type = LexemType::MORE_OR_EQUAL;

    else if (compare_next_chars(id, id_len, 0, "==", 2))
        next_table_element->lexem_type = LexemType::EQUAL;

    else if (compare_next_chars(id, id_len, 0, ":=", 2))
        next_table_element->lexem_type = LexemType::ASSIGN;

    else if (id[0] == '(')
        next_table_element->lexem_type = LexemType::LEFT_BRACKET;

    else if (id[0] == ')')
        next_table_element->lexem_type = LexemType::RIGHT_BRACKET;

    else if (id[0] == '+')
        next_table_element->lexem_type = LexemType::PLUS;

    else if (id[0] == '/')
        next_table_element->lexem_type = LexemType::DIVIDE;

    else if (id[0] == ';')
        next_table_element->lexem_type = LexemType::SEMICOLON;

    else if (id[0] == ',')
        next_table_element->lexem_type = LexemType::COMMA;

    else if (id[0] == '>')
        next_table_element->lexem_type = LexemType::MORE;

    if (next_table_element->lexem_type == LexemType::UNKNOWN && id_len > 0)
    {
        if (is_english_letter(id[0]))
            next_table_element->lexem_type = LexemType::ID;
        else
        {
            chars_to_skip = -1;
            return nullptr;
        }
    }

    return next_table_element;
}
