#include <stdio.h>   // 提供 scanf、printf 输入输出函数
#include <stdlib.h>  // 提供 rand、srand 随机数函数
#include <time.h>    // 提供 time 函数，用于生成随机种子

// 题目数据规模最大为 10^7，开成全局静态数组（存放在静态存储区，约占 40MB）
// 避免开在 main 函数里导致局部变量栈溢出（Stack Overflow）
int a[10000005];

/**
 * 快速选择函数：在区间 [l, r] 内寻找下标为 k 的元素
 * 约定：将数组按【从大到小】的顺序划分，因此第 1 大在下标 0，第 k 大在下标 k - 1
 *
 * @param l 当前搜索区间的左端点下标
 * @param r 当前搜索区间的右端点下标
 * @param k 目标元素在整数组排序后应该所处的下标（0-based）
 * @return  第 k 大的元素值
 */
int quickselect(int l, int r, int k) {
    // 递归出口：当左右端点重合，说明区间内只剩 1 个元素，它必定就是答案
    if (l == r) {
        return a[l];
    }

    // 1. 随机选取基准值（pivot）
    // rand() % (r - l + 1) 会生成 [0, r - l] 之间的偏移量，加上 l 后得到 [l, r] 内的随机下标
    // 随机选基准可以防止遇到完全有序/逆序数据时，算法退化成 O(n^2)
    int pivot = a[l + rand() % (r - l + 1)];

    // 2. 双指针初始化（Hoare 划分法）
    // 因为下面循环用的是 do-while（先移动指针再判断），所以初始值分别设在边界外一格
    int i = l - 1;
    int j = r + 1;

    // 3. 双指针相向扫描并交换：目标是把【>= pivot 的数放左边】，【<= pivot 的数放右边】
    while (i < j) {
        // 左指针 i 不断右移，跳过所有严格大于 pivot 的数，直到停在一个 <= pivot 的位置
        do {
            i++;
        } while (a[i] > pivot);

        // 右指针 j 不断左移，跳过所有严格小于 pivot 的数，直到停在一个 >= pivot 的位置
        do {
            j--;
        } while (a[j] < pivot);

        // 如果此时左指针仍在右指针左侧，说明这两个数站错了阵营，交换它们
        if (i < j) {
            int tmp = a[i];
            a[i] = a[j];
            a[j] = tmp;
        }
    }

    // 循环结束时，数组区间 [l, r] 被分界点 j 切成了两部分：
    // - 左半部分 [l, j]     里的所有元素都 >= pivot（较大的那批数）
    // - 右半部分 [j + 1, r] 里的所有元素都 <= pivot（较小的那批数）

    // 4. 减治递归：根据目标下标 k 落在哪一边，只递归进入那一半（另一半直接丢弃）
    if (k <= j) {
        // 目标下标在左半边 [l, j]
        return quickselect(l, j, k);
    } else {
        // 目标下标在右半边 [j + 1, r]
        return quickselect(j + 1, r, k);
    }
}

int main() {
    // 用当前系统时间作为随机数种子，确保每次运行程序时 rand() 产生的序列不同
    srand((unsigned int)time(NULL));

    int n, k;
    // 题目明确要求使用 scanf 读入，否则 10^7 数据量用 cin/其他方式容易超时
    scanf("%d %d", &n, &k);

    // 循环读入 n 个整数存入数组 a[0] ~ a[n - 1]
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    // 数组下标从 0 开始，所以“第 k 大”对应的目标下标是 k - 1
    int ans = quickselect(0, n - 1, k - 1);

    // 输出最终结果并换行
    printf("%d\n", ans);

    return 0;
}