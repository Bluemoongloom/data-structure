#include<stdio.h>
// 直接插入排序：把数组分成【已排序前缀】+【未排序后缀】
void InsertSort(int *R, int n) {
    // i：当前要插入的元素下标，从第二个元素开始（R[0]默认有序）
    for (int i = 1; i < n; i++) {
        int temp = R[i];   // 保存待插入元素，防止后移覆盖
        int j = i - 1;     // j 从已排序部分的末尾往前扫

        // 只要前面元素比 temp 大，就往后挪一位，腾出位置
        while (j >= 0 && R[j] > temp) {
            R[j + 1] = R[j];
            j--;
        }
        // 退出 while：R[j] <= temp，插入到 j+1 的位置
        R[j + 1] = temp;
    }
}
// 优化版冒泡排序：记录最后一次交换位置，缩减下一轮比较范围
void BubbleSort(int *R, int n) {
    // last_swap_pos：记录一趟冒泡里，最后发生交换的下标
    // 初始值：数组最后一个位置
    int last_swap_pos = n - 1;
    int end_bubble_pos ;
    do {
        // end_bubble_pos：这一趟冒泡的终点，本轮固定不变
        // 含义：只需要比较到这个位置为止，它右边已经有序
        end_bubble_pos = last_swap_pos;

        // j 从 0 开始，相邻两两比较，直到终点
        for (int j = 0; j + 1 <= end_bubble_pos; ++j) {
            // 前一个比后一个大，逆序，交换
            if (R[j] > R[j + 1]) {
                swap(R, j, j + 1);
                // 更新：本次交换发生在 j，刷新最后交换位置
                last_swap_pos = j;
            }
        }
        // 循环继续的条件：本轮发生过交换
        // 如果 last_swap_pos == end_bubble_pos，说明一趟没有交换，全局有序，退出
    } while (last_swap_pos != end_bubble_pos);
}

// 辅助交换函数实现
void swap(int *arr, int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// 快速排序划分函数：选出基准 pivot，把数组分成两部分
// 返回值：基准元素最终所在的下标
int Partition(int *R, int low, int high) {//o(n)
    // 选最左边的 R[low] 作为基准值
    int pivot = R[low];

    // low 和 high 没有相遇就继续扫描
    while (low < high) {
        // 从右侧往左找：找到第一个比 pivot 小的元素
        // R[high] >= pivot 就继续左移（大于等于基准的留在右边）
        while (low < high && R[high] >= pivot)
            --high;
        // 把这个小于 pivot 的元素填到左边 low 的位置
        R[low] = R[high];

        // 从左侧往右找：找到第一个比 pivot 大的元素
        // R[low] <= pivot 就继续右移（小于等于基准的留在左边）
        while (low < high && R[low] <= pivot)
            ++low;
        // 把这个大于 pivot 的元素填到右边 high 的位置
        R[high] = R[low];
    }
    // 退出循环时 low == high，这个位置就是基准的正确位置
    R[low] = pivot;
    // 返回基准位置，给快排递归划分左右子区间
    return low;
}
// 快速排序主递归函数
// R：待排序数组；low：当前区间左边界；high：当前区间右边界
int QuickSort(int *R, int low, int high) {
    // 递归终止条件：区间里至少有两个元素才需要排序
    // low == high 代表只有一个元素，天然有序，直接返回
    if (low < high) {
        // Partition：划分函数，O(n)
        // 返回 pivot_pos：基准元素最终落位的下标
        int pivot_pos = Partition(R, low, high);

        // 递归排序基准左边一段：[low, pivot_pos - 1]
        QuickSort(R, low, pivot_pos - 1);
        // 递归排序基准右边一段：[pivot_pos + 1, high]
        QuickSort(R, pivot_pos + 1, high);
    }
}
// 简单选择排序
void SelectionSort(int *R, int n) {
    // i：本轮要放最小值的位置，从前往后依次确定
    for (int i = 0; i < n; ++i) {
        // 在 R[i ... n-1] 里找到最小元素的下标
        int j = SelectMin(R, n, i);
        // 把找到的最小值交换到 i 位置
        swap(R, i, j);
    }
}

// 从下标 i 到末尾，返回最小元素的下标
int SelectMin(int *R, int n, int i) {
    // 初始假定 R[i] 是最小值
    int Min = R[i];
    int MinIndex = i;
    // k 从 i+1 向后扫描
    for (int k = i + 1; k < n; ++k) {
        if (R[k] < Min) {
            Min = R[k];
            MinIndex = k;
        }
    }
    return MinIndex;
}

// 交换函数
void swap(int *R, int a, int b) {
    int t = R[a];
    R[a] = R[b];
    R[b] = t;
}



// Merge：两路归并，把 R 里两个有序段 R[l..m]、R[m+1..n] 合并到 R'[l..n]
void Merge(int *R_, int *R, int l, int m, int n) {
    // r：R' 的写入位置；p：左段指针；q：右段指针
    for (int r = l, p = l, q = m + 1; p <= m && q <= n; ++r) {
        if (R[p] <= R[q])
            R_[r] = R[p++];   // 左边更小/相等，先取左边，保证稳定
        else
            R_[r] = R[q++];   // 右边更小，取右边
    }
    // 左段还有剩余元素，全部复制过去
    for (; p <= m; p++, r++)
        R_[r] = R[p];
    // 右段还有剩余元素，全部复制过去
    for (; q <= n; q++, r++)
        R_[r] = R[q];
}

// MergePass：一趟归并
// R'：目标数组；R：源数组；len：当前归并段长度；n：总元素个数
void MergePass(int *R_, int *R, int len, int n) {
    int i = 0;
    // 情况 1：后面还有完整的两个长度为 len 的归并段，可以成对归并
    while (i + 2 * len < n) {
        // 归并 R 中 [i, i+len-1] 和 [i+len, i+2*len-1]，结果放到 R'
        Merge(R_, R, i, i + len - 1, i + 2 * len - 1);
        i += 2 * len;  // 跳到下一对归并段的起点
    }
    // 情况 2：剩下的元素，一段够长、另一段不足 len
    if (i + len < n) {
        Merge(R_, R, i, i + len - 1, n - 1);
    }
    // 情况 3：剩下不足一个 len，直接原样复制到 R'，不用归并
    else {
        // 把 R[i ... n-1] 拷贝给 R'
        for (int k = i; k < n; k++)
            R_[k] = R[k];
    }
}

// 自底向上迭代归并排序（课件原版）
void MergeSort(int *R, int n) {
    // 分配辅助数组 R'，初始化为 0
    int *R_ = (int *)calloc(n, sizeof(int));
    // len：当前有序归并段长度，从单个元素 len=1 开始，不断翻倍
    for (int len = 1; len < n; len *= 2) {
        MergePass(R_, R, len, n);   // 第一轮：R 归并到辅助数组 R'
        len *= 2;                   // 段长翻倍
        MergePass(R, R_, len, n);   // 第二轮：R' 归并回原数组 R
    }
    free(R_); // 释放辅助空间
}
// 递归版归并排序（课件原版，自顶向下）
// R'：目标有序数组；R：原数组；i、j：当前处理区间左右端点
void MergeSort(int *R_, int *R, int i, int j) {
    if (i == j) {
        // 区间只有一个元素，直接复制，天然有序，递归出口
        R_[i] = R[i];
    } else {
        int mid = (i + j) / 2;
        // 递归处理左半段 [i, mid]，结果放到 R'
        MergeSort(R_, R, i, mid);
        // 递归处理右半段 [mid+1, j]，结果放到 R'
        MergeSort(R_, R, mid + 1, j);
        // 把 R' 上已经排好的左右两段合并，放回 R 的 [i,j]
        Merge(R, R_, i, mid, j);
        // 再把合并好的这一段复制回 R'，供上层调用使用
        for (int k = i; k <= j; k++)
            R_[k] = R[k];
    }
}
//