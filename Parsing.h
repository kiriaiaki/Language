#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include "General_Header.h"

struct context_k
{
    char*  Start_Line;
    char** Cell_Ptr_Buffer;
    size_t Line;
};

enum Tree_Error
{
    Not_Error_Tree  =  0,
    Not_Struct_Tree =  1,
    Not_Root        =  2,
    Bad_Root        =  3,
    Bad_Type        =  4,
    Bad_Operation   =  5,
    Bad_Variable    =  6,
    Bad_Left        =  7,
    Bad_Right       =  8,
    Bad_Size        =  9,
    Quantity_Error  = 10
};

const char* Name_Tree_Error[Quantity_Error] = {
    "NOT ERROR TREE",
    "!!!NOT STRUCT TREE!!!",
    "!!!NOT ROOT!!!",
    "!!!BAD ROOT!!!",
    "!!!BAD TYPE!!!",
    "!!!BAD OPERATION!!!",
    "!!!BAD VARIABLE!!!",
    "!!!BAD LEFT!!!",
    "!!!BAD RIGHT!!!",
    "!!!BAD SIZE!!!"
};


enum Type_Arguments
{
    Operation =  0,
    Number    =  1,
    Name      =  2,
    Poison    = -7,
    Quantity_Types = 3
};

const char* Name_Types_Arguments[Quantity_Types] = {
    "Operation",
    "Number"   ,
    "Name"
};


enum Operation
{
    ADD = 0,
    SUB = 1,
    MUL = 2,
    DIV = 3,
    POW = 4,

    INIT   = 5,
    ASSIGN = 6,
    WHILE  = 7,
    IF     = 8,

    BRACKET_ON  =  9,
    BRACKET_OFF = 10,
    COMMA       = 11,
    UNITED_ON   = 12,
    UNITED_OFF  = 13,
    SEPARATOR   = 14,

    IN  = 15,
    OUT = 16,
    RET = 17,
    HLT = 18,

    EQUAL     = 19,
    BELOW     = 20,
    ABOVE     = 21,
    NOT_EQUAL = 22,
    E_BELOW   = 23,
    E_ABOVE   = 24,

    MAIN      = 25,

    Quantity_Operations = 26
};

struct oper_k
{
    int     Number_Operation;
    const char*    User_Name;
    const char* Classic_Name;
};

const oper_k Table_Operation[Quantity_Operations] = {
    {ADD,      "плюс", "+"},
    {SUB,     "минус", "-"},
    {MUL,  "умножить", "*"},
    {DIV,    "делить", "/"},
    {POW, "в_степень", "^"},

    {  INIT, "инициализировать",  "decl"},
    {ASSIGN,            "равно",     "="},
    { WHILE,             "пока", "while"},
    {    IF,             "если",    "if"},

    { BRACKET_ON,      "(",  "("},
    {BRACKET_OFF,      ")",  ")"},
    {      COMMA,      ",",  ","},
    {  UNITED_ON, "начало",  "{"},
    { UNITED_OFF,  "конец",  "}"},
    {  SEPARATOR,   "брат",  ";"},

    { IN,  "ввести",  "in"},
    {OUT, "вывести", "out"},
    {RET, "вернуть", "ret"},
    {HLT,   "динах", "hlt"},

    {    EQUAL, "дабл_рравно", "=="},
    {    BELOW,      "меньше",  "&lt;"},
    {    ABOVE,      "больше",  "&gt;"},
    {NOT_EQUAL,    "не_равно", "!="},
    {  E_BELOW,     "мен_рав", "<="},
    {  E_ABOVE,     "бол_рав", ">="},

    {MAIN, "мейн", "main"}
};


enum Name
{
    Variable = 0,
    Function = 1,
    Not_Init = 2,
    Quantity_Type_Name = 3
};

const char* Type_Name[Quantity_Type_Name] = {
    "Variable",
    "Function",
    "Not Init"
};

struct name_k
{
    int Number_Object;
    char* Name_Object;
    int   Type_Object;
    int    Parameters;
};

name_k* Table_Name = NULL;
int  Quantity_Name =    0;

node_k* Array_Node = NULL;
int Quantity_Node = 5;

node_k** Array_Help_Node = NULL;
int Quantity_Help_Node = 0;


const char Code_txt[] =   "My_Code.txt";
const char Name_Log[] = "Log_File.html";
const double Minimum_Contrast_Ratio = 6;
node_k* Not_Error = (node_k*) 0xDEADBEEF;

node_k* Get_General    (size_t* const i);
node_k* Get_Init       (size_t* const i);
node_k* Get_Init_Var   (size_t* const i);
node_k* Get_Init_Func  (size_t* const i);
node_k* Get_Main       (size_t* const i);
node_k* Get_Operations (size_t* const i);
node_k* Get_Oper       (size_t* const i);
node_k* Get_If_While   (size_t* const i);
node_k* Get_Comparison (size_t* const i);
node_k* Get_Output     (size_t* const i);
node_k* Get_Input      (size_t* const i);
node_k* Get_Assign     (size_t* const i);
node_k* Get_Expression (size_t* const i);
node_k* Get_T          (size_t* const i);
node_k* Get_S          (size_t* const i);
node_k* Get_Variable   (size_t* const i);
node_k* Get_Function   (size_t* const i);
node_k* Get_Number     (size_t* const i);

int Tokenizing  (context_k* const Parsing_Context);
int Read_Word   (context_k* const Parsing_Context, int* const Type);
int Read_Number (context_k* const Parsing_Context);
int Read_Symbol (context_k* const Parsing_Context);
int Skip_Spaces (context_k* const Parsing_Context);

int Check_Table_Operation (const char* const Str);
int Check_Table_Name      (const char* const Str);
int Dump_Table_Name       ();


int Tree_Ctor   (tree_k* const Tree);
int Delete_All  ();

int Tree_Error         (const tree_k* const Tree);
int Check_Verification (const node_k* const Node, size_t* const Counter_Element);

int Tree_Dump          (const tree_k* const Tree, const char* const Name_Function);
int Naming_File        (char* const Name_File);
int Naming_Command_Dot (char* const Name_Command, char* const Name_File);
int Dump_For_Graph     (const tree_k* const Tree, FILE* const file_graph);
int Dump_Node          (const node_k* const Node, FILE* const file_graph);
int Dump_For_Html      (const tree_k* const Tree, const char* const Name_File, const char* const Name_Function);

int    Delete_Subtree (node_k* Node);
size_t Size_Subtree   (const node_k* const Node);
int    Set_Parents    (node_k* const Node, node_k* const Parent);

int Table_Name_Function (const char* const Str);
int Table_Name_Variable (const char* const Str);
int Skip_Spaces         (char** Str);

int Copy_File_In_Buffer     (char** const Buffer);
int Start_Logfile           ();
int Print_Separator_In_Log  (const size_t Len_Separator, FILE* const file_html);
int Reverse_Str             (char* const Str);
char* itoa_k                (int Number, char* const Str);
int Count_Digits            (int Number);
unsigned int Generate_Color (const void* const Ptr, const unsigned int Color_Text);
unsigned int Hash_Pointer   (const void* const Ptr);
double Calculate_Contrast   (unsigned int Color, unsigned int Color_Text);
bool Cyrillic_Symbol        (const char* const Str);
size_t Count_Cyrillic       (const char* const Str, const char* const Str_Stop);
size_t strlen_k             (const unsigned char* const Str);
