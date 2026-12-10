#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <iomanip>
#include <string>
#include "City.h"
#include "MatrixGraph.h"
//.\build.bat 运行办法
//按 Ctrl+Shift+P → 输 Run Build Task → 回车
int main()
{
    system("chcp 65001>nul"); //转UTF-8编码，避免中文乱码
    std::cout << "===== 1. 添加城市 =====\n";
    MatrixGraph g;
    const char *names[] = {"北京","上海","广州","南京","杭州","西安","乌鲁木齐"};
    for (const char *n : names)
        std::cout << "  添加 " << n << " : " << (g.addVertex(n) ? "成功" : "失败") << "\n";
    std::cout << "  重复添加 北京 : " << (g.addVertex("北京") ? "成功" : "失败") << "\n";
    std::cout << "  当前城市数: " << g.CityCount() << "\n";

    std::cout << "\n===== 2. 添加路线 =====\n";
    struct E { const char *a, *b; int w; };
    E edges[] = {
        {"北京","上海",1200}, {"上海","广州",1450},
        {"上海","南京",300},  {"南京","杭州",200},
        {"北京","西安",1100},
    };
    for (const E &e : edges) {
        g.addEdge(e.a, e.b, e.w);
        std::cout << "  " << e.a << " - " << e.b << " : " << e.w << "\n";
    }
    std::cout << "  边数: " << g.edgeCount() << "\n";

    std::cout << "\n===== 3. 查询 =====\n";
    std::cout << "  北京-上海 = " << g.getWeight("北京","上海") << "\n";
    std::cout << "  北京-杭州 = " << g.getWeight("北京","杭州") << " (无直达边)\n";
    std::cout << "  北京-火星 = " << g.getWeight("北京","火星") << " (城市不存在)\n";
    g.showNeighbors("上海");
    g.showNeighbors("乌鲁木齐");

    std::cout << "\n===== 4. 邻接矩阵 =====\n";
    g.show();

    std::cout << "\n===== 5. 遍历 =====\n";
    std::cout << "  DFS 北京: "; g.dfs("北京");
    std::cout << "  BFS 北京: "; g.bfs("北京");
    std::cout << "  DFS 乌鲁木齐(孤立): "; g.dfs("乌鲁木齐");
    std::cout << "  DFS 火星(不存在): "; g.dfs("火星");

    std::cout << "\n===== 6. 最短路径 =====\n";
    g.shortestPath("北京","杭州");
    g.shortestPath("乌鲁木齐","北京");
    g.shortestPath("北京","北京");

    std::cout << "\n===== 7. 删除路线 上海-南京 =====\n";
    g.delEdge("上海","南京");
    std::cout << "  边数: " << g.edgeCount() << "\n";
    g.shortestPath("北京","杭州");

    std::cout << "\n===== 8. 删除城市 上海 =====\n";
    g.delVertex("上海");
    std::cout << "  城市数: " << g.CityCount() << "，边数: " << g.edgeCount() << "\n";
    g.show();
    g.shortestPath("北京","广州");

    std::cout << "\n===== 9. 保存 / 读取 =====\n";
    std::cout << "  save: " << (g.save("data") ? "成功" : "失败") << "\n";
    MatrixGraph h;
    std::cout << "  load: " << (h.load("data") ? "成功" : "失败") << "\n";
    std::cout << "  读回 城市数 " << h.CityCount() << "，边数 " << h.edgeCount() << "\n";
    std::cout << "  DFS 北京: "; h.dfs("北京");
    return 0;
    

}