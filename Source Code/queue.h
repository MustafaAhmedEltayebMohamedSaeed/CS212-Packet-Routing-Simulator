#ifndef QUEUE_H
#define QUEUE_H

const int queue_size = 10;

int queue_array[queue_size];
int front = -1;
int rear = -1;

bool queueIsEmpty() {
    return front == -1;
}

bool queueIsFull() {
    return (rear + 1) % queue_size == front;
}

int queueSize() {
    if (queueIsEmpty())
        return 0;
    return (rear - front + queue_size) % queue_size + 1;
}

bool enqueue(int x) {
    if (queueIsFull())
        return false;
    if (queueIsEmpty()) {
        front = 0;
        rear = 0;
    } else {
        rear = (rear + 1) % queue_size;
    }
    queue_array[rear] = x;
    return true;
}

bool dequeue(int& x) {
    if (queueIsEmpty())
        return false;
    x = queue_array[front];
    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % queue_size;
    }
    return true;
}

int peek() {
    if (queueIsEmpty())
        return -1;
    return queue_array[front];
}

int getrear() {
    if (queueIsEmpty())
        return -1;
    return queue_array[rear];
}

#endif
