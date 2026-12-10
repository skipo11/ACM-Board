#include "MatrixGraph.h"
#include "Queue.h"
#include "fstream"
#include <iostream>

MatrixGraph::MatrixGraph()
{
    for(int i=0;i<MAX;i++)
    {
        for(int j=0;j<MAX;j++)
        {
            mat[i][j]=INF;
        }
    }
}

bool MatrixGraph::addVertex(const std::string &name)
{
    int i=newVertex(name);
    if(i==-1) return false;

    for(int k=0;k<number;k++)
    {
        mat[i][k]=mat[k][i]=INF;
    }
    mat[i][i]=0;
    return true;
}
void MatrixGraph::delVertex(const std::string &c) //删除
{
    int i=indexOf(c);
    if(i==-1) return;

    int last=number-1;

    if(i!=last)
    {
        cities[i]=cities[last]; //与最后一个轮换
        for(int k=0;k<number;k++) 
        {
            mat[i][k]=mat[last][k];
            mat[k][i]=mat[k][last];
        }
    }
    for(int k=0;k<number;k++)
    {
        mat[last][k]=INF;
        mat[k][last]=INF;
    }
    mat[i][i]=0;
    number--;
}
void MatrixGraph::showNeighbors(const std::string &c) const //展示邻居
{
    int i=indexOf(c);
    if(i==-1) 
    {
        std::cout<<"城市不存在\n";
        return;
    }
    std::cout<<c<<"的邻居:"; int cnt=0;
    for(int k=0;k<number;k++)
    {
        if(k==i) continue; //跳过自己
        if(mat[i][k]!=INF) 
        {
            std::cout<<cities[k].getName()<<"("<<mat[i][k]<<")"<<" ";
            cnt++;
        }
    }
    if(cnt==0) std::cout<<"无";
    std::cout<<"\n";
}

void MatrixGraph::addEdge(const std::string &a,const std::string &b,int dist) //加边
{
    int ia=indexOf(a),ib=indexOf(b);
    if(ia==-1||ib==-1) return;
    mat[ia][ib]=dist;
    mat[ib][ia]=dist;
}
void MatrixGraph::delEdge(const std::string &a,const std::string &b) //删边
{
    int ia=indexOf(a),ib=indexOf(b);
    if(ia==-1||ib==-1) return;
    mat[ia][ib]=mat[ib][ia]=INF;
}
int MatrixGraph::getWeight(const std::string &a,const std::string &b) const //找距离
{
    int ia=indexOf(a),ib=indexOf(b);
    if(ia==-1||ib==-1) return -1;
    return (mat[ia][ib]==INF? -1:mat[ia][ib]);
}

void MatrixGraph::dfsFrom(int u,bool *visited) const //用局部数组,递归时传递
{
    visited[u]=true; std::cout<<cities[u].getName()<<" ";
    for(int v=0;v<number;v++)
    {
        if(v==u) continue;
        if(!visited[v]&&mat[u][v]!=INF)
        {
            dfsFrom(v,visited);
        }
    }
}
void MatrixGraph::dfs(const std::string &start) const  
{
    int s=indexOf(start);
    if(s==-1) return;

    bool visited[MAX]={false};
    dfsFrom(s,visited);
    std::cout<<"\n";
}
void MatrixGraph::bfs(const std::string &start) const 
{
    int s=indexOf(start);
    if(s==-1) return;
    bool visited[MAX]={false};
    Queue q;
    visited[s]=true; q.enqueue(s);
    while(!q.isEmpty())
    {
        int u; q.dequeue(u); std::cout<<cities[u].getName()<<" ";
        for(int v=0;v<number;v++)
        {
            if(v==u) continue;
            if(!visited[v]&&mat[u][v]!=INF)
            {
                q.enqueue(v);
                visited[v]=true;
            }
        }
    }
    std::cout<<"\n";
}
void MatrixGraph::shortestPath(const std::string &a,const std::string &b) const  //最短路-朴素Dijkstra O(n2)
{
    int s=indexOf(a),t=indexOf(b);
    if(s==-1||t==-1) {std::cout<<"城市不存在\n"; return;}
    if(s==t) {std::cout<<a<<"到"<<b<<"距离 0\n"; return;}

    int dist[MAX];
    bool used[MAX];

    for(int i=0;i<number;i++)
    {
        dist[i]=INF;
        used[i]=false;
    }

    dist[s]=0;

    for(int v=0;v<number;v++)
    {
        int u=-1;
        for(int i=0;i<number;i++)
        {
            if(!used[i]&&(u==-1||dist[i]<dist[u])) u=i;
        }
        if(u==-1||dist[u]==INF) break;
        used[u]=true;

        for(int v=0;v<number;v++)
        {
            if(v==u||mat[u][v]==INF) continue;
            if(dist[u]+mat[u][v]<dist[v]) dist[v]=dist[u]+mat[u][v];
        }
    }

    if(dist[t]==INF) std::cout<<a<<"到"<<b<<"不通\n";
    else std::cout<<a<<"到"<<b<<"最短 "<<dist[t]<<"\n";
}

//计数
int MatrixGraph::edgeCount() const 
{
    int cnt=0;
    for(int i=0;i<number;i++)
    {
        for(int j=i+1;j<number;j++)
        {
            if(mat[i][j]!=INF) cnt++;
        }
    }
    return cnt;
}


//文件操作
bool MatrixGraph::save(const std::string &dir) const
{
    //存城市
    std::string cp=dir+"/cities.txt"; //拼路径
    
    std::ofstream fc(cp.c_str());
    if(!fc.is_open()) return false;

    for(int i=0;i<number;i++) fc<<cities[i].getName()<<"\n";
    fc.close();

    //存边
    std::string ep=dir+"/edges.txt"; //拼路径

    std::ofstream fe(ep.c_str());
    if(!fe.is_open()) return false;

    for(int i=0;i<number;i++)
    {
        for(int j=i+1;j<number;j++)
        {
            if(mat[i][j]==INF) continue;
            fe<<cities[i].getName()<<" "<<cities[j].getName()<<" "<<mat[i][j]<<"\n";
        }
    }
    fe.close();
    return true;
}
bool MatrixGraph::load(const std::string &dir) 
{
    clear(); //清空

    //读城市
    std::ifstream fc((dir+"/cities.txt").c_str());
    if(!fc.is_open()) return false;
    std::string name;
    while(std::getline(fc,name))
    {
        if(name.empty()) continue;
        addVertex(name);
    }
    fc.close();

    //读边
    std::ifstream fe((dir+"/edges.txt").c_str());
    if(!fe.is_open()) return false;
    
    std::string a,b; int w;
    while(fe>>a>>b>>w)
    {
        addEdge(a,b,w);
    }
    fe.close();
    return true;
}

void MatrixGraph::show() const 
{
    std::cout<<"\n----邻接矩阵----\n";
    std::cout<<"\t"; //制表符空一格

    for(int i=0;i<number;i++) std::cout<<cities[i].getName()<<"\t";
    std::cout<<"\n";

    for(int i=0;i<number;i++)
    {
        std::cout<<cities[i].getName()<<"\t";
        for(int j=0;j<number;j++) 
        {
            if(mat[i][j]==INF) std::cout<<"-\t";
            else std::cout<<mat[i][j]<<"\t";
        }
        std::cout<<"\n";
    }

    std::cout<<"顶点数:"<<number<<" 边数:"<<edgeCount()<<"\n";
}
