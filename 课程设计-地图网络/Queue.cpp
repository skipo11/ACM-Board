#include "Queue.h"

Queue::Queue()
{
    front=rear=0;
}
void Queue::clear()
{
    front=rear=0;
}
bool Queue::isEmpty() const
{
    return front==rear;
}
bool Queue::isFull() const
{
    return (rear+1)%MAXN==front;
}
bool Queue::enqueue(int v) //入队
{
    if(isFull()) return false;
    data[rear]=v;
    rear=(rear+1)%MAXN;
    return true;
}
bool Queue::dequeue(int &v) //出队
{
    if(isEmpty()) return false;
    v=data[front];
    front=(front+1)%MAXN;
    return true;
}
int Queue::size() const
{
    return (rear-front+MAXN)%MAXN;
}