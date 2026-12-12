#ifndef STACK_H
#define STACK_H

const int stack_size = 20;

struct hop {
    int packet_id = 0;
    int from = 0;
    int to = 0;
};

hop stack_array[stack_size];
int Top = -1;

bool stackIsEmpty() {
    return Top == -1;
}

bool stackIsFull() {
    return Top == stack_size - 1;
}

int stackSize() {
    return Top + 1;
}

bool push(hop h) {
    if (stackIsFull())
        return false;
    Top++;
    stack_array[Top] = h;
    return true;
}

bool pop() {
    if (stackIsEmpty())
        return false;
    Top--;
    return true;
}

bool top(hop& h) {
    if (stackIsEmpty())
        return false;
    h = stack_array[Top];
    return true;
}

#endif
