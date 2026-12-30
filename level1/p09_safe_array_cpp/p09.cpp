#include <iostream>
#include <string>
#include <stdexcept>      // 用于抛出异常
using namespace std;

// ============================================================
// 功能要求（一）：基本 int 安全数组（使用 get / set）
// ============================================================
class SafeArrayBasic {
private:
    int* data;
    int size;

public:
    // 构造函数
    explicit SafeArrayBasic(int n) {
        if (n <= 0) {
            throw invalid_argument("[Basic] 数组大小必须为正整数！");
        }
        size = n;
        data = new int[size]();   // 值初始化为0
    }

    // 析构函数
    ~SafeArrayBasic() {
        delete[] data;
    }

    // 禁止拷贝（避免浅拷贝问题）
    SafeArrayBasic(const SafeArrayBasic&) = delete;
    SafeArrayBasic& operator=(const SafeArrayBasic&) = delete;

    // 安全获取元素
    int get(int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("[Basic] 下标 " + to_string(index) +
                " 越界！有效范围: [0, " + to_string(size - 1) + "]");
        }
        return data[index];
    }

    // 安全设置元素
    void set(int index, int value) {
        if (index < 0 || index >= size) {
            throw out_of_range("[Basic] 下标 " + to_string(index) +
                " 越界！有效范围: [0, " + to_string(size - 1) + "]");
        }
        data[index] = value;
    }

    int getSize() const { return size; }

    void print() const {
        cout << "[ ";
        for (int i = 0; i < size; ++i) {
            cout << data[i];
            if (i < size - 1) cout << ", ";
        }
        cout << " ]" << endl;
    }
};

// ============================================================
// 功能要求（二）：运算符重载版（支持 arr[i]）
// ============================================================
class SafeArrayOp {
private:
    int* data;
    int size;

public:
    explicit SafeArrayOp(int n) {
        if (n <= 0) {
            throw invalid_argument("[Op] 数组大小必须为正整数！");
        }
        size = n;
        data = new int[size]();
    }

    ~SafeArrayOp() {
        delete[] data;
    }

    SafeArrayOp(const SafeArrayOp&) = delete;
    SafeArrayOp& operator=(const SafeArrayOp&) = delete;

    // 非const版本（可写）
    int& operator[](int index) {
        if (index < 0 || index >= size) {
            throw out_of_range("[Op] 下标 " + to_string(index) +
                " 越界！有效范围: [0, " + to_string(size - 1) + "]");
        }
        return data[index];
    }

    // const版本（只读）
    const int& operator[](int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("[Op] 下标 " + to_string(index) +
                " 越界！有效范围: [0, " + to_string(size - 1) + "]");
        }
        return data[index];
    }

    // 额外提供 at() 方法（风格与标准库一致）
    int& at(int index) { return (*this)[index]; }
    const int& at(int index) const { return (*this)[index]; }

    int getSize() const { return size; }

    void print() const {
        cout << "[ ";
        for (int i = 0; i < size; ++i) {
            cout << data[i];
            if (i < size - 1) cout << ", ";
        }
        cout << " ]" << endl;
    }
};

// ============================================================
// 功能要求（三）：模板版（类型无关的安全数组）
// ============================================================
template <typename T>
class SafeArray {
private:
    T* data;
    int size;

public:
    explicit SafeArray(int n) {
        if (n <= 0) {
            throw invalid_argument("[Template] 数组大小必须为正整数！");
        }
        size = n;
        data = new T[size]();     // 值初始化
    }

    ~SafeArray() {
        delete[] data;
    }

    // 禁止拷贝
    SafeArray(const SafeArray&) = delete;
    SafeArray& operator=(const SafeArray&) = delete;

    // 非const operator[]
    T& operator[](int index) {
        if (index < 0 || index >= size) {
            throw out_of_range("[Template] 下标 " + to_string(index) +
                " 越界！有效范围: [0, " + to_string(size - 1) + "]");
        }
        return data[index];
    }

    // const operator[]
    const T& operator[](int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("[Template] 下标 " + to_string(index) +
                " 越界！有效范围: [0, " + to_string(size - 1) + "]");
        }
        return data[index];
    }

    // at() 方法
    T& at(int index) { return (*this)[index]; }
    const T& at(int index) const { return (*this)[index]; }

    int getSize() const { return size; }

    // 打印（要求 T 支持 << 运算符）
    void print() const {
        cout << "[ ";
        for (int i = 0; i < size; ++i) {
            cout << data[i];
            if (i < size - 1) cout << ", ";
        }
        cout << " ]" << endl;
    }
};

// ============================================================
// 测试主函数
// ============================================================
int main() {
    try {
        // -------------------- 1. 基本版 --------------------
        cout << "========== 1. Basic Version (get / set) ==========" << endl;
        SafeArrayBasic arr1(5);
        for (int i = 0; i < 5; ++i) {
            arr1.set(i, (i + 1) * 10);
        }
        cout << "内容: ";
        arr1.print();
        cout << "arr1.get(2) = " << arr1.get(2) << endl << endl;

        // -------------------- 2. 运算符重载版 --------------------
        cout << "========== 2. Operator[] Version ==========" << endl;
        SafeArrayOp arr2(5);
        for (int i = 0; i < 5; ++i) {
            arr2[i] = (i + 1) * 100;
        }
        cout << "内容: ";
        arr2.print();
        cout << "arr2[3] = " << arr2[3] << endl << endl;

        // -------------------- 3. 模板版 --------------------
        cout << "========== 3. Template Version ==========" << endl;

        // int 类型
        SafeArray<int> arrInt(5);
        for (int i = 0; i < 5; ++i) {
            arrInt[i] = (i + 1) * 10;
        }
        cout << "Int 数组: ";
        arrInt.print();

        // double 类型
        SafeArray<double> arrDouble(4);
        arrDouble[0] = 3.14;
        arrDouble[1] = 2.718;
        arrDouble[2] = 1.414;
        arrDouble[3] = 1.732;
        cout << "Double 数组: ";
        arrDouble.print();

        // string 类型
        SafeArray<string> arrStr(3);
        arrStr[0] = "Hello";
        arrStr[1] = "Safe";
        arrStr[2] = "Array";
        cout << "String 数组: ";
        arrStr.print();
        cout << endl;

        // -------------------- 越界测试（演示异常） --------------------
        cout << "========== 越界测试 ==========" << endl;
        try {
            cout << "尝试访问 arrInt[10] ..." << endl;
            cout << arrInt[10] << endl;   // 这里会抛出异常
        }
        catch (const out_of_range& e) {
            cout << "捕获异常: " << e.what() << endl;
        }

        cout << "\n所有测试完成！" << endl;
    }
    catch (const exception& e) {
        cerr << "发生错误: " << e.what() << endl;
        return 1;
    }

    return 0;
}