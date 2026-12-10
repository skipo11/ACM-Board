#ifndef QUEUE_H //头文件保护
#define QUEUE_H

const int MAXN=105;
class Queue
{
private:
    int data[MAXN];
    int front;
    int rear; //指向队尾的下一个元素
public:
    Queue();
    void clear();
    bool isEmpty() const;
    bool isFull() const;
    bool enqueue(int v); //入队
    bool dequeue(int &v); //出队
    int size() const;
};


#endif