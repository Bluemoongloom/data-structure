#include <stdio.h>
#include <stdlib.h>

// 定义最大顶点数，根据题目数据规模 1 <= n <= 200000 设定
#define MAXN 200005

// parent[i] 用于存储节点 i 的父节点编号
int parent[MAXN];

/**
 * 并查集初始化函数
 * 初始状态下，每个顶点各自独立成一个连通分量，父节点设为自己
 * @param n 顶点总数
 */
void init(int n) {
    for (int i = 0; i < n; i++) {
        parent[i] = i;
    }
}

/**
 * 查找根节点函数（带路径压缩优化）
 * 通过递归找到节点 x 所在集合的根节点，并将沿途所有节点直接挂在根节点下，
 * 从而极大降低树的高度，使后续查询接近 O(1) 时间复杂度。
 * @param x 要查询的节点
 * @return 节点 x 所在集合的根节点
 */
int find(int x) {
    if (parent[x] != x) {
        // 递归查找根节点，并顺便将当前节点的父节点直接更新为根节点（路径压缩）
        parent[x] = find(parent[x]);
    }
    return parent[x];
}

/**
 * 合并集合函数
 * 将节点 x 和节点 y 所在的两个集合合并为一个集合（表示两顶点之间连通）
 * @param x 边的其中一个端点
 * @param y 边的另一个端点
 */
void unite(int x, int y) {
    int rootX = find(x); // 找到 x 的根节点
    int rootY = find(y); // 找到 y 的根节点
    
    // 如果两者的根节点不同，说明它们原本不在同一个连通分量中
    if (rootX != rootY) {
        // 将其中一个根节点的父节点指向另一个根节点，完成合并
        parent[rootX] = rootY;
    }
}

int main() {
    int n, m, source, destination;
    
    // 1. 读取第一行输入：顶点数 n，边数 m，起点 source，终点 destination
    if (scanf("%d %d %d %d", &n, &m, &source, &destination) != 4) {
        return 0;
    }
    
    // 2. 初始化并查集
    init(n);
    
    // 3. 循环读取接下来的 m 条边，并将每条边的两个端点进行合并
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        unite(u, v); // u 和 v 之间有双向边，说明它们连通，合并它们的集合
    }
    
    // 4. 判断起点和终点是否连通
    // 如果它们的根节点相同，说明处于同一个连通分量中，存在有效路径
    if (find(source) == find(destination)) {
        printf("true\n");
    } else {
        printf("false\n");
    }
    
    return 0;
}