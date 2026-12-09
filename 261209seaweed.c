#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAXN 100005

// 1. 定义最小堆中的元素结构体（代表一对相邻元素）
typedef struct {
    long long sum; // 相邻两元素的和（注意：数值范围可能超过 int，必须用 long long）
    int u;         // 左侧元素的原始下标
    int v;         // 右侧元素的原始下标
} HeapNode;

// 最小堆数组及当前大小（最多产生约 3*N 次入堆操作，开 4*MAXN 空间足够）
HeapNode heap[MAXN * 4];
int heapSize = 0;

// 比较函数：判断节点 a 是否应该排在节点 b 前面
// 规则：和小的优先；若和相等，最靠左（左下标 u 小）的优先
bool isSmaller(HeapNode a, HeapNode b) {
    if (a.sum != b.sum) {
        return a.sum < b.sum;
    }
    return a.u < b.u;
}

// 最小堆：入堆操作
void push(long long sum, int u, int v) {
    int i = ++heapSize;
    HeapNode node = {sum, u, v};
    // 上浮调整
    while (i > 1) {
        int parent = i >> 1;
        if (isSmaller(node, heap[parent])) {
            heap[i] = heap[parent];
            i = parent;
        } else {
            break;
        }
    }
    heap[i] = node;
}

// 最小堆：弹出堆顶操作
HeapNode pop() {
    HeapNode top = heap[1];
    HeapNode last = heap[heapSize--];
    int i = 1;
    // 下沉调整
    while ((i << 1) <= heapSize) {
        int child = i << 1;
        // 选择左右孩子中更小的那个
        if (child + 1 <= heapSize && isSmaller(heap[child + 1], heap[child])) {
            child++;
        }
        if (isSmaller(heap[child], last)) {
            heap[i] = heap[child];
            i = child;
        } else {
            break;
        }
    }
    heap[i] = last;
    return top;
}

// 数组模拟双向链表所需的全局数组
long long val[MAXN];   // 存储每个节点当前的美味程度（可能累加变大，用 long long）
int leftIdx[MAXN];     // 记录当前节点左侧相邻存活节点的下标，-1 表示无
int rightIdx[MAXN];    // 记录当前节点右侧相邻存活节点的下标，-1 表示无
bool removed[MAXN];    // 标记节点是否已被合并淘汰

int main() {
    int n;
    // 读取海藻数量
    if (scanf("%d", &n) != 1) {
        return 0;
    }

    // 读取每条海藻的初始美味程度，并初始化双向链表
    for (int i = 0; i < n; i++) {
        scanf("%lld", &val[i]);
        leftIdx[i] = i - 1;
        rightIdx[i] = (i == n - 1) ? -1 : i + 1;
        removed[i] = false;
    }

    // 如果只有 0 或 1 条海藻，天然非递减，无需任何操作
    if (n <= 1) {
        printf("0\n");
        return 0;
    }

    // 统计初始状态下相邻逆序对的数量（即满足 val[i] > val[i+1] 的个数）
    int badCount = 0;
    for (int i = 0; i < n - 1; i++) {
        if (val[i] > val[i + 1]) {
            badCount++;
        }
        // 将所有初始相邻对加入最小堆
        push(val[i] + val[i + 1], i, i + 1);
    }

    int ops = 0; // 记录操作次数

    // 只要还存在逆序对，就继续执行合并操作
    while (badCount > 0 && heapSize > 0) {
        HeapNode cur = pop();
        int u = cur.u;
        int v = cur.v;

        // 【懒删除校验】过滤掉已经失效的旧状态：
        // 1. u 或 v 已经被合并删除
        // 2. u 和 v 之间插入或删除过其他元素，不再相邻
        // 3. u 或 v 的值在后续合并中发生了变化，导致和与入堆时不一致
        if (removed[u] || removed[v] || rightIdx[u] != v || val[u] + val[v] != cur.sum) {
            continue;
        }

        // 找到合法的目标相邻对 (u, v)，执行合并操作
        ops++;

        int prev = leftIdx[u];  // u 左边的节点
        int next = rightIdx[v]; // v 右边的节点

        // 1. 扣除合并前这几个局部位置原本存在的逆序对贡献
        if (prev != -1 && val[prev] > val[u]) {
            badCount--;
        }
        if (val[u] > val[v]) {
            badCount--;
        }
        if (next != -1 && val[v] > val[next]) {
            badCount--;
        }

        // 2. 执行节点合并：将 v 的值累加到 u 上，并在链表中逻辑删除 v
        val[u] += val[v];
        removed[v] = true;
        rightIdx[u] = next;
        if (next != -1) {
            leftIdx[next] = u;
        }

        // 3. 加上合并后新相邻关系产生的逆序对贡献，并将新相邻对入堆
        if (prev != -1) {
            if (val[prev] > val[u]) {
                badCount++;
            }
            push(val[prev] + val[u], prev, u);
        }
        if (next != -1) {
            if (val[u] > val[next]) {
                badCount++;
            }
            push(val[u] + val[next], u, next);
        }
    }

    // 输出最少操作次数
    printf("%d\n", ops);

    return 0;
}