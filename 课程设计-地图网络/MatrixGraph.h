#ifndef MATRIXGRAPH_H
#define MATRIXGRAPH_H

#include "Graph.h"
class MatrixGraph: public Graph
{
private:
   int mat[MAX][MAX];
   void dfsFrom(int u,bool *visited) const; //用局部数组,递归时传递
public:
    MatrixGraph();

    bool addVertex(const std::string &name) override;
    void delVertex(const std::string &c) override; //删除
    void showNeighbors(const std::string &c) const override; //展示邻居

    void addEdge(const std::string &a,const std::string &b,int dist) override; //加边
    void delEdge(const std::string &a,const std::string &b) override; //删边
    int getWeight(const std::string &a,const std::string &b) const override; //找距离

    void dfs(const std::string &start) const override; 
    void bfs(const std::string &start) const override;
    void shortestPath(const std::string &a,const std::string &b) const override; //最短路

    //计数
    int edgeCount() const override;


    //文件操作
    bool save(const std::string &dir) const override;
    bool load(const std::string &dir) override;

    void show() const override;

};

#endif