#include <iostream>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <vector>
using namespace std;

const int MAX_LEVEL = 16;          // 最大层数
const float P = 0.5f;              // 层数晋升概率

// 跳表节点
struct SkipListNode {
    int key;
    vector<SkipListNode*> forward;   // forward[i] 表示第 i 层的后继

    SkipListNode(int k, int level) : key(k), forward(level + 1, nullptr) {}
};

// 跳表类
class SkipList {
private:
    SkipListNode* header;    // 头节点（不存真实数据）
    int currentLevel;        // 当前跳表的最高层
    int size;                // 节点数量

    // 随机生成节点层数
    int randomLevel() {
        int level = 0;
        while ((rand() / double(RAND_MAX)) < P && level < MAX_LEVEL) {
            level++;
        }
        return level;
    }

public:
    SkipList() {
        header = new SkipListNode(INT_MIN, MAX_LEVEL);  // 头节点 key 设为最小值
        currentLevel = 0;
        size = 0;
        srand((unsigned)time(nullptr));
    }

    ~SkipList() {
        SkipListNode* curr = header;
        while (curr != nullptr) {
            SkipListNode* next = curr->forward[0];
            delete curr;
            curr = next;
        }
    }

    // 查找
    bool search(int key) {
        SkipListNode* curr = header;
        for (int i = currentLevel; i >= 0; i--) {
            while (curr->forward[i] != nullptr && curr->forward[i]->key < key) {
                curr = curr->forward[i];
            }
        }
        curr = curr->forward[0];
        return curr != nullptr && curr->key == key;
    }

    // 插入
    void insert(int key) {
        vector<SkipListNode*> update(MAX_LEVEL + 1, nullptr);
        SkipListNode* curr = header;

        // 从最高层开始找插入位置
        for (int i = currentLevel; i >= 0; i--) {
            while (curr->forward[i] != nullptr && curr->forward[i]->key < key) {
                curr = curr->forward[i];
            }
            update[i] = curr;
        }

        curr = curr->forward[0];

        // 如果 key 已存在，直接返回（或可选择更新）
        if (curr != nullptr && curr->key == key) {
            cout << "Key " << key << " 已存在，插入失败。" << endl;
            return;
        }

        // 随机生成新节点的层数
        int newLevel = randomLevel();

        // 如果新层数比当前最高层还高，需要更新 header 的 forward
        if (newLevel > currentLevel) {
            for (int i = currentLevel + 1; i <= newLevel; i++) {
                update[i] = header;
            }
            currentLevel = newLevel;
        }

        // 创建新节点
        SkipListNode* newNode = new SkipListNode(key, newLevel);

        // 插入到各层
        for (int i = 0; i <= newLevel; i++) {
            newNode->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = newNode;
        }

        size++;
        cout << "成功插入: " << key << "（层数: " << newLevel << "）" << endl;
    }

    // 删除
    void remove(int key) {
        vector<SkipListNode*> update(MAX_LEVEL + 1, nullptr);
        SkipListNode* curr = header;

        for (int i = currentLevel; i >= 0; i--) {
            while (curr->forward[i] != nullptr && curr->forward[i]->key < key) {
                curr = curr->forward[i];
            }
            update[i] = curr;
        }

        curr = curr->forward[0];

        if (curr == nullptr || curr->key != key) {
            cout << "Key " << key << " 不存在，删除失败。" << endl;
            return;
        }

        // 从各层删除
        for (int i = 0; i <= currentLevel; i++) {
            if (update[i]->forward[i] != curr) break;
            update[i]->forward[i] = curr->forward[i];
        }

        delete curr;
        size--;

        // 更新当前最高层
        while (currentLevel > 0 && header->forward[currentLevel] == nullptr) {
            currentLevel--;
        }

        cout << "成功删除: " << key << endl;
    }

    // 打印跳表结构（从高层到低层）
    void display() {
        cout << "\n========== SkipList 结构（共 " << size << " 个节点） ==========" << endl;
        for (int i = currentLevel; i >= 0; i--) {
            cout << "Level " << i << ": ";
            SkipListNode* node = header->forward[i];
            while (node != nullptr) {
                cout << node->key << " -> ";
                node = node->forward[i];
            }
            cout << "nullptr" << endl;
        }
        cout << "======================================================" << endl;
    }

    int getSize() const { return size; }
};

// ==================== 主函数测试 ====================
int main() {
    SkipList sl;

    cout << "========== SkipList 测试 ==========\n" << endl;

    // 插入测试
    int data[] = { 3, 6, 7, 9, 12, 19, 17, 26, 21, 25 };
    for (int x : data) {
        sl.insert(x);
    }

    sl.display();

    // 查找测试
    cout << "\n查找 19: " << (sl.search(19) ? "找到" : "未找到") << endl;
    cout << "查找 20: " << (sl.search(20) ? "找到" : "未找到") << endl;

    // 删除测试
    cout << endl;
    sl.remove(19);
    sl.remove(7);
    sl.remove(100);   // 不存在的情况

    sl.display();

    // 再插入几个
    cout << endl;
    sl.insert(15);
    sl.insert(8);
    sl.display();

    return 0;
}