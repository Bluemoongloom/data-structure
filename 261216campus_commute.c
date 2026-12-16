#include <stdio.h>
#include <stdlib.h>

// 定义一个足够大的值表示“无穷大”（即不可达）
// 避免使用 INT_MAX，防止执行 dp[t-1][u] + w 时发生整数溢出
#define INF 1000000000

// 定义结构体，用来存储每一条校车路线（图中的有向边）
typedef struct {
    int from; // 起始校区
    int to;   // 目标校区
    int cost; // 所需路费
} Edge;

// 【修复点】重命名为 get_min，避开 Windows/MSVC 下 stdlib.h 自带的 min 宏冲突
int get_min(int a, int b) {
    return a < b ? a : b;
}

int main() {
    int n, k, dest, src;
    // 读取第一行：总校区数 n，最多中转校区数 k，目标校区 dest，起始校区 src
    if (scanf("%d %d %d %d", &n, &k, &dest, &src) != 4) {
        return 0;
    }

    int m;
    // 读取第二行：共有 m 条校车路线
    if (scanf("%d", &m) != 1) {
        return 0;
    }

    // 动态分配数组存储 m 条路线信息
    Edge *edges = (Edge *)malloc(sizeof(Edge) * (m > 0 ? m : 1));
    if (edges == NULL) {
        return 1;
    }

    for (int i = 0; i < m; i++) {
        scanf("%d %d %d", &edges[i].from, &edges[i].to, &edges[i].cost);
    }

    // 最多经过 k 个中转站，等价于最多乘坐 k + 1 次校车
    int max_flights = k + 1;

    // dp[t][i] 表示：恰好乘坐 t 次校车到达校区 i 的最少费用
    int dp[75][75];

    // 1. 初始化 DP 数组：所有状态默认设为不可达（INF）
    for (int t = 0; t <= max_flights; t++) {
        for (int i = 0; i < n; i++) {
            dp[t][i] = INF;
        }
    }

    // 2. 边界条件：乘坐 0 次校车时，就在起始校区 src，费用为 0
    dp[0][src] = 0;

    // 3. 状态转移：枚举乘坐校车的次数 t（从 1 次到 k + 1 次）
    for (int t = 1; t <= max_flights; t++) {
        for (int j = 0; j < m; j++) {
            int u = edges[j].from;
            int v = edges[j].to;
            int w = edges[j].cost;

            // 如果前 t-1 次乘车能到达 u，则尝试通过当前路线更新到达 v 的最小费用
            if (dp[t - 1][u] != INF) {
                dp[t][v] = get_min(dp[t][v], dp[t - 1][u] + w);
            }
        }
    }

    // 4. 统计最终答案：在最多乘坐 k + 1 次校车的范围内，找到达 dest 的最小费用
    int ans = INF;
    for (int t = 1; t <= max_flights; t++) {
        ans = get_min(ans, dp[t][dest]);
    }

    // 5. 输出结果
    if (ans == INF) {
        printf("-1\n");
    } else {
        printf("%d\n", ans);
    }

    // 释放动态分配的内存
    free(edges);
    return 0;
}