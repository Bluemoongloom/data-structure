#include <stdio.h>
#include <stdlib.h>

// 1. 定义单向链表节点结构体
struct ListNode {
    int val;                // 节点存储的整数值
    struct ListNode *next;  // 指向下一个节点的指针
};

// 辅助函数：创建一个新节点
struct ListNode* createNode(int val) {
    // 动态分配节点内存
    struct ListNode* newNode = (struct ListNode*)malloc(sizeof(struct ListNode));
    newNode->val = val;
    newNode->next = NULL;
    return newNode;
}

// 2. 核心函数：分隔链表
struct ListNode* partition(struct ListNode* head, int x) {
    // 创建两个虚拟头节点（哨兵节点），简化边界条件处理（如某一部分为空的情况）
    struct ListNode* smallDummy = createNode(0);
    struct ListNode* largeDummy = createNode(0);

    // 定义两个尾指针，始终指向各自链表的最后一个节点，用于实现“尾插法”
    struct ListNode* smallTail = smallDummy;
    struct ListNode* largeTail = largeDummy;

    // 遍历原链表
    struct ListNode* curr = head;
    while (curr != NULL) {
        if (curr->val < x) {
            // 如果当前节点值小于 x，将其挂到 small 链表尾部
            smallTail->next = curr;
            smallTail = smallTail->next; // 更新 small 链表的尾指针
        } else {
            // 如果当前节点值大于或等于 x，将其挂到 large 链表尾部
            largeTail->next = curr;
            largeTail = largeTail->next; // 更新 large 链表的尾指针
        }
        // 指针后移，继续处理原链表的下一个节点
        curr = curr->next;
    }

    // 【关键步骤】切断 large 链表尾节点原本可能存在的后续连接，防止链表成环
    largeTail->next = NULL;

    // 将 small 链表的尾部与 large 链表的头部（跳过虚拟头节点）拼接起来
    smallTail->next = largeDummy->next;

    // 保存最终合并后链表的真实头节点
    struct ListNode* newHead = smallDummy->next;

    // 释放两个虚拟头节点的内存，防止内存泄漏
    free(smallDummy);
    free(largeDummy);

    return newHead;
}

// 辅助函数：释放整条链表的内存
void freeList(struct ListNode* head) {
    struct ListNode* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    int x;
    // 读取第一行的基准整数 x；若输入为空则直接结束
    if (scanf("%d", &x) != 1) {
        return 0;
    }

    // 创建原链表的虚拟头节点，方便读取数据时构建链表
    struct ListNode* headDummy = createNode(0);
    struct ListNode* tail = headDummy;

    int val;
    // 循环读取第二行的若干个整数，直到遇到文件结束符(EOF)或换行结束
    // 注意：由于节点数量可能为 0（第二行为空），使用 while(scanf(...) == 1) 最为安全
    while (scanf("%d", &val) == 1) {
        tail->next = createNode(val);
        tail = tail->next;
    }

    // 调用核心函数进行链表分隔
    struct ListNode* resultHead = partition(headDummy->next, x);
    free(headDummy); // 释放建表时的虚拟头节点

    // 3. 按题目要求格式输出结果
    struct ListNode* curr = resultHead;
    int isFirst = 1; // 标记是否为第一个输出的数字，用于控制空格格式
    while (curr != NULL) {
        if (!isFirst) {
            printf(" "); // 不是第一个数字时，先打印一个空格，保证最后一个数字后无多余空格
        }
        printf("%d", curr->val);
        isFirst = 0;
        curr = curr->next;
    }
    printf("\n");

    // 释放所有节点内存
    freeList(resultHead);

    return 0;
}