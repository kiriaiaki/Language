#include "Parsing.h"

#define DEBUG // включает верификаторы и создание logfile
//#define STOP_PROGRAMME // в случае выявления ошибок программа останавливается
#define LIGHT_DUMP

int main ()
{
    if (Start_Logfile () == There_Are_Errors)
    {
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return There_Are_Errors;
    }

    tree_k Tree = {};

    Tree_Ctor (&Tree);

    Dump_Table_Name ();

    Delete_All ();

    return 0;
}


node_k* Get_General    (size_t* const i)
{
    node_k* Root_Node = Get_Main (i);
    if (Root_Node == NULL)
    {
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    if (Array_Node[*i].Type != Poison)
    {
        printf ("%s:%zu:%ld: ERROR bad symbol\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    return Root_Node;
}

// node_k* Get_Init       (size_t* const i)
// {
//     if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == INIT)
//     {
//         Node = &(Array_Node[*i]);
//         (*i)++;
//     }
// }

node_k* Get_Init_Var   (size_t* const i)
{
    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == INIT)
    {
        (*i)++;
    }
    else
    {
        return Not_Error;

    }

    if (Array_Node[*i].Type != Name)
    {
        printf ("%s:%zu:%ld: ERROR bad initialization - not variable or function\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    if (Table_Name[Array_Node[*i].Value].Type_Object == Variable)
    {

        printf ("%s:%zu:%ld: ERROR redefinition of '%s'\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column, Table_Name[Array_Node[*i].Value].Name_Object);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }
    else if (Table_Name[Array_Node[*i].Value].Type_Object == Function)
    {
        printf ("%s:%zu:%ld: ERROR you have function with this name '%s'\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column, Table_Name[Array_Node[*i].Value].Name_Object);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }
    else if (Table_Name[Array_Node[*i].Value].Type_Object == Not_Init)
    {
        Table_Name[Array_Node[*i].Value].Type_Object = Variable;
    }

    node_k* Node = Get_Assign (i);
    if (Node == NULL)
    {
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    return Node;
}

// node_k* Get_Init_Func  (size_t* const i)
// {
// }

node_k* Get_Main       (size_t* const i)
{
    node_k* Node = NULL;
    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == MAIN)
    {
        Node = &(Array_Node[*i]);
        (*i)++;
    }
    else
    {
        printf ("%s:%zu:%ld: ERROR not main\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == UNITED_ON)
    {
        (*i)++;
    }
    else
    {
        printf ("%s:%zu:%ld: ERROR not open brace in main\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    node_k* Node_Right = Get_Operations (i);
    if (Node_Right == NULL)
    {
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == UNITED_OFF)
    {
        (*i)++;
    }
    else
    {
        printf ("%s:%zu:%ld: ERROR not close brace in main\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    Node->Right = Node_Right;

    return Node;
}

node_k* Get_Operations (size_t* const i)
{
    node_k* Node = Get_Oper (i);
    if (Node == Not_Error)
    {
        printf ("%s:%zu:%ld: ERROR this not in my language\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }
    else if (Node == NULL)
    {
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    if (Node->Type == Operation && (Node->Value == IF || Node->Value == WHILE))
    {
        node_k* Empty_Node = (node_k*) calloc (1, sizeof (node_k));
        if (Empty_Node == NULL)
        {
            printf ("%s:%zu:%ld: ERROR\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
            printf ("%s:%d: Error allocation memory for new node in %s\n", __FILE__, __LINE__, __FUNCTION__);
            return NULL;
        }

        Empty_Node->Type = Operation;
        Empty_Node->Value = SEPARATOR;

        Empty_Node->Right = Node;
        Node = Empty_Node;

        Quantity_Help_Node += 1;
        Array_Help_Node = (node_k**) realloc (Array_Help_Node, Quantity_Help_Node * sizeof (node_k*));
        Array_Help_Node[Quantity_Help_Node - 1] = Empty_Node;
    }

    node_k* Copy_Node = Node;

    while (1)
    {
        node_k* New_Node = Get_Oper (i);
        if (New_Node == Not_Error)
        {
            return Copy_Node;
        }
        else if (New_Node == NULL)
        {
            printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
            return NULL;
        }

        if (New_Node->Type == Operation && (New_Node->Value == IF || New_Node->Value == WHILE))
        {
            node_k* Empty_Node = (node_k*) calloc (1, sizeof (node_k));
            if (Empty_Node == NULL)
            {
                printf ("%s:%zu:%ld: ERROR\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
                printf ("%s:%d: Error allocation memory for new node in %s\n", __FILE__, __LINE__, __FUNCTION__);
                return NULL;
            }

            Empty_Node->Type = Operation;
            Empty_Node->Value = SEPARATOR;

            Node->Left = Empty_Node;
            Empty_Node->Right = New_Node;
            Node = Empty_Node;

            Quantity_Help_Node += 1;
            Array_Help_Node = (node_k**) realloc (Array_Help_Node, Quantity_Help_Node * sizeof (node_k*));
            Array_Help_Node[Quantity_Help_Node - 1] = Empty_Node;
        }

        else
        {
            Node->Left = New_Node;
            Node = Node->Left;
        }
    }
}

node_k* Get_Oper       (size_t* const i)
{
    node_k* Node = Get_Assign (i);
    if (Node == Not_Error)
    {
        Node = Get_Init_Var (i);
        if (Node == Not_Error)
        {
            Node = Get_Input (i);
            if (Node == Not_Error)
            {
                Node = Get_Output (i);
                if (Node == Not_Error)
                {
                    Node = Get_If_While (i);
                }
            }
        }
    }

    return Node;
}

node_k* Get_If_While   (size_t* const i)
{
    node_k* Node = NULL;
    if (Array_Node[*i].Type == Operation && (Array_Node[*i].Value == IF || Array_Node[*i].Value == WHILE))
    {
        Node = &(Array_Node[*i]);
        (*i)++;
    }
    else
    {
        return Not_Error;
    }

    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == BRACKET_ON)
    {
        (*i)++;
    }
    else
    {
        printf ("%s:%zu:%ld: ERROR not open bracket if or while\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    node_k* Node_Left = Get_Comparison (i);
    if (Node_Left == NULL)
    {
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }


    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == BRACKET_OFF)
    {
        (*i)++;
    }
    else
    {
        printf ("%s:%zu:%ld: ERROR not close bracket in if or while\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == UNITED_ON)
    {
        (*i)++;
    }
    else
    {
        printf ("%s:%zu:%ld: ERROR not open brace if or while\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    node_k* Node_Right = Get_Operations (i);
    if (Node_Right == NULL)
    {
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == UNITED_OFF)
    {
        (*i)++;
    }
    else
    {
        printf ("%s:%zu:%ld: ERROR not close brace in if or while\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    Node->Left = Node_Left;
    Node->Right = Node_Right;

    return Node;
}

node_k* Get_Comparison (size_t* const i)
{
    node_k* Node_Left = Get_Expression (i);
    if (Node_Left == NULL)
    {
        printf ("%s:%zu:%ld: ERROR bad left expression in comparison\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    node_k* Node = NULL;
    if (Array_Node[*i].Type == Operation && (Array_Node[*i].Value == EQUAL || Array_Node[*i].Value == BELOW || Array_Node[*i].Value == ABOVE || Array_Node[*i].Value == NOT_EQUAL || Array_Node[*i].Value == E_BELOW || Array_Node[*i].Value == E_ABOVE))
    {
        Node = &(Array_Node[*i]);
        (*i)++;
    }
    else
    {
        printf ("%s:%zu:%ld: ERROR bad comparison sign in comparison\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    node_k* Node_Right = Get_Expression (i);
    if (Node_Right == NULL)
    {
        printf ("%s:%zu:%ld: ERROR bad right expression in comparison\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    Node->Left = Node_Left;
    Node->Right = Node_Right;

    return Node;
}

node_k* Get_Output     (size_t* const i)
{
    node_k* Node = NULL;

    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == OUT)
    {
        Node = &(Array_Node[*i]);
        (*i)++;
    }
    else
    {
        return Not_Error;
    }

    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == BRACKET_ON)
    {
        (*i)++;
    }
    else
    {
        printf ("%s:%zu:%ld: ERROR not open bracket at output\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    node_k* New_Node = Get_Expression (i);
    if (New_Node == NULL)
    {
        printf ("%s:%zu:%ld: ERROR bad in expression in output\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    Node->Left = New_Node;

    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == BRACKET_OFF)
    {
        (*i)++;
    }
    else
    {
        printf ("%s:%zu:%ld: ERROR not close bracket at output\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == SEPARATOR)
    {
        ((&(Array_Node[*i]))->Right) = Node;
        (*i)++;
    }
    else
    {
        printf ("%s:%zu:%ld: ERROR not completion\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    return &(Array_Node[*i-1]);
}

node_k* Get_Input      (size_t* const i)
{
    node_k* Node = NULL;

    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == IN)
    {
        Node = &(Array_Node[*i]);
        (*i)++;
    }
    else
    {
        return Not_Error;
    }

    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == BRACKET_ON)
    {
        (*i)++;
    }
    else
    {
        printf ("%s:%zu:%ld: ERROR not open bracket at input\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    node_k* New_Node = Get_Variable (i);
    if (New_Node == NULL)
    {
        printf ("%s:%zu:%ld: ERROR not variable in input\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    Node->Left = New_Node;

    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == BRACKET_OFF)
    {
        (*i)++;
    }
    else
    {
        printf ("%s:%zu:%ld: ERROR not close bracket at input\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == SEPARATOR)
    {
        ((&(Array_Node[*i]))->Right) = Node;
        (*i)++;
    }
    else
    {
        printf ("%s:%zu:%ld: ERROR not completion\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    return &(Array_Node[*i-1]);
}

node_k* Get_Assign     (size_t* const i)
{
    node_k* Node_Left = Get_Variable (i);
    if (Node_Left == NULL)
    {
        return Not_Error;
    }

    node_k* Node = NULL;
    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == ASSIGN)
    {
        Node = &(Array_Node[*i]);
        (*i)++;
    }
    else
    {
        printf ("%s:%zu:%ld: ERROR not equals in assign\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    node_k* Node_Right = Get_Expression (i);
    if (Node_Right == NULL)
    {
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    Node->Left = Node_Left;
    Node->Right = Node_Right;

    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == SEPARATOR)
    {
        ((&(Array_Node[*i]))->Right) = Node;
        (*i)++;
    }
    else
    {
        printf ("%s:%zu:%ld: ERROR not completion\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    return &(Array_Node[*i-1]);
}

node_k* Get_Expression (size_t* const i)
{
    node_k* Node = Get_T (i);
    if (Node == NULL)
    {
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    while (Array_Node[*i].Type == Operation && (Array_Node[*i].Value == ADD || Array_Node[*i].Value == SUB))
    {
        Array_Node[*i].Left = Node;
        int Now = *i;
        Node = &(Array_Node[Now]);

        (*i)++;

        Array_Node[Now].Right = Get_T (i);
        if (Array_Node[Now].Right == NULL)
        {
            printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
            return NULL;
        }
    }

    return Node;
}

node_k* Get_T          (size_t* const i)
{
    node_k* Node = Get_S (i);
    if (Node == NULL)
    {
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return NULL;
    }

    while (Array_Node[*i].Type == Operation && (Array_Node[*i].Value == MUL || Array_Node[*i].Value == DIV))
    {
        Array_Node[*i].Left = Node;
        int Now = *i;
        Node = &(Array_Node[Now]);

        (*i)++;

        Array_Node[Now].Right = Get_S (i);
        if (Array_Node[Now].Right == NULL)
        {
            printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
            return NULL;
        }
    }

    return Node;
}

node_k* Get_S          (size_t* const i)
{
    if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == BRACKET_ON)
    {
        (*i)++;

        node_k* Node = Get_Expression (i);
        if (Node == NULL)
        {
            printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
            return NULL;
        }

        if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == BRACKET_OFF)
        {
            (*i)++;
            return Node;
        }

        else
        {
            printf ("%s:%zu:%ld: ERROR not close bracket at expression\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
            printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
            return NULL;
        }
    }

    else
    {
        node_k* Node = Get_Number (i);
        if (Node == NULL)
        {
            Node = Get_Variable (i);
            if (Node == NULL)
            {
                Node = Get_Function (i);
                if (Node == NULL)
                {
                    printf ("%s:%zu:%ld: ERROR bad symbol\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
                    printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
                    return NULL;
                }
            }
        }

        return Node;
    }
}

node_k* Get_Variable   (size_t* const i)
{
    if (Array_Node[*i].Type == Name && Table_Name[Array_Node[*i].Value].Type_Object == Variable)
    {
        node_k* Node = &(Array_Node[*i]);

        (*i)++;

        return Node;
    }

    return NULL;
}

node_k* Get_Function   (size_t* const i)
{
    if (Array_Node[*i].Type == Name && Table_Name[Array_Node[*i].Value].Type_Object == Function)
    {
        int Now = *i;
        node_k* Node = &(Array_Node[Now]);

        (*i)++;

        if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == BRACKET_ON)
        {
            (*i)++;
        }
        else
        {
            printf ("%s:%zu:%ld: ERROR not open bracket at function\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
            printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
            return NULL;
        }

        for (int j = 0; j < Table_Name[Array_Node[Now].Value].Parameters; j++)
        {
            node_k* New_Node = Get_Expression(i);
            if (New_Node == NULL)
            {
                printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
                return NULL;
            }

            if (j != Table_Name[Array_Node[Now].Value].Parameters - 1)
            {
                if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == COMMA)
                {
                    Node->Left = &(Array_Node[*i]);
                    Node = Node->Left;
                    Node->Right = New_Node;
                    (*i)++;
                }

                else
                {
                    printf ("%s:%zu:%ld: ERROR not comma\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
                    printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
                    return NULL;
                }
            }

            else
            {
                Node->Left = New_Node;
            }
        }

        if (Array_Node[*i].Type == Operation && Array_Node[*i].Value == BRACKET_OFF)
        {
            (*i)++;
            return &(Array_Node[Now]);
        }

        else
        {
            printf ("%s:%zu:%ld: ERROR not close bracket at function\n", Code_txt, Array_Node[*i].Line, Array_Node[*i].Column);
            printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
            return NULL;
        }
    }

    return NULL;
}

node_k* Get_Number     (size_t* const i)
{
    if (Array_Node[*i].Type == Number)
    {
        node_k* Node = &(Array_Node[*i]);

        (*i)++;

        return Node;
    }

    return NULL;
}


int Tokenizing   (context_k* const Parsing_Context)
{
    Array_Node = (node_k*) calloc (Quantity_Node, sizeof (node_k));
    if (Array_Node == NULL)
    {
        printf ("%s:%d: Error allocation memory for array node %s\n", __FILE__, __LINE__, __FUNCTION__);
        return There_Are_Errors;
    }
    size_t i = 0;

    while (**Parsing_Context->Cell_Ptr_Buffer != '\0')
    {
        if (i == Quantity_Node - 1)
        {
            Quantity_Node = Quantity_Node * 2;
            Array_Node = (node_k*) realloc (Array_Node, Quantity_Node * sizeof (node_k));
            if (Array_Node == NULL)
            {
                printf ("%s:%d: Error allocation memory for reallocation array node %s\n", __FILE__, __LINE__, __FUNCTION__);
                return There_Are_Errors;
            }
        }

        if (Cyrillic_Symbol (*Parsing_Context->Cell_Ptr_Buffer))
        {
            int Type = 0;

            Array_Node[i].Column = *Parsing_Context->Cell_Ptr_Buffer - Parsing_Context->Start_Line - Count_Cyrillic (Parsing_Context->Start_Line, *Parsing_Context->Cell_Ptr_Buffer) + 1;
            Array_Node[i].Value = Read_Word (Parsing_Context, &Type);
            if (Array_Node[i].Value == There_Are_Errors)
            {
                printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
                return There_Are_Errors;
            }

            Array_Node[i].Type = Type;
            Array_Node[i].Line = Parsing_Context->Line;
            Array_Node[i].Left = NULL;
            Array_Node[i].Right = NULL;

            i++;
        }

        else if ('0' <= **Parsing_Context->Cell_Ptr_Buffer && **Parsing_Context->Cell_Ptr_Buffer <= '9')
        {
            Array_Node[i].Type = Number;
            Array_Node[i].Column = *Parsing_Context->Cell_Ptr_Buffer - Parsing_Context->Start_Line - Count_Cyrillic (Parsing_Context->Start_Line, *Parsing_Context->Cell_Ptr_Buffer) + 1;
            Array_Node[i].Value = Read_Number (Parsing_Context);
            Array_Node[i].Line = Parsing_Context->Line;
            Array_Node[i].Left = NULL;
            Array_Node[i].Right = NULL;

            i++;
        }

        else if (**Parsing_Context->Cell_Ptr_Buffer == '(' || **Parsing_Context->Cell_Ptr_Buffer == ')' || **Parsing_Context->Cell_Ptr_Buffer == ',')
        {
            Array_Node[i].Type = Operation;
            Array_Node[i].Column = *Parsing_Context->Cell_Ptr_Buffer - Parsing_Context->Start_Line - Count_Cyrillic (Parsing_Context->Start_Line, *Parsing_Context->Cell_Ptr_Buffer) + 1;
            Array_Node[i].Value = Read_Symbol (Parsing_Context);
            Array_Node[i].Line = Parsing_Context->Line;
            Array_Node[i].Left = NULL;
            Array_Node[i].Right = NULL;

            i++;
        }

        else if (**Parsing_Context->Cell_Ptr_Buffer == '\n')
        {
            Parsing_Context->Line++;
            (*Parsing_Context->Cell_Ptr_Buffer)++;
            Parsing_Context->Start_Line = *Parsing_Context->Cell_Ptr_Buffer;
        }

        else
        {
            printf ("%s:%zu:%ld: ERROR bad symbol\n", Code_txt, Parsing_Context->Line, *Parsing_Context->Cell_Ptr_Buffer - Parsing_Context->Start_Line - Count_Cyrillic (Parsing_Context->Start_Line, *Parsing_Context->Cell_Ptr_Buffer) + 1);
            printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
            return There_Are_Errors;
        }

        Skip_Spaces (Parsing_Context);
    }

    Quantity_Node = i + 1;
    Array_Node = (node_k*) realloc (Array_Node, Quantity_Node * sizeof (node_k));
    if (Array_Node == NULL)
    {
        printf ("%s:%d: Error allocation memory for reallocation array node %s\n", __FILE__, __LINE__, __FUNCTION__);
        return There_Are_Errors;
    }

    Array_Node[Quantity_Node - 1].Type = Poison;

    return 0;
}

int Read_Word    (context_k* const Parsing_Context, int* const Type)
{
    int Iteration = 0;
    char String[200];

    while (Cyrillic_Symbol (*Parsing_Context->Cell_Ptr_Buffer) || **Parsing_Context->Cell_Ptr_Buffer == '_')
    {
        if (**Parsing_Context->Cell_Ptr_Buffer == '_')
        {
            String[Iteration] = **Parsing_Context->Cell_Ptr_Buffer;
            (*Parsing_Context->Cell_Ptr_Buffer)++;
            Iteration++;
        }

        else
        {
            String[Iteration] = **Parsing_Context->Cell_Ptr_Buffer;
            (*Parsing_Context->Cell_Ptr_Buffer)++;
            Iteration++;

            String[Iteration] = **Parsing_Context->Cell_Ptr_Buffer;
            (*Parsing_Context->Cell_Ptr_Buffer)++;
            Iteration++;
        }

        if (Iteration == 198 || Iteration == 199)
        {
            printf ("%s:%zu:%ld: ERROR very long word\n", Code_txt, Parsing_Context->Line, *Parsing_Context->Cell_Ptr_Buffer - Parsing_Context->Start_Line - Count_Cyrillic (Parsing_Context->Start_Line, *Parsing_Context->Cell_Ptr_Buffer) + 1);
            printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
            return There_Are_Errors;
        }
    }

    String[Iteration] = '\0';

    *Type = Operation;
    int A = Check_Table_Operation (String);

    if (A == -1)
    {
        *Type = Name;

        A = Check_Table_Name (String);
        if (A == There_Are_Errors)
        {
            printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
            return There_Are_Errors;
        }
    }

    return A;
}

int Read_Number  (context_k* const Parsing_Context)
{
    int Value = 0;

    while ('0' <= **Parsing_Context->Cell_Ptr_Buffer && **Parsing_Context->Cell_Ptr_Buffer <= '9')
    {
        Value = Value * 10 + (**Parsing_Context->Cell_Ptr_Buffer - '0');
        (*Parsing_Context->Cell_Ptr_Buffer)++;
    }

    return Value;
}

int Read_Symbol  (context_k* const Parsing_Context)
{
    char String[2] = {**Parsing_Context->Cell_Ptr_Buffer, '\0' };

    (*Parsing_Context->Cell_Ptr_Buffer)++;

    return Check_Table_Operation (String);
}

int Skip_Spaces  (context_k* const Parsing_Context)
{
    while (**Parsing_Context->Cell_Ptr_Buffer == ' ')
    {
        (*Parsing_Context->Cell_Ptr_Buffer)++;
    }

    return 0;
}


int Check_Table_Operation (const char* const Str)
{
    for (int i = 0; i < Quantity_Operations; i++)
    {
        if (strcmp (Str, Table_Operation[i].User_Name) == 0)
        {
            return Table_Operation[i].Number_Operation;
        }
    }

    return -1;
}

int Check_Table_Name      (const char* const Str)
{
    for (int i = 0; i < Quantity_Name; i++)
    {
        if (strcmp (Str, Table_Name[i].Name_Object) == 0)
        {
            return Table_Name[i].Number_Object;
        }
    }

    Quantity_Name++;
    Table_Name = (name_k*) realloc (Table_Name, Quantity_Name * sizeof (name_k));
    if (Table_Name == NULL)
    {
        printf ("%s:%d: Error reallocation memory for array variable in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return There_Are_Errors;
    }

    Table_Name[Quantity_Name - 1].Name_Object = strdup (Str);
    if (Table_Name[Quantity_Name - 1].Name_Object == NULL)
    {
        printf ("%s:%d: Error allocation memory for name object in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return There_Are_Errors;
    }

    Table_Name[Quantity_Name - 1].Number_Object = Quantity_Name - 1;
    Table_Name[Quantity_Name - 1].Type_Object = Not_Init;

    return Quantity_Name - 1;
}

int Dump_Table_Name ()
{
    printf ("TABLE NAME\n");
    printf ("+--------+----------------------------+----------+------------+\n");
    printf ("| Number |            Name            |   Type   | Parameters |\n");
    printf ("+--------+----------------------------+----------+------------+\n");

    for (size_t i = 0; i < Quantity_Name; i++)
    {
        printf ("|   %2d   | %*s%s%*s | %s |     %2d     |\n", Table_Name[i].Number_Object, int (26 - strlen_k ((unsigned char*) Table_Name[i].Name_Object)) - int (26 - strlen_k ((unsigned char*) Table_Name[i].Name_Object)) / 2, " ", Table_Name[i].Name_Object, int (26 - strlen_k ((unsigned char*) Table_Name[i].Name_Object)) / 2, " ", Type_Name[Table_Name[i].Type_Object], Table_Name[i].Parameters);
        printf ("+--------+----------------------------+----------+------------+\n");
    }

    return 0;
}


int Tree_Ctor  (tree_k* const Tree)
{
    char* Buffer = NULL;
    if (Copy_File_In_Buffer (&Buffer) == There_Are_Errors)
    {
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return There_Are_Errors;
    }
    char* Copy_Buffer = Buffer;

    context_k Parsing_Context = {};
    Parsing_Context.Start_Line = Copy_Buffer;
    Parsing_Context.Cell_Ptr_Buffer = &Buffer;
    Parsing_Context.Line = 1;

    if (Tokenizing (&Parsing_Context) == There_Are_Errors)
    {
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return There_Are_Errors;
    }

    free (Copy_Buffer);

    size_t i = 0;
    Tree->Root = Get_General (&i);
    if (Tree->Root == NULL)
    {
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return There_Are_Errors;
    }

    Tree->Size = Size_Subtree (Tree->Root);

    Set_Parents (Tree->Root, NULL);


    #ifdef DEBUG
        if (Tree_Dump (Tree, "Tree_Ctor (Tree)") == There_Are_Errors)
        {
            printf ("%s:%d Error dump in %s\n", __FILE__, __LINE__, __FUNCTION__);
            return There_Are_Errors;
        }
    #endif // DEBUG


    return 0;
}

int Delete_All   ()
{
    free (Array_Node);

    for (size_t i = 0; i < Quantity_Name; i++)
    {
        free (Table_Name[i].Name_Object);
    }

    free (Table_Name);

    for (size_t i = 0; i < Quantity_Help_Node; i++)
    {
        free (Array_Help_Node[i]);
    }

    free (Array_Help_Node);

    return 0;
}



int Tree_Error         (const tree_k* const Tree)
{
    if (Tree == NULL)
    {
        printf ("%s:%d: Error %s in %s\n", __FILE__, __LINE__, Name_Tree_Error[Not_Struct_Tree], __FUNCTION__);
        return Not_Struct_Tree;
    }

    if (Tree->Root == NULL)
    {
        printf ("%s:%d: Error %s in %s\n", __FILE__, __LINE__, Name_Tree_Error[Not_Root], __FUNCTION__);
        return Not_Root;
    }

    if (Tree->Root->Verification != ((uintptr_t) Tree->Root ^ Canary))
    {
        printf ("%s:%d: Error %s in %s\n", __FILE__, __LINE__, Name_Tree_Error[Bad_Root], __FUNCTION__);
        return Bad_Root;
    }

    size_t Counter_Element = 0;
    int Er = Check_Verification (Tree->Root, &Counter_Element);
    if (Er != Not_Error_Tree)
    {
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return Er;
    }

    if (Counter_Element != Tree->Size)
    {
        printf ("%s:%d: Error %s in %s\n", __FILE__, __LINE__, Name_Tree_Error[Bad_Size], __FUNCTION__);
        return Bad_Size;
    }

    return Not_Error_Tree;
}

int Check_Verification (const node_k* const Node, size_t* const Counter_Element)
{
    if (Node->Type < 0 || Node->Type >= Quantity_Types)
    {
        printf ("%s:%d: Error %s (node %p) in %s\n", __FILE__, __LINE__, Name_Tree_Error[Bad_Type], Node, __FUNCTION__);
        return Bad_Type;
    }

    if (Node->Type == Operation)
    {
        if (Node->Value < 0 || Node->Value >= Quantity_Operations)
        {
            printf ("%s:%d: Error %s (node %p) in %s\n", __FILE__, __LINE__, Name_Tree_Error[Bad_Operation], Node, __FUNCTION__);
            return Bad_Operation;
        }
    }

    if (Node->Type == Name)
    {
        if (Node->Value < 0 || Node->Value >= Quantity_Name)
        {
            printf ("%s:%d: Error %s (node %p) in %s\n", __FILE__, __LINE__, Name_Tree_Error[Bad_Variable], Node, __FUNCTION__);
            return Bad_Variable;
        }
    }

    if (Node->Left != NULL)
    {
        if (Node->Left->Verification != ((uintptr_t) (Node->Left) ^ Canary))
        {
            printf ("%s:%d: Error %s (node %p) in %s\n", __FILE__, __LINE__, Name_Tree_Error[Bad_Left], Node, __FUNCTION__);
            return Bad_Left;
        }

        else
        {
            int A = Check_Verification (Node->Left, Counter_Element);
            if (A != Not_Error_Tree)
            {
                printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
                return A;
            }
        }
    }

    if (Node->Right != NULL)
    {
        if (Node->Right->Verification != ((uintptr_t) (Node->Right) ^ Canary) )
        {
            printf ("%s:%d: Error %s (node %p) in %s\n", __FILE__, __LINE__, Name_Tree_Error[Bad_Right], Node, __FUNCTION__);
            return Bad_Right;
        }

        else
        {
            int B = Check_Verification (Node->Right, Counter_Element);
            if (B != Not_Error_Tree)
            {
                printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
                return B;
            }
        }
    }

    (*Counter_Element)++;
    return Not_Error_Tree;
}



int Tree_Dump          (const tree_k* const Tree, const char* const Name_Function)
{
    char Name_File_Graph[30] = "File_txt/File_";

    Naming_File (Name_File_Graph);

    FILE* file_graph = fopen (Name_File_Graph, "w");
    if (file_graph == NULL)
    {
        printf ("%s:%d Error open file for graph in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return There_Are_Errors;
    }

    Dump_For_Graph (Tree, file_graph);

    fclose (file_graph);

    char Command[64] = "dot ";
    Naming_Command_Dot (Command, Name_File_Graph);

    system (Command);

    if (Dump_For_Html (Tree, Name_File_Graph, Name_Function) != Not_Error_Tree)
    {
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return There_Are_Errors;
    }

    return 0;
}

int Naming_File        (char* const Name_File)
{
    static int Counter = 1;

    char Temp_Str[11];
    itoa_k (Counter, Temp_Str);

    strcat(Name_File, Temp_Str);
    strcat(Name_File, ".txt");

    Counter++;
    return 0;
}

int Naming_Command_Dot (char* const Name_Command, char* const Name_File)
{
    strcat(Name_Command, Name_File);
    strcat(Name_Command, " -T png -o ");

    Name_File[5] = 'p';
    Name_File[6] = 'n';
    Name_File[7] = 'g';
    size_t Len = strlen (Name_File);
    Name_File[Len - 3] = 'p';
    Name_File[Len - 2] = 'n';
    Name_File[Len - 1] = 'g';
    strcat(Name_Command, Name_File);

    return 0;
}

int Dump_For_Graph     (const tree_k* const Tree, FILE* const file_graph)
{
    fprintf (file_graph, "digraph G\n"
                   "{\n"
                   "    node[shape = \"doubleoctagon\", style = \"filled\", fillcolor = \"red\"];\n"
                   "    edge[color = \"red\", style = \"bold\"];\n");
    fprintf (file_graph, "\n");

    #ifndef LIGHT_DUMP
        fprintf (file_graph, "    root [shape = invhouse, label = \"root = %p\", style = \"filled\", fillcolor = \"#%06x\"];\n", Tree->Root, Generate_Color (Tree->Root, 0x000000));
        fprintf (file_graph, "    root -> node_%lx [color = \"#%06x\"];\n", (uintptr_t) Tree->Root, Generate_Color (Tree->Root, 0x000000));
        fprintf (file_graph, "\n");
    #endif // LIGHT_DUMP

    if (Tree->Root != NULL && Tree->Root->Verification == ((uintptr_t) Tree->Root ^ Canary))
    {
        Dump_Node (Tree->Root, file_graph);
    }

    fprintf (file_graph, "}\n");
    return 0;
}

int Dump_Node          (const node_k* const Node, FILE* const file_graph)
{
    #ifndef LIGHT_DUMP
        if (Node->Type == Operation)
        {
            fprintf (file_graph, "    node_%lx [shape = Mrecord, label = <<TABLE BORDER = \"0\" CELLBORDER = \"1\" CELLSPACING = \"0\" CELLPADDING = \"4\" BGCOLOR = \"lightgrey\">\n"
                                "        <TR> <TD COLSPAN = \"2\" BGCOLOR = \"#%06x\"> <b>ptr</b> = %p </TD> </TR>\n"
                                "        <TR> <TD COLSPAN = \"2\" BGCOLOR = \"#%06x\"> <b>parent</b> = %p </TD> </TR>\n"
                                "        <TR> <TD COLSPAN = \"2\"> <b>ver</b> = %lx </TD> </TR>\n"
                                "        <TR> <TD BGCOLOR = \"lightgreen\"> <b>type</b> = %s </TD>\n"
                                "             <TD BGCOLOR = \"pink\"> <b>value</b> = %s </TD> </TR>\n"
                                "        <TR> <TD BGCOLOR = \"#%06x\"> <b>left</b> = %p </TD>\n"
                                "             <TD BGCOLOR = \"#%06x\"> <b>right</b> = %p </TD> </TR>\n"
                                "        <TR> <TD> <b>line</b> = %zu </TD>\n"
                                "             <TD> <b>column</b> = %ld </TD> </TR>\n"
                                "        </TABLE>>, style = \"filled\", fillcolor = \"lightgrey\"];\n\n", (uintptr_t) Node, Generate_Color (Node, 0x000000), Node, Generate_Color (Node->Parent, 0x000000), Node->Parent, Node->Verification, Name_Types_Arguments[Node->Type], Table_Operation[Node->Value].Classic_Name, Generate_Color (Node->Left, 0x000000), Node->Left, Generate_Color (Node->Right, 0x000000), Node->Right, Node->Line, Node->Column);
        }

        else if (Node->Type == Number)
        {
            fprintf (file_graph, "    node_%lx [shape = Mrecord, label = <<TABLE BORDER = \"0\" CELLBORDER = \"1\" CELLSPACING = \"0\" CELLPADDING = \"4\" BGCOLOR = \"lightgrey\">\n"
                                "        <TR> <TD COLSPAN = \"2\" BGCOLOR = \"#%06x\"> <b>ptr</b> = %p </TD> </TR>\n"
                                "        <TR> <TD COLSPAN = \"2\" BGCOLOR = \"#%06x\"> <b>parent</b> = %p </TD> </TR>\n"
                                "        <TR> <TD COLSPAN = \"2\"> <b>ver</b> = %lx </TD> </TR>\n"
                                "        <TR> <TD BGCOLOR = \"lightgreen\"> <b>type</b> = %s </TD>\n"
                                "             <TD BGCOLOR = \"pink\"> <b>value</b> = %d </TD> </TR>\n"
                                "        <TR> <TD BGCOLOR = \"#%06x\"> <b>left</b> = %p </TD>\n"
                                "             <TD BGCOLOR = \"#%06x\"> <b>right</b> = %p </TD> </TR>\n"
                                "        <TR> <TD> <b>line</b> = %zu </TD>\n"
                                "             <TD> <b>column</b> = %ld </TD> </TR>\n"
                                "        </TABLE>>, style = \"filled\", fillcolor = \"lightgrey\"];\n\n", (uintptr_t) Node, Generate_Color (Node, 0x000000), Node, Generate_Color (Node->Parent, 0x000000), Node->Parent, Node->Verification, Name_Types_Arguments[Node->Type], Node->Value, Generate_Color (Node->Left, 0x000000), Node->Left, Generate_Color (Node->Right, 0x000000), Node->Right, Node->Line, Node->Column);
        }

        else if (Node->Type == Name)
        {
            fprintf (file_graph, "    node_%lx [shape = Mrecord, label = <<TABLE BORDER = \"0\" CELLBORDER = \"1\" CELLSPACING = \"0\" CELLPADDING = \"4\" BGCOLOR = \"lightgrey\">\n"
                                "        <TR> <TD COLSPAN = \"2\" BGCOLOR = \"#%06x\"> <b>ptr</b> = %p </TD> </TR>\n"
                                "        <TR> <TD COLSPAN = \"2\" BGCOLOR = \"#%06x\"> <b>parent</b> = %p </TD> </TR>\n"
                                "        <TR> <TD COLSPAN = \"2\"> <b>ver</b> = %lx </TD> </TR>\n"
                                "        <TR> <TD BGCOLOR = \"lightgreen\"> <b>type</b> = %s </TD>\n"
                                "             <TD BGCOLOR = \"pink\"> <b>value</b> = %s </TD> </TR>\n"
                                "        <TR> <TD BGCOLOR = \"#%06x\"> <b>left</b> = %p </TD>\n"
                                "             <TD BGCOLOR = \"#%06x\"> <b>right</b> = %p </TD> </TR>\n"
                                "        <TR> <TD> <b>line</b> = %zu </TD>\n"
                                "             <TD> <b>column</b> = %ld </TD> </TR>\n"
                                "        </TABLE>>, style = \"filled\", fillcolor = \"lightgrey\"];\n\n", (uintptr_t) Node, Generate_Color (Node, 0x000000), Node, Generate_Color (Node->Parent, 0x000000), Node->Parent, Node->Verification, Name_Types_Arguments[Node->Type], Table_Name[Node->Value].Name_Object, Generate_Color (Node->Left, 0x000000), Node->Left, Generate_Color (Node->Right, 0x000000), Node->Right, Node->Line, Node->Column);
        }

        if (Node->Parent != NULL && Node->Parent->Verification == ((uintptr_t) (Node->Parent) ^ Canary))
        {
            fprintf (file_graph, "    node_%lx -> node_%lx [color = \"#%06x\"];\n", (uintptr_t) Node, (uintptr_t) Node->Parent, Generate_Color (Node->Parent, 0x000000));
        }
        else if (Node->Parent != NULL)
        {
            fprintf (file_graph, "    node_%lx -> node_%lx [label = \"Невозможный указатель parent\"];\n", (uintptr_t) Node, (uintptr_t) Node->Parent);
        }
    #endif // LIGHT_DUMP

    #ifdef LIGHT_DUMP
        if (Node->Type == Operation)
        {
            fprintf (file_graph, "    node_%lx [shape = ellipse, label = \"%s\", style = \"filled\", fillcolor = \"#FFD70080\"];\n\n", (uintptr_t) Node, Table_Operation[int(Node->Value)].Classic_Name);
        }

        else if (Node->Type == Number)
        {
            fprintf (file_graph, "    node_%lx [shape = Mrecord, label = \"%d\", style = \"filled\", fillcolor = \"lightblue\"];\n\n", (uintptr_t) Node, Node->Value);
        }

        else if (Node->Type == Name)
        {
            fprintf (file_graph, "    node_%lx [shape = record, label = \"%s\", style = \"filled\", fillcolor = \"lightgreen\"];\n\n", (uintptr_t) Node, Table_Name[int(Node->Value)].Name_Object);
        }
    #endif // LIGHT_DUMP

    if (Node->Left != NULL)
    {
        if (Node->Left->Verification == ((uintptr_t) (Node->Left) ^ Canary))
        {
            #ifndef LIGHT_DUMP
                fprintf (file_graph, "    node_%lx -> node_%lx [color = \"#%06x\"];\n", (uintptr_t) Node, (uintptr_t) Node->Left, Generate_Color (Node->Left, 0x000000));

                Dump_Node (Node->Left, file_graph);
            #endif // LIGHT_DUMP

            #ifdef LIGHT_DUMP
                if (Node->Left->Type == Operation)
                {
                    fprintf (file_graph, "    node_%lx -> node_%lx [color = \"#FFD70080\"];\n", (uintptr_t) Node, (uintptr_t) Node->Left);
                }

                else if (Node->Left->Type == Number)
                {
                    fprintf (file_graph, "    node_%lx -> node_%lx [color = \"lightblue\"];\n", (uintptr_t) Node, (uintptr_t) Node->Left);
                }

                else if (Node->Left->Type == Name)
                {
                   fprintf (file_graph, "    node_%lx -> node_%lx [color = \"lightgreen\"];\n", (uintptr_t) Node, (uintptr_t) Node->Left);
                }

                Dump_Node (Node->Left, file_graph);
            #endif // LIGHT_DUMP
        }

        else
        {
            fprintf (file_graph, "    node_%lx -> node_%lx [label = \"Невозможный указатель right\"];\n", (uintptr_t) Node, (uintptr_t) Node->Left);
        }
    }

    if (Node->Right != NULL)
    {
        if (Node->Right->Verification == ((uintptr_t) (Node->Right) ^ Canary))
        {
            #ifndef LIGHT_DUMP
                fprintf (file_graph, "    node_%lx -> node_%lx [color = \"#%06x\"];\n", (uintptr_t) Node, (uintptr_t) Node->Right, Generate_Color (Node->Right, 0x000000));

                Dump_Node (Node->Right, file_graph);
            #endif // LIGHT_DUMP

            #ifdef LIGHT_DUMP
                if (Node->Right->Type == Operation)
                {
                    fprintf (file_graph, "    node_%lx -> node_%lx [color = \"#FFD70080\"];\n", (uintptr_t) Node, (uintptr_t) Node->Right);
                }

                else if (Node->Right->Type == Number)
                {
                    fprintf (file_graph, "    node_%lx -> node_%lx [color = \"lightblue\"];\n", (uintptr_t) Node, (uintptr_t) Node->Right);
                }

                else if (Node->Right->Type == Name)
                {
                   fprintf (file_graph, "    node_%lx -> node_%lx [color = \"lightgreen\"];\n", (uintptr_t) Node, (uintptr_t) Node->Right);
                }

                Dump_Node (Node->Right, file_graph);
            #endif // LIGHT_DUMP
        }

        else
        {
            fprintf (file_graph, "    node_%lx -> node_%lx [label = \"Невозможный указатель right\"];\n", (uintptr_t) Node, (uintptr_t) Node->Right);
        }
    }

    return 0;
}

int Dump_For_Html      (const tree_k* const Tree, const char* const Name_File_Graph, const char* const Name_Function)
{
    FILE* file = fopen (Name_Log, "a");
    if (file == NULL)
    {
        printf ("%s:%d Error open logfile in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return There_Are_Errors;
    }

    fprintf (file, "<u>Dump after function</u> %s\n\n", Name_Function);

    int Number_Error = Tree_Error (Tree);
    if (Number_Error != 0)
    {
        printf ("%s:%d: Error in %s\n", __FILE__, __LINE__, __FUNCTION__);
        fprintf (file, "                          <b>%s</b>\n", Name_Tree_Error[Number_Error]);
    }

    fprintf (file, "TREE = %p\n", Tree);
    fprintf (file, "ROOT = %p\n", Tree->Root);
    fprintf (file, "SIZE = %zu\n", Tree->Size);
    fprintf (file, "\n");

    fprintf (file, "<img src = \"%s\">\n", Name_File_Graph);
    fprintf (file, "\n");

    Print_Separator_In_Log (200, file);
    fclose (file);

    #ifdef STOP_PROGRAMME
        return Number_Error;
    #endif // STOP_PROGRAMME

    return 0;
}



int    Delete_Subtree (node_k* Node)
{
    if (Node->Left != NULL)
    {
        Delete_Subtree (Node->Left);

        free (Node->Left);
        Node->Left = NULL;
    }

    if (Node->Right != NULL)
    {
        Delete_Subtree (Node->Right);

        free (Node->Right);
        Node->Right = NULL;
    }

    return 0;
}

size_t Size_Subtree   (const node_k* const Node)
{
    size_t Counter_Element = 1;

    if (Node->Left != NULL)
    {
        size_t A = Size_Subtree (Node->Left);

        Counter_Element += A;
    }

    if (Node->Right != NULL)
    {
        size_t B = Size_Subtree (Node->Right);

        Counter_Element += B;
    }

    return Counter_Element;
}

int    Set_Parents    (node_k* const Node, node_k* const Parent)
{
    if (Node == NULL)
    {
        return 0;
    }

    Node->Parent = Parent;
    Node->Verification = (uintptr_t) (Node) ^ Canary;


    Set_Parents (Node->Left, Node);

    Set_Parents (Node->Right, Node);

    return 0;
}



int Copy_File_In_Buffer     (char** const Buffer)
{
    struct stat Data_File = {};

    if (stat (Code_txt, &Data_File) != 0)
    {
        printf ("%s:%d: Error stat in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return There_Are_Errors;
    }

    off_t Size_File  = Data_File.st_size;

    int File_Equation = open (Code_txt, O_RDONLY);
    if (File_Equation == -1)
    {
        printf ("%s:%d: Error open file with base data in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return There_Are_Errors;
    }

    *Buffer = (char*) calloc (size_t (Size_File + 1), sizeof (char));
    if (*Buffer == NULL)
    {
        printf ("%s:%d: Error allocation memory for buffer in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return There_Are_Errors;
    }

    if (read (File_Equation, *Buffer, size_t (Size_File)) < Size_File)
    {
        printf ("%s:%d: Error read file base data in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return There_Are_Errors;
    }

    close (File_Equation);

    return 0;
}

int Start_Logfile           ()
{
    FILE* file_html = fopen (Name_Log, "w");
    if (file_html == NULL)
    {
        printf ("%s:%d: Error open logfile in %s\n", __FILE__, __LINE__, __FUNCTION__);
        return There_Are_Errors;
    }

    fprintf (file_html, "<pre>\n\n");

    Print_Separator_In_Log (200, file_html);

    fclose (file_html);

    return 0;
}

int Print_Separator_In_Log  (const size_t Len_Separator, FILE* const file_html)
{
    for (size_t i = 0; i < Len_Separator / 2; i++)
    {
        fprintf (file_html, "+=");
    }

    fprintf (file_html, "\n\n");

    return 0;
}

int Reverse_Str             (char* const Str)
{
    size_t i = 0;
    size_t j = strlen (Str) - 1;

    while (i < j)
    {
        char Symbol = Str[i];
        Str[i] = Str[j];
        Str[j] = Symbol;
        i++;
        j--;
    }

    return 0;
}

char* itoa_k                (int Number, char* const Str)
{
    size_t i = 0;

    if (Number == 0)
    {
        Str[i] = '0';
        i++;

        Str[i] = '\0';

        return Str;
    }

    while (Number != 0)
    {
        int Rem = Number % 10;

        Str[i] = char (Rem) + '0';
        i++;

        Number = Number / 10;
    }

    Str[i] = '\0';

    Reverse_Str (Str);

    return Str;
}

int Count_Digits            (int Number)
{
    int Count = 0;

    if (Number == 0)
    {
        return 1;
    }

    if (Number < 0)
    {
        Number = Number * (-1);
    }

    while (Number != 0)
    {
        Number /= 10;
        Count++;
    }

    return Count;
}

unsigned int Generate_Color (const void* const Ptr, const unsigned int Color_Text)
{
    if (Ptr == NULL)
    {
        return 0xD3D3D3;
    }

    unsigned int Color = Hash_Pointer (Ptr) & 0xFFFFFF;

    if (Calculate_Contrast (Color, Color_Text) < Minimum_Contrast_Ratio)
    {
        unsigned int Reverse_Color = (~Color) & 0xFFFFFF;
        return Reverse_Color;
    }

    return Color;
}

unsigned int Hash_Pointer   (const void* const Ptr)
{
    uintptr_t Ptr_Value = (uintptr_t) Ptr;

    unsigned int Hash = 5381;

    unsigned char *Byte_Ptr = (unsigned char *) &Ptr_Value;
    size_t Pointer_Size = sizeof(Ptr_Value);

    for (size_t i = 0; i < Pointer_Size; i++)
    {
        Hash = ((Hash << 7) + Hash) + Byte_Ptr[i];
    }

    return Hash;
}

double Calculate_Contrast   (unsigned int Color, unsigned int Color_Text)
{
    double r_1 = ((Color >> 16) & 0xFF) / 255.0;
    double g_1 = ((Color >> 8) & 0xFF) / 255.0;
    double b_1 = (Color & 0xFF) / 255.0;
    double luminance_1 = 0.2126 * r_1 + 0.7152 * g_1 + 0.0722 * b_1;

    double r_2 = ((Color_Text >> 16) & 0xFF) / 255.0;
    double g_2 = ((Color_Text >> 8) & 0xFF) / 255.0;
    double b_2 = (Color_Text & 0xFF) / 255.0;
    double luminance_2 = 0.2126 * r_2 + 0.7152 * g_2 + 0.0722 * b_2;

    return (fmax(luminance_1, luminance_2) + 0.05) / (fmin(luminance_1, luminance_2) + 0.05);
}

bool Cyrillic_Symbol        (const char* const Str)
{
    unsigned char c1 = (unsigned char) Str[0];
    unsigned char c2 = (unsigned char) Str[1];

    if (Str[1] == '\0')
    {
        return false;
    }

    if (c1 == 0xD0)
    {
        return (c2 >= 0x90 && c2 <= 0xBF);
    }
    else if (c1 == 0xD1)
    {
        return (c2 >= 0x80 && c2 <= 0x8F);
    }

    return false;
}

size_t Count_Cyrillic       (const char* const Str, const char* const Str_Stop)
{
    size_t i = 0;
    size_t Counter = 0;

    if (Str_Stop < Str)
    {
        printf ("%s:%d: Error use function %s\n", __FILE__, __LINE__, __FUNCTION__);
        return 0;
    }

    while (&(Str[i]) != Str_Stop)
    {
        if ((unsigned char) Str[i] > 128)
        {
            Counter++;
            i++;
        }

        i++;
    }

    return Counter;
}

size_t strlen_k             (const unsigned char* const Str)
{
    size_t i = 0;
    size_t Counter = 0;

    while ( Str[i] != '\0')
    {
        i++;

        if (Str[i] < 128)
        {
            Counter++;
        }
    }

    return (i + Counter) / 2;
}
