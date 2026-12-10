#include "Graph.h"
#include <iostream>
#include <string>


int Graph:: newVertex(const std::string &name)
{
    if(number==MAX) return -1;
    if(indexOf(name)!=-1) return -1;
    cities[number]=City(nextId,name);
    nextId++;
    number++;
    return number-1;
}

Graph::Graph()
{
    number=0;
    nextId=1;
}

Graph::~Graph(){}

const City &Graph::getVertex(int i) const //展示信息
{
    return cities[i];
} 
int Graph::indexOf(const std::string &name) const //取下标
{
    for(int i=0;i<number;i++)
    {
        std::string now=cities[i].getName();
        if(now==name) return i;
    }
    return -1;
} 
int Graph::CityCount() const
{
    return number;
} 

bool Graph::isFull() const//判满
{
    return number>=MAX;
} 
void Graph::clear()//清空
{
    nextId=1;
    number=0;
} 