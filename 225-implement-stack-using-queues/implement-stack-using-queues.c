
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int q[100];
    int front, rear, size;
} MyStack;

MyStack* myStackCreate() {
    MyStack* obj = malloc(sizeof(MyStack));
    obj->front = 0;
    obj->rear = -1;
    obj->size = 0;
    return obj;
}

void enqueue(MyStack* obj, int x) {
    obj->rear = (obj->rear + 1) % 100;
    obj->q[obj->rear] = x;
    obj->size++;
}

int dequeue(MyStack* obj) {
    int x = obj->q[obj->front];
    obj->front = (obj->front + 1) % 100;
    obj->size--;
    return x;
}

void myStackPush(MyStack* obj, int x) {
    int n = obj->size;

    enqueue(obj, x);

    for (int i = 0; i < n; i++) {
        enqueue(obj, dequeue(obj));
    }
}

int myStackPop(MyStack* obj) {
    return dequeue(obj);
}

int myStackTop(MyStack* obj) {
    return obj->q[obj->front];
}

bool myStackEmpty(MyStack* obj) {
    return obj->size == 0;
}

void myStackFree(MyStack* obj) {
    free(obj);
}
