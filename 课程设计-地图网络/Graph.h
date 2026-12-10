#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include "City.h"
const int MAX=50;
const int INF=0x3f3f3f3f;
class Graph
{
protected:
    City cities[MAX];
    int number;
    int nextId;
    int newVertex(const std::string &name); //增加
public:
    Graph();
    virtual ~Graph();

    virtual bool addVertex(const std::string &name)=0;
    virtual void delVertex(const std::string &c)=0; //删除
    const City &getVertex(int i) const; //展示信息
    int indexOf(const std::string &name) const; //取下标
    virtual void showNeighbors(const std::string &c) const=0; //展示邻居

    virtual void addEdge(const std::string &a,const std::string &b,int dist)=0; //加边
    virtual void delEdge(const std::string &a,const std::string &b)=0; //删边

    virtual int getWeight(const std::string &a,const std::string &b) const=0; //找距离

    virtual void dfs(const std::string &start) const=0; 
    virtual void bfs(const std::string &start) const=0;

    virtual void shortestPath(const std::string &a,const std::string &b) const=0; //最短路

    //计数
    int CityCount() const;
    virtual int edgeCount() const=0;

    bool isFull() const;//判满
    void clear();//清空

    //文件操作
    virtual bool save(const std::string &dir) const=0;
    virtual bool load(const std::string &dir)=0;

    //展示
    virtual void show() const=0;

};

#endif