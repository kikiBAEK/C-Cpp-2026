#include <iostream>
using namespace std;

// 递归实现汉诺塔：将 n 个圆盘从 from 柱移动到 to 柱，借助 aux 柱
void hanoi(int n, char from, char to, char aux) {
    if (n == 1) {
        cout << from << " -> " << to << endl;
        return;
    }

    // 1. 先把上面 n-1 个圆盘从 from 移到 aux（借助 to）
    hanoi(n - 1, from, aux, to);

    // 2. 把最大的圆盘从 from 移到 to
    cout << from << " -> " << to << endl;

    // 3. 再把 n-1 个圆盘从 aux 移到 to（借助 from）
    hanoi(n - 1, aux, to, from);
}

int main() {
    int n;
    cout << "请输入圆盘的数量 n（建议 n ≤ 15）：";
    cin >> n;

    // 输入合法性检查
    if (n <= 0) {
        cout << "错误：圆盘数量必须为正整数！" << endl;
        return 1;
    }
    if (n > 20) {
        cout << "警告：n 过大，移动步数将超过一百万步，程序可能运行很久。" << endl;
        cout << "是否继续？(1: 继续 / 0: 退出)：";
        int choice;
        cin >> choice;
        if (choice != 1) {
            cout << "已退出程序。" << endl;
            return 0;
        }
    }

    // 计算总步数（2^n - 1）
    long long total_steps = (1LL << n) - 1;
    cout << "\n移动步骤如下（共 " << total_steps << " 步）：\n" << endl;

    // 从 A 柱移动到 C 柱，借助 B 柱
    hanoi(n, 'A', 'C', 'B');

    return 0;
}