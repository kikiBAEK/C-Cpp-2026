#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>          // 用于清空输入缓冲区
using namespace std;

// 货物结构体
struct Goods {
    string model;      // 型号
    int quantity;      // 数量
};

class Inventory {
private:
    vector<Goods> goodsList;
    const string filename = "inventory.txt";   // 库存数据文件

    // 清空输入缓冲区（防止 cin 残留影响后续输入）
    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // 根据型号查找货物，返回下标，找不到返回 -1
    int findGoods(const string& model) {
        for (int i = 0; i < (int)goodsList.size(); i++) {
            if (goodsList[i].model == model) {
                return i;
            }
        }
        return -1;
    }

public:
    // 程序启动时从文件读取库存
    void loadFromFile() {
        ifstream file(filename);
        if (!file.is_open()) {
            // 文件不存在时正常，首次运行会创建
            return;
        }

        goodsList.clear();
        string model;
        int qty;
        while (file >> model >> qty) {
            if (qty > 0) {          // 只加载数量大于0的记录
                goodsList.push_back({ model, qty });
            }
        }
        file.close();
    }

    // 程序退出时保存库存到文件
    void saveToFile() {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "【错误】无法保存库存文件！" << endl;
            return;
        }

        for (const auto& g : goodsList) {
            if (g.quantity > 0) {   // 只保存有库存的货物
                file << g.model << " " << g.quantity << endl;
            }
        }
        file.close();
        cout << "库存数据已成功保存到 " << filename << endl;
    }

    // 1. 显示存货列表
    void showList() {
        system("cls");
        cout << "========== 当前存货列表 ==========" << endl;

        if (goodsList.empty()) {
            cout << "当前没有存货。" << endl;
        }
        else {
            cout << left << setw(22) << "型号" << setw(12) << "数量" << endl;
            cout << "----------------------------------" << endl;
            for (const auto& g : goodsList) {
                cout << left << setw(22) << g.model << setw(12) << g.quantity << endl;
            }
        }

        cout << "==================================" << endl;
        cout << "按回车键返回菜单...";
        clearInput();
        cin.get();
    }

    // 2. 入库
    void stockIn() {
        system("cls");
        cout << "========== 货物入库 ==========" << endl;

        string model;
        int qty;

        cout << "请输入货物型号：";
        cin >> model;

        cout << "请输入入库数量：";
        if (!(cin >> qty) || qty <= 0) {
            cout << "【错误】入库数量必须是大于0的整数！" << endl;
            clearInput();
            cout << "按回车键返回菜单...";
            cin.get();
            return;
        }

        int index = findGoods(model);
        if (index != -1) {
            // 已有该型号，增加数量
            goodsList[index].quantity += qty;
            cout << "入库成功！型号 [" << model << "] 当前库存："
                << goodsList[index].quantity << endl;
        }
        else {
            // 新型号，直接添加
            goodsList.push_back({ model, qty });
            cout << "新货物添加成功！型号 [" << model << "] 数量：" << qty << endl;
        }

        cout << "按回车键返回菜单...";
        clearInput();
        cin.get();
    }

    // 3. 出库
    void stockOut() {
        system("cls");
        cout << "========== 货物出库 ==========" << endl;

        string model;
        int qty;

        cout << "请输入货物型号：";
        cin >> model;

        cout << "请输入出库数量：";
        if (!(cin >> qty) || qty <= 0) {
            cout << "【错误】出库数量必须是大于0的整数！" << endl;
            clearInput();
            cout << "按回车键返回菜单...";
            cin.get();
            return;
        }

        int index = findGoods(model);
        if (index == -1) {
            cout << "【错误】未找到型号为 [" << model << "] 的货物！" << endl;
        }
        else if (goodsList[index].quantity < qty) {
            cout << "【错误】库存不足！当前库存数量："
                << goodsList[index].quantity << endl;
        }
        else {
            goodsList[index].quantity -= qty;
            cout << "出库成功！型号 [" << model << "] 剩余库存："
                << goodsList[index].quantity << endl;

            // 数量为0时自动删除该货物记录
            if (goodsList[index].quantity == 0) {
                goodsList.erase(goodsList.begin() + index);
                cout << "（该货物库存已为0，已从列表中移除）" << endl;
            }
        }

        cout << "按回车键返回菜单...";
        clearInput();
        cin.get();
    }

    // 主菜单循环
    void run() {
        loadFromFile();   // 启动时读取库存

        int choice;
        while (true) {
            system("cls");
            cout << "========== 简单进销存系统 ==========" << endl;
            cout << "  1. 显示存货列表" << endl;
            cout << "  2. 入库" << endl;
            cout << "  3. 出库" << endl;
            cout << "  4. 退出程序" << endl;
            cout << "====================================" << endl;
            cout << "请选择功能（1-4）：";

            if (!(cin >> choice)) {
                cout << "输入无效，请输入数字！" << endl;
                clearInput();
                cout << "按回车键继续...";
                cin.get();
                continue;
            }

            switch (choice) {
            case 1:
                showList();
                break;
            case 2:
                stockIn();
                break;
            case 3:
                stockOut();
                break;
            case 4:
                saveToFile();   // 退出前保存
                cout << "感谢使用，再见！" << endl;
                return;
            default:
                cout << "选择无效，请重新输入！" << endl;
                clearInput();
                cout << "按回车键继续...";
                cin.get();
                break;
            }
        }
    }
};

int main() {
    Inventory inv;
    inv.run();
    return 0;
}