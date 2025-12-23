struct node_k
{
    unsigned long Verification;
    int Type;
    int Value;
    node_k* Left;
    node_k* Right;
    node_k* Parent;
    size_t Line;
    long int Column;
};

struct tree_k
{
    size_t Size;
    node_k* Root;
};

const int There_Are_Errors =           -2902;
const int Canary           =            2108;
