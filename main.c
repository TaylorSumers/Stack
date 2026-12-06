#include <stdio.h>
#include <stdlib.h>
#include "stack.h"


int main(void){
    int values[3] = {1, 2, 3};
    Stack stk = {};
    StackCtor(&stk, values, sizeof(values) / sizeof(values[0]), "stk", __FILE__, __func__, __LINE__);
    StackDump(&stk, __FILE__, __func__, WITH_ELEMENTS);
    StackPush(&stk, 4);
    StackDump(&stk, __FILE__, __func__, WITH_ELEMENTS);
    StackPop(&stk);
    StackDump(&stk, __FILE__, __func__, WITH_ELEMENTS);
    StackDtor(&stk);
}