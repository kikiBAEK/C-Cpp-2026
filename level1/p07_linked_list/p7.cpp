#include <iostream>
using namespace std;

// 单向链表节点
struct ListNode {
    int value;
    ListNode* next;

    ListNode(int val) : value(val), next(nullptr) {}
};

// ==================== 功能函数 ====================

// 1. 创建单向链表（用数组方便测试）
ListNode* createList(const int arr[], int n) {
    if (n <= 0) return nullptr;

    ListNode* head = new ListNode(arr[0]);
    ListNode* curr = head;

    for (int i = 1; i < n; i++) {
        curr->next = new ListNode(arr[i]);
        curr = curr->next;
    }
    return head;
}

// 2. 遍历链表，依次显示各节点的 value
void printList(ListNode* head) {
    cout << "链表内容: ";
    ListNode* curr = head;
    while (curr != nullptr) {
        cout << curr->value;
        if (curr->next != nullptr) cout << " -> ";
        curr = curr->next;
    }
    cout << " -> nullptr" << endl;
}

// 3. 反转链表（经典三指针法）
ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* curr = head;
    ListNode* next = nullptr;

    while (curr != nullptr) {
        next = curr->next;    // 1. 先保存下一个节点
        curr->next = prev;    // 2. 反转当前指针
        prev = curr;          // 3. prev 前进
        curr = next;          // 4. curr 前进
    }
    return prev;              // prev 成为新的头节点
}

// 4. 查找第一个值为 target 的节点
// 返回序号（从1开始），找不到返回 -1
// 同时通过参数 node 返回找到的节点指针（方便后续继续找）
int findFirst(ListNode* head, int target, ListNode*& node) {
    ListNode* curr = head;
    int index = 1;

    while (curr != nullptr) {
        if (curr->value == target) {
            node = curr;          // 记录找到的节点
            return index;
        }
        curr = curr->next;
        index++;
    }

    node = nullptr;
    return -1;
}

// 5. 从某个节点之后，查找下一个值为 target 的节点
// 返回序号（从1开始），找不到返回 -1
int findNext(ListNode* head, ListNode* from, int target, ListNode*& node) {
    if (from == nullptr) {
        node = nullptr;
        return -1;
    }

    // 先计算 from 节点的序号
    int index = 1;
    ListNode* temp = head;
    while (temp != nullptr && temp != from) {
        temp = temp->next;
        index++;
    }

    // 从 from 的下一个节点开始找
    ListNode* curr = from->next;
    index++;          // 从下一个位置开始计数

    while (curr != nullptr) {
        if (curr->value == target) {
            node = curr;
            return index;
        }
        curr = curr->next;
        index++;
    }

    node = nullptr;
    return -1;
}

// 释放链表内存（防止内存泄漏）
void deleteList(ListNode* head) {
    while (head != nullptr) {
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// ==================== main 函数 ====================
int main() {
    // ---------- 1. 在 main 中创建单向链表 ----------
    // 测试数据：1 -> 5 -> 3 -> 5 -> 7 -> 5 -> 9
    int arr[] = { 1, 5, 3, 5, 7, 5, 9 };
    int n = sizeof(arr) / sizeof(arr[0]);

    ListNode* head = createList(arr, n);
    cout << "【1】创建单向链表成功" << endl;
    printList(head);
    cout << endl;

    // ---------- 2. 遍历链表，显示各节点 value ----------
    cout << "【2】遍历链表完成（已在上方显示）" << endl << endl;

    // ---------- 3. 将该链表所有节点反序 ----------
    head = reverseList(head);
    cout << "【3】反转后的链表：" << endl;
    printList(head);
    cout << endl;

    // ---------- 4. 查找第一个值为 5 的节点 ----------
    ListNode* firstNode = nullptr;
    int firstIndex = findFirst(head, 5, firstNode);

    cout << "【4】查找第一个值为 5 的节点：";
    if (firstIndex != -1) {
        cout << "找到，序号 = " << firstIndex << endl;
    }
    else {
        cout << "未找到，返回 -1" << endl;
    }

    // ---------- 5. 查找下一个值为 5 的节点 ----------
    ListNode* nextNode = nullptr;
    int nextIndex = findNext(head, firstNode, 5, nextNode);

    cout << "【5】查找下一个值为 5 的节点：";
    if (nextIndex != -1) {
        cout << "找到，序号 = " << nextIndex << endl;
    }
    else {
        cout << "未找到，返回 -1" << endl;
    }

    // 再演示一次“继续找下一个”
    ListNode* nextNextNode = nullptr;
    int nextNextIndex = findNext(head, nextNode, 5, nextNextNode);

    cout << "继续查找再下一个值为 5 的节点：";
    if (nextNextIndex != -1) {
        cout << "找到，序号 = " << nextNextIndex << endl;
    }
    else {
        cout << "未找到，返回 -1" << endl;
    }

    // 释放内存
    deleteList(head);
    cout << "\n内存已释放，程序结束。" << endl;

    return 0;
}