
#include <stdlib.h>
#include <limits.h>

typedef struct {
    int stack[30000];
    int minStack[30000];
    int top;
    int minTop;
} MinStack;

MinStack* minStackCreate() {
    MinStack* obj = malloc(sizeof(MinStack));
    obj->top = -1;
    obj->minTop = -1;
    return obj;
}

void minStackPush(MinStack* obj, int val) {
    obj->stack[++obj->top] = val;

    if (obj->minTop == -1 || val <= obj->minStack[obj->minTop])
        obj->minStack[++obj->minTop] = val;
}

void minStackPop(MinStack* obj) {
    int val = obj->stack[obj->top--];

    if (val == obj->minStack[obj->minTop])
        obj->minTop--;
}

int minStackTop(MinStack* obj) {
    return obj->stack[obj->top];
}

int minStackGetMin(MinStack* obj) {
    return obj->minStack[obj->minTop];
}

void minStackFree(MinStack* obj) {
    free(obj);
}
