//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include "Unit1.h"
#include "Unit2.h"
#include "Lab1.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------

TStringGrid* grid1;
TStringGrid* grid2;
TStringGrid* grid3;

enum class StackElemType {PROGRAM, OPERATOR_LIST, ID, OPERATOR, ELSE_PART, LOG_OPERATOR, LOG_EQ, E, T, E_LIST, T_LIST, F, ASSIGN, LEFT_BRACKET, RIGHT_BRACKET, FOR_END, SEMICOLON, COMMA, STACK_END, SUM_OP, DIVIDE_OP, ASSIGN_OP, COND_GO, UNCOND_GO, MARK, P, L_LIST, MORE_OP, MORE_OR_EQUAL_OP, EQUAL_OP, INCREASE_CYCLE_INDEX, COMPARE_GO};
int stack[1000];
int stack_top = 999;
int data_top = 0;

int commands[1000];
int command_top = 0;

int marks[100];
int mark_top = 0;

SymbolTable* table = new SymbolTable();


void __fastcall TForm1::Button1Click(TObject *Sender)
{
    AnsiString text;
    text = Form1->Memo1->Text;
    int len = text.Length();
    char* c_text;
    c_text = text.c_str();
    bool res = analyze(c_text, len);
    if (res)
    {
        ShowMessage("OK");
        show_data();
    }
    else
    {
        ShowMessage("NOT OK");
        return;
    }
    perform_commands();
    fill_id_table_grid();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::FormCreate(TObject *Sender)
{
    grid1 = Form1->StringGrid1;
    grid2 = Form1->StringGrid2;
    grid3 = Form1->StringGrid3;

    // Первая таблица: таблица идентификаторов
    grid1->Cells[0][0] = "ID";
    grid1->Cells[1][0] = "ADDRESS";
    grid1->ColCount = 2;

    // Вторая таблица: таблица команд
    grid2->ColCount = 6;
    grid2->RowCount = 100;
    grid2->Cells[0][0] = "Operation";
    grid2->Cells[1][0] = "Arg1";
    grid2->Cells[2][0] = "Arg2";
    grid2->Cells[3][0] = "Result";
    grid2->Cells[4][0] = "Info";
    grid2->Cells[5][0] = "Mark";

    // Третья таблица: стек данных
    grid3->ColCount = 2;
    grid3->RowCount = 50;
    grid3->Cells[0][0] = "Index";
    grid3->Cells[1][0] = "Value";
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button2Click(TObject *Sender)
{
    show_data();
}
//---------------------------------------------------------------------------

void show_data()
{
	grid3->RowCount = data_top + 1;
    grid3->ColCount = 2;

    for (int i = 0; i < data_top && i < grid3->RowCount - 1; i++)
    {
        grid3->Cells[0][i + 1] = IntToStr(i);
        grid3->Cells[1][i + 1] = IntToStr(stack[i]);
    }

    for (int i = data_top + 1; i < grid3->RowCount; i++)
    {
        grid3->Cells[0][i] = "";
        grid3->Cells[1][i] = "";
    }
}

void fill_id_table_grid()
{
    table->fillGridAddresses(grid1);
}

void perform_commands()
{
    int i = 0;
    int grid_i = 0;

    for (int row = 1; row < grid2->RowCount; row++)
    {
        for (int col = 0; col < grid2->ColCount; col++)
        {
            grid2->Cells[col][row] = "";
        }
    }

    while (i < command_top)
    {
        StackElemType command = (StackElemType)commands[i];
        switch (command)
        {
            case StackElemType::SUM_OP:
            {
                int a = stack[commands[i+1]];
                int b = stack[commands[i+2]];
                stack[commands[i+3]] = a + b;
                grid2->Cells[0][grid_i+1] = "Сложить";
                grid2->Cells[1][grid_i+1] = IntToStr(commands[i+1]);
                grid2->Cells[2][grid_i+1] = IntToStr(commands[i+2]);
                grid2->Cells[3][grid_i+1] = IntToStr(commands[i+3]);
                grid_i++;
                i += 4;
                break;
            }
            case StackElemType::DIVIDE_OP:
            {
                int a = stack[commands[i+1]];
                int b = stack[commands[i+2]];
                if (b == 0)
                {
                    ShowMessage("Ошибка: деление на ноль!");
                    return;
                }
                stack[commands[i+3]] = a / b;
                grid2->Cells[0][grid_i+1] = "Разделить";
                grid2->Cells[1][grid_i+1] = IntToStr(commands[i+1]);
                grid2->Cells[2][grid_i+1] = IntToStr(commands[i+2]);
                grid2->Cells[3][grid_i+1] = IntToStr(commands[i+3]);
                grid_i++;
                i += 4;
                break;
			}
            case StackElemType::MORE_OP:
            {
                int a = stack[commands[i+1]];
                int b = stack[commands[i+2]];
                stack[commands[i+3]] = a > b ? 1 : 0;
                grid2->Cells[0][grid_i+1] = ">";
                grid2->Cells[1][grid_i+1] = IntToStr(commands[i+1]);
                grid2->Cells[2][grid_i+1] = IntToStr(commands[i+2]);
                grid2->Cells[3][grid_i+1] = IntToStr(commands[i+3]);
                grid_i++;
                i += 4;
                break;
            }
            case StackElemType::MORE_OR_EQUAL_OP:
            {
                int a = stack[commands[i+1]];
                int b = stack[commands[i+2]];
                stack[commands[i+3]] = a >= b ? 1 : 0;
                grid2->Cells[0][grid_i+1] = ">=";
                grid2->Cells[1][grid_i+1] = IntToStr(commands[i+1]);
                grid2->Cells[2][grid_i+1] = IntToStr(commands[i+2]);
                grid2->Cells[3][grid_i+1] = IntToStr(commands[i+3]);
                grid_i++;
                i += 4;
                break;
            }
            case StackElemType::EQUAL_OP:
            {
                int a = stack[commands[i+1]];
                int b = stack[commands[i+2]];
                stack[commands[i+3]] = a == b ? 1 : 0;
                grid2->Cells[0][grid_i+1] = "==";
                grid2->Cells[1][grid_i+1] = IntToStr(commands[i+1]);
                grid2->Cells[2][grid_i+1] = IntToStr(commands[i+2]);
                grid2->Cells[3][grid_i+1] = IntToStr(commands[i+3]);
                grid_i++;
                i += 4;
                break;
            }
            case StackElemType::ASSIGN_OP:
            {
                stack[commands[i+1]] = stack[commands[i+2]];
                grid2->Cells[0][grid_i+1] = "Присвоить";
                grid2->Cells[1][grid_i+1] = IntToStr(commands[i+1]);
                grid2->Cells[2][grid_i+1] = IntToStr(commands[i+2]);
                grid_i++;
                i += 3;
                break;
            }
            case StackElemType::INCREASE_CYCLE_INDEX:
            {
                stack[commands[i+1]] += 1;
                grid2->Cells[0][grid_i+1] = "Увел. на 1";
                grid2->Cells[1][grid_i+1] = IntToStr(commands[i+1]);
                grid_i++;
                i += 2;
                break;
            }
            case StackElemType::COND_GO:
            {
                int cond = stack[commands[i+1]];
                int mark_ind = commands[i+2];
                grid2->Cells[0][grid_i+1] = "Переход по усл.";
                grid2->Cells[1][grid_i+1] = IntToStr(commands[i+1]);
                grid2->Cells[4][grid_i+1] = "Метка: " + IntToStr(mark_ind);
                grid_i++;

                if (cond == 0)
                {
                    i = marks[mark_ind];
                }
                else
                {
                    i += 3;
                }
                break;
            }
            case StackElemType::UNCOND_GO:
            {
                int mark_ind = commands[i+1];
                grid2->Cells[0][grid_i+1] = "Переход без усл.";
                grid2->Cells[4][grid_i+1] = "Метка: " + IntToStr(mark_ind);
                grid_i++;
                i = marks[mark_ind];
                break;
            }
            case StackElemType::COMPARE_GO:
            {
                int a = stack[commands[i+1]];
                int b = stack[commands[i+2]];
                int mark_ind = commands[i+3];
                grid2->Cells[0][grid_i+1] = "Переход по сравн.";
                grid2->Cells[1][grid_i+1] = IntToStr(commands[i+1]);
                grid2->Cells[2][grid_i+1] = IntToStr(commands[i+2]);
                grid2->Cells[4][grid_i+1] = "Метка: " + IntToStr(mark_ind);
                grid_i++;

                if (a > b)
                {
                    i = marks[mark_ind];
                }
                else
                {
                    i += 4;
                }
                break;
            }
            default:
                i++;
        }
    }
}

bool analyze(char* text, int text_len)
{
    bool res = true;
    bool hold = false;

    stack[stack_top] = (int)StackElemType::STACK_END;
    stack_top--;
    stack[stack_top] = (int)StackElemType::PROGRAM;
    stack_top--;

    table_element* cur_element;
    int start = 0;
    int chars_to_skip = 0;
    StackElemType cur_stack_top;
    LexemType cur_lexem_type;

    while (res && stack_top != 999)
    {
        cur_stack_top = (StackElemType)stack[stack_top + 1];

        if (!hold)
        {
            cur_element = get_next_table_element(text, text_len, start, chars_to_skip);
            if (chars_to_skip == -1)
            {
                res = false;
                break;
            }
            start += chars_to_skip;
            cur_lexem_type = cur_element->lexem_type;
        }

        if (cur_stack_top == StackElemType::PROGRAM)
        {
            if (cur_lexem_type == LexemType::ID || cur_lexem_type == LexemType::IF || cur_lexem_type == LexemType::FOR)
            {
                stack_top++;
                stack[stack_top] = (int)StackElemType::OPERATOR_LIST;
                stack_top--;
                stack[stack_top] = (int)StackElemType::OPERATOR;
                stack_top--;
                hold = true;
                continue;
            }
            else if (cur_lexem_type == LexemType::END || cur_lexem_type == LexemType::FOR_END)
            {
                stack_top++;
                hold = true;
                continue;
            }
            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::OPERATOR_LIST)
        {
            if (cur_lexem_type == LexemType::ID || cur_lexem_type == LexemType::FOR || cur_lexem_type == LexemType::IF)
            {
                stack_top++;
                stack[stack_top] = (int)StackElemType::OPERATOR_LIST;
                stack_top--;
                stack[stack_top] = (int)StackElemType::OPERATOR;
                stack_top--;
                hold = true;
                continue;
            }
            if (cur_lexem_type == LexemType::FOR_END || cur_lexem_type == LexemType::ELSE || cur_lexem_type == LexemType::END)
            {
                stack_top++;
                hold = true;
                continue;
            }
            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::OPERATOR)
        {
            if (cur_lexem_type == LexemType::ID)
            {
                stack_top++;
                stack[stack_top] = (int)StackElemType::SEMICOLON;
                stack_top--;
				stack[stack_top] = -1;
                stack_top--;
				stack[stack_top] = -1;
                stack_top--;
                stack[stack_top] = (int)StackElemType::ASSIGN_OP;
                stack_top--;
				stack[stack_top] = stack_top + 3;
                stack_top--;
                stack[stack_top] = (int)StackElemType::E;
                stack_top--;
                stack[stack_top] = (int)StackElemType::ASSIGN;
                stack_top--;
                stack[stack_top] = stack_top + 5;
				stack_top--;
                stack[stack_top] = (int)StackElemType::ID;
                stack_top--;
                hold = true;
                continue;
            }

            if (cur_lexem_type == LexemType::FOR)
            {
                stack_top++;
                stack[stack_top] = (int)StackElemType::FOR_END;
                stack_top--;
                int z = mark_top;
                mark_top++;
                stack[stack_top] = z;
                stack_top--;
                stack[stack_top] = (int)StackElemType::MARK;
                stack_top--;
                int w = mark_top;
                mark_top++;
                stack[stack_top] = w;
                stack_top--;
                stack[stack_top] = (int)StackElemType::UNCOND_GO;
                stack_top--;
                stack[stack_top] = -1;
                stack_top--;
                stack[stack_top] = (int)StackElemType::INCREASE_CYCLE_INDEX;
                stack_top--;
                stack[stack_top] = (int)StackElemType::OPERATOR_LIST;
                stack_top--;
                stack[stack_top] = (int)StackElemType::RIGHT_BRACKET;
                stack_top--;
                stack[stack_top] = z;
                stack_top--;
                stack[stack_top] = -1;
                stack_top--;
                stack[stack_top] = stack_top + 6;
                stack_top--;
                stack[stack_top] = (int)StackElemType::COMPARE_GO;
                stack_top--;
                stack[stack_top] = w;
                stack_top--;
                stack[stack_top] = (int)StackElemType::MARK;
                stack_top--;
                stack[stack_top] = stack_top + 5;
                stack_top--;
                stack[stack_top] = (int)StackElemType::P;
                stack_top--;
                stack[stack_top] = (int)StackElemType::COMMA;
                stack_top--;
                stack[stack_top] = -1;
                stack_top--;
                stack[stack_top] = stack_top + 8;
                stack_top--;
                stack[stack_top] = (int)StackElemType::ASSIGN_OP;
                stack_top--;
                stack[stack_top] = stack_top + 3;
                stack_top--;
                stack[stack_top] = (int)StackElemType::P;
                stack_top--;
                stack[stack_top] = (int)StackElemType::ASSIGN;
                stack_top--;
                stack[stack_top] = stack_top + 5;
                stack_top--;
                stack[stack_top] = (int)StackElemType::ID;
                stack_top--;
                stack[stack_top] = (int)StackElemType::LEFT_BRACKET;
                stack_top--;
                hold = false;
                continue;
            }

            if (cur_lexem_type == LexemType::IF)
            {
                stack_top++;
                int z = mark_top;
                mark_top++;
                stack[stack_top] = z;
                stack_top--;
                stack[stack_top] = (int)StackElemType::ELSE_PART;
                stack_top--;
                stack[stack_top] = (int)StackElemType::OPERATOR;
                stack_top--;
                stack[stack_top] = (int)StackElemType::RIGHT_BRACKET;
                stack_top--;
                stack[stack_top] = z;
                stack_top--;
                stack[stack_top] = -1;
                stack_top--;
                stack[stack_top] = (int)StackElemType::COND_GO;
                stack_top--;
                stack[stack_top] = stack_top + 2;
                stack_top--;
                stack[stack_top] = (int)StackElemType::LOG_EQ;
                stack_top--;
                stack[stack_top] = (int)StackElemType::LEFT_BRACKET;
                stack_top--;
                hold = false;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::ELSE_PART)
        {
            if (cur_lexem_type == LexemType::ID || cur_lexem_type == LexemType::FOR    || cur_lexem_type == LexemType::FOR_END   || cur_lexem_type == LexemType::IF || cur_lexem_type == LexemType::END)
            {
                int z = stack[stack_top + 2];
                stack_top++;
                stack_top++;
                stack[stack_top] = z;
                stack_top--;
                stack[stack_top] = (int)StackElemType::MARK;
                stack_top--;
                hold = true;
                continue;
            }

            if (cur_lexem_type == LexemType::ELSE)
            {
                int z = stack[stack_top + 2];
                stack_top++;
                stack_top++;
                int w = mark_top;
                mark_top++;
                stack[stack_top] = w;
                stack_top--;
                stack[stack_top] = (int)StackElemType::MARK;
                stack_top--;
                stack[stack_top] = (int)StackElemType::OPERATOR;
                stack_top--;
                stack[stack_top] = z;
                stack_top--;
                stack[stack_top] = (int)StackElemType::MARK;
                stack_top--;
                stack[stack_top] = w;
                stack_top--;
                stack[stack_top] = (int)StackElemType::UNCOND_GO;
                stack_top--;

                hold = false;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::LOG_OPERATOR)
        {
            if (cur_lexem_type == LexemType::MORE_OR_EQUAL || cur_lexem_type == LexemType::EQUAL || cur_lexem_type == LexemType::MORE)
            {
                stack_top++;
                hold = false;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::LOG_EQ)
        {
            if (cur_lexem_type == LexemType::ID || cur_lexem_type == LexemType::INT)
            {
                int t = stack[stack_top + 2];
                stack_top++;
                stack_top++;
                stack[stack_top] = t;
                stack_top--;
                stack[stack_top] = -1;
                stack_top--;
                stack[stack_top] = (int)StackElemType::L_LIST;
                stack_top--;
                stack[stack_top] = stack_top + 2;
                stack_top--;
                stack[stack_top] = (int)StackElemType::P;
                stack_top--;

                hold = true;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::P)
        {
            if (cur_lexem_type == LexemType::ID || cur_lexem_type == LexemType::INT)
            {
                int q = stack[stack_top + 2];
                stack_top++;
                stack_top++;
                int data_ind = table->find(cur_element->name);
                if (data_ind == -1)
                {
                    table->push_back(data_top, cur_element->name, cur_lexem_type == LexemType::INT);
                    data_ind = data_top;
                    if (cur_lexem_type == LexemType::INT)
                        stack[data_ind] = atoi(cur_element->name);
                    data_top++;
                }
                stack[q] = data_ind;

                hold = false;
                continue;
            }
            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::L_LIST)
        {
            if (cur_lexem_type == LexemType::MORE || cur_lexem_type == LexemType::MORE_OR_EQUAL || cur_lexem_type == LexemType::EQUAL)
            {
                int p1 = stack[stack_top + 2];
                int t2 = stack[stack_top + 3];
                stack[t2] = data_top;
                data_top++;

                stack_top++;
                stack_top++;
                stack_top++;

                stack[stack_top] = data_top;
                data_top++;
                stack_top--;
                stack[stack_top] = -1;
                stack_top--;
                stack[stack_top] = -1;
                stack_top--;

                if (cur_lexem_type == LexemType::MORE)
                    stack[stack_top] = (int)StackElemType::MORE_OP;
                else if (cur_lexem_type == LexemType::MORE_OR_EQUAL)
                    stack[stack_top] = (int)StackElemType::MORE_OR_EQUAL_OP;
                else if (cur_lexem_type == LexemType::EQUAL)
                    stack[stack_top] = (int)StackElemType::EQUAL_OP;
                stack_top--;

                stack[stack_top] = stack_top + 3;
                stack_top--;
                stack[stack_top + 3] = p1;
                stack[stack_top] = (int)StackElemType::P;
                stack_top--;
                hold = false;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::E)
        {
            if (cur_lexem_type == LexemType::ID || cur_lexem_type == LexemType::INT)
            {
                int e_atr = stack[stack_top + 2];
                stack_top++;
                stack_top++;
                stack[stack_top] = e_atr;
                stack_top--;
                stack[stack_top] = -1;
                stack_top--;
                stack[stack_top] = (int)StackElemType::E_LIST;
                stack_top--;
                stack[stack_top] = stack_top + 2;
                stack_top--;
                stack[stack_top] = (int)StackElemType::T;
                stack_top--;

                hold = true;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::T)
        {
            if (cur_lexem_type == LexemType::ID || cur_lexem_type == LexemType::INT)
            {
                int t = stack[stack_top + 2];
                stack_top++;
                stack_top++;
                stack[stack_top] = t;
                stack_top--;
                stack[stack_top] = -1;
                stack_top--;
                stack[stack_top] = (int)StackElemType::T_LIST;
                stack_top--;
                stack[stack_top] = stack_top + 2;
                stack_top--;
                stack[stack_top] = (int)StackElemType::F;
                stack_top--;

                hold = true;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::E_LIST)
        {
            if (cur_lexem_type == LexemType::PLUS)
            {
                int p = stack[stack_top + 2];
                int t = stack[stack_top + 3];

                stack_top++;
                stack_top++;
                stack_top++;
                stack[stack_top] = t;
                stack_top--;
                int r = data_top;
                data_top++;
                stack[stack_top] = r;
                stack_top--;
                stack[stack_top] = (int)StackElemType::E_LIST;
                stack_top--;
                stack[stack_top] = r;
                stack_top--;
                stack[stack_top] = -1;
                stack_top--;
                stack[stack_top] = p;
                stack_top--;
                stack[stack_top] = (int)StackElemType::SUM_OP;
                stack_top--;
                stack[stack_top] = stack_top + 3;
                stack_top--;
                stack[stack_top] = (int)StackElemType::T;
                stack_top--;

                hold = false;
                continue;
            }

            if (cur_lexem_type == LexemType::SEMICOLON || cur_lexem_type == LexemType::RIGHT_BRACKET || cur_lexem_type == LexemType::COMMA)
            {
                int p = stack[stack_top + 2];
                int t = stack[stack_top + 3];
                stack[t] = p;
                stack_top++;
                stack_top++;
                stack_top++;
                hold = true;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::T_LIST)
        {
			if (cur_lexem_type == LexemType::PLUS || cur_lexem_type == LexemType::SEMICOLON ||
                cur_lexem_type == LexemType::RIGHT_BRACKET || cur_lexem_type == LexemType::COMMA)
            {
                int p = stack[stack_top + 2];
                int t = stack[stack_top + 3];
                stack[t] = p;
                stack_top++;
                stack_top++;
                stack_top++;
                hold = true;
                continue;
            }
            if (cur_lexem_type == LexemType::DIVIDE)
            {
                int p = stack[stack_top + 2];
                int t = stack[stack_top + 3];
                stack_top++;
                stack_top++;
                stack_top++;
                stack[stack_top] = t;
                stack_top--;
                int r = data_top;
                data_top++;
                stack[stack_top] = r;
                stack_top--;
                stack[stack_top] = (int)StackElemType::T_LIST;
                stack_top--;
                stack[stack_top] = r;
                stack_top--;
                stack[stack_top] = -1;
                stack_top--;
                stack[stack_top] = p;
                stack_top--;
                stack[stack_top] = (int)StackElemType::DIVIDE_OP;
                stack_top--;
                stack[stack_top] = stack_top + 3;
                stack_top--;
                stack[stack_top] = (int)StackElemType::F;
                stack_top--;

                hold = false;
                continue;
            }

            if (cur_lexem_type == LexemType::SEMICOLON || cur_lexem_type == LexemType::RIGHT_BRACKET || cur_lexem_type == LexemType::COMMA)
            {
                int p = stack[stack_top + 2];
                int t = stack[stack_top + 3];
                stack[t] = p;
                stack_top++;
                stack_top++;
                stack_top++;
                hold = true;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::F)
        {
            if (cur_lexem_type == LexemType::ID || cur_lexem_type == LexemType::INT)
            {
                int q = stack[stack_top + 2];
                stack_top++;
                stack_top++;
                int data_ind = table->find(cur_element->name);
                if (data_ind == -1)
                {
                    table->push_back(data_top, cur_element->name, cur_lexem_type == LexemType::INT);
                    data_ind = data_top;
                    data_top++;
                    if (cur_lexem_type == LexemType::INT)
                        stack[data_ind] = atoi(cur_element->name);
                }
                stack[q] = data_ind;
                hold = false;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::ID)
        {
            if (cur_lexem_type == LexemType::ID)
            {
                int q = stack[stack_top + 2];
                stack_top++;
                stack_top++;
                int data_ind = table->find(cur_element->name);
                if (data_ind == -1)
                {
                    table->push_back(data_top, cur_element->name);
                    data_ind = data_top;
                    data_top++;
                }

                do
                {
                    int next = stack[q];
                    stack[q] = data_ind;
                    q = next;
                }
                while (q != -1);

                hold = false;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::ASSIGN_OP)
        {
            commands[command_top] = (int)StackElemType::ASSIGN_OP;
            command_top++;
            commands[command_top] = stack[stack_top + 2];
            command_top++;
            commands[command_top] = stack[stack_top + 3];
            command_top++;
            stack_top++;
            stack_top++;
            stack_top++;
            hold = true;
            continue;
        }

        if (cur_stack_top == StackElemType::SUM_OP)
        {
            commands[command_top] = (int)StackElemType::SUM_OP;
            command_top++;
            commands[command_top] = stack[stack_top + 2];
            command_top++;
            commands[command_top] = stack[stack_top + 3];
            command_top++;
            commands[command_top] = stack[stack_top + 4];
            command_top++;
            stack_top++;
            stack_top++;
            stack_top++;
            stack_top++;
            hold = true;
            continue;
        }

		if (cur_stack_top == StackElemType::DIVIDE_OP)
        {
            commands[command_top] = (int)StackElemType::DIVIDE_OP;
            command_top++;
            commands[command_top] = stack[stack_top + 2];
            command_top++;
            commands[command_top] = stack[stack_top + 3];
            command_top++;
            commands[command_top] = stack[stack_top + 4];
            command_top++;
            stack_top++;
            stack_top++;
            stack_top++;
            stack_top++;
            hold = true;
            continue;
        }

        if (cur_stack_top == StackElemType::MORE_OR_EQUAL_OP || cur_stack_top == StackElemType::MORE_OP || cur_stack_top == StackElemType::EQUAL_OP)
        {
            commands[command_top] = (int)cur_stack_top;
            command_top++;
            commands[command_top] = stack[stack_top + 2];
            command_top++;
            commands[command_top] = stack[stack_top + 3];
            command_top++;
            commands[command_top] = stack[stack_top + 4];
            command_top++;

            stack_top++;
            stack_top++;
            stack_top++;
            stack_top++;

            hold = true;
            continue;
        }

        if (cur_stack_top == StackElemType::COND_GO)
        {
            commands[command_top] = (int)StackElemType::COND_GO;
            command_top++;
            commands[command_top] = stack[stack_top + 2];
            command_top++;
            commands[command_top] = stack[stack_top + 3];
            command_top++;
            stack_top++;
            stack_top++;
            stack_top++;
            hold = true;
            continue;
        }

        if (cur_stack_top == StackElemType::UNCOND_GO)
        {
            commands[command_top] = (int)StackElemType::UNCOND_GO;
            command_top++;
            commands[command_top] = stack[stack_top + 2];
            command_top++;
            stack_top++;
            stack_top++;
            hold = true;
            continue;
        }

        if (cur_stack_top == StackElemType::INCREASE_CYCLE_INDEX)
        {
            commands[command_top] = (int)StackElemType::INCREASE_CYCLE_INDEX;
            command_top++;
            commands[command_top] = stack[stack_top + 2];
            command_top++;
            stack_top++;
            stack_top++;
            hold = true;
            continue;
        }

        if (cur_stack_top == StackElemType::COMPARE_GO)
        {
            commands[command_top] = (int)StackElemType::COMPARE_GO;
            command_top++;
            commands[command_top] = stack[stack_top + 2];
            command_top++;
            commands[command_top] = stack[stack_top + 3];
            command_top++;
            commands[command_top] = stack[stack_top + 4];
            command_top++;
            stack_top++;
            stack_top++;
            stack_top++;
            stack_top++;
            hold = true;
            continue;
        }

        if (cur_stack_top == StackElemType::MARK)
        {
            int mark_ind = stack[stack_top + 2];
            marks[mark_ind] = command_top;

            stack_top++;
            stack_top++;
            hold = true;
            continue;
        }

        if (cur_stack_top == StackElemType::ASSIGN)
        {
            if (cur_lexem_type == LexemType::ASSIGN)
            {
                stack_top++;
                hold = false;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::LEFT_BRACKET)
        {
            if (cur_lexem_type == LexemType::LEFT_BRACKET)
            {
                stack_top++;
                hold = false;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::RIGHT_BRACKET)
        {
            if (cur_lexem_type == LexemType::RIGHT_BRACKET)
            {
                stack_top++;
                hold = false;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::FOR_END)
        {
            if (cur_lexem_type == LexemType::FOR_END)
            {
                stack_top++;
                hold = false;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::SEMICOLON)
        {
            if (cur_lexem_type == LexemType::SEMICOLON)
            {
                stack_top++;
                hold = false;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::COMMA)
        {
            if (cur_lexem_type == LexemType::COMMA)
            {
                stack_top++;
                hold = false;
                continue;
            }

            res = false;
            break;
        }

        if (cur_stack_top == StackElemType::STACK_END)
        {
            if (cur_lexem_type == LexemType::END)
            {
                res = true;
                break;
            }

            res = false;
            break;
        }

        res = false;
        break;
    }

    return res;
}
