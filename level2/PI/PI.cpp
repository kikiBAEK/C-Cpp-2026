#include <iostream>
#include <vector>
#include <cstring>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <string>
using namespace std;

const int BASE = 1000000000;   // 10^9，每位存 9 个十进制位
const int BASE_DIGITS = 9;

// ==================== 高精度整数（以 10^9 为基） ====================
struct BigInt {
    vector<int> a;   // 低位在前

    BigInt(long long num = 0) {
        if (num == 0) {
            a.push_back(0);
            return;
        }
        while (num > 0) {
            a.push_back(num % BASE);
            num /= BASE;
        }
    }

    // 去除前导零
    void normalize() {
        while (a.size() > 1 && a.back() == 0)
            a.pop_back();
    }

    bool isZero() const {
        return a.size() == 1 && a[0] == 0;
    }

    // 乘以小整数
    BigInt operator*(int m) const {
        if (m == 0) return BigInt(0);
        BigInt res;
        res.a.clear();
        long long carry = 0;
        for (size_t i = 0; i < a.size() || carry; ++i) {
            long long cur = carry;
            if (i < a.size()) cur += (long long)a[i] * m;
            res.a.push_back(cur % BASE);
            carry = cur / BASE;
        }
        res.normalize();
        return res;
    }

    // 除以小整数，返回商
    BigInt operator/(int m) const {
        BigInt res;
        res.a.resize(a.size());
        long long rem = 0;
        for (int i = a.size() - 1; i >= 0; --i) {
            long long cur = a[i] + rem * BASE;
            res.a[i] = cur / m;
            rem = cur % m;
        }
        res.normalize();
        return res;
    }

    // 加法
    BigInt operator+(const BigInt& other) const {
        BigInt res;
        res.a.clear();
        long long carry = 0;
        size_t n = max(a.size(), other.a.size());
        for (size_t i = 0; i < n || carry; ++i) {
            long long cur = carry;
            if (i < a.size()) cur += a[i];
            if (i < other.a.size()) cur += other.a[i];
            res.a.push_back(cur % BASE);
            carry = cur / BASE;
        }
        return res;
    }

    // 减法（假设 *this >= other）
    BigInt operator-(const BigInt& other) const {
        BigInt res;
        res.a.clear();
        long long borrow = 0;
        for (size_t i = 0; i < a.size(); ++i) {
            long long cur = a[i] - borrow;
            if (i < other.a.size()) cur -= other.a[i];
            if (cur < 0) {
                cur += BASE;
                borrow = 1;
            }
            else {
                borrow = 0;
            }
            res.a.push_back((int)cur);
        }
        res.normalize();
        return res;
    }

    // 比较
    bool operator>=(const BigInt& other) const {
        if (a.size() != other.a.size())
            return a.size() > other.a.size();
        for (int i = a.size() - 1; i >= 0; --i) {
            if (a[i] != other.a[i])
                return a[i] > other.a[i];
        }
        return true;
    }

    // 输出指定小数位数（用于 π）
    void printPi(int totalDigits) const {
        // 先把整个数转成十进制字符串
        if (a.empty()) {
            cout << "0" << endl;
            return;
        }

        // 最高位特殊处理
        string s = to_string(a.back());
        for (int i = (int)a.size() - 2; i >= 0; --i) {
            string t = to_string(a[i]);
            s += string(BASE_DIGITS - t.size(), '0') + t;
        }

        // s 现在是完整的整数形式（已经放大了 10^precision 倍）
        // 我们需要输出 totalDigits 位小数
        if (s.size() <= (size_t)totalDigits) {
            // 理论上不会发生
            cout << s << endl;
            return;
        }

        // 输出：整数部分（通常是3） + 小数点 + 后面 totalDigits 位
        cout << s[0] << ".";
        int printed = 0;
        for (size_t i = 1; i < s.size() && printed < totalDigits; ++i, ++printed) {
            cout << s[i];
            if ((printed + 1) % 10 == 0) cout << " ";
            if ((printed + 1) % 50 == 0) cout << endl;
        }
        cout << endl;
    }

    size_t memoryBytes() const {
        return a.size() * sizeof(int);
    }
};

// ==================== 计算 arctan(1/x) ====================
// 返回值已经放大了 10^precision 倍
BigInt arctan(int x, int precision) {
    // 多算 5 位防止误差
    int len = precision + 5;

    // one = 10^len
    BigInt one(1);
    for (int i = 0; i < len; ++i)
        one = one * 10;

    BigInt result(0);
    BigInt term = one / x;          // 第一项：10^len / x
    result = term;

    int xx = x * x;
    int k = 3;
    int sign = -1;

    while (true) {
        term = term / xx;           // 除以 x²
        BigInt nextTerm = term / k;

        if (nextTerm.isZero()) break;

        if (sign > 0)
            result = result + nextTerm;
        else
            result = result - nextTerm;

        sign = -sign;
        k += 2;
    }
    return result;
}

// ==================== 主函数 ====================
int main() {
    const int PRECISION = 10050;   // 超过 1 万位

    cout << "========================================" << endl;
    cout << "     高精度 π 计算（Machin 公式）" << endl;
    cout << "     目标精度: " << PRECISION << " 位" << endl;
    cout << "========================================" << endl << endl;

    auto start = chrono::high_resolution_clock::now();

    // π/4 = 4*arctan(1/5) - arctan(1/239)
    BigInt a = arctan(5, PRECISION);
    a = a * 4;

    BigInt b = arctan(239, PRECISION);

    BigInt pi_over_4 = a - b;
    BigInt pi = pi_over_4 * 4;

    auto end = chrono::high_resolution_clock::now();
    double seconds = chrono::duration<double>(end - start).count();

    // 估算内存峰值（粗略）
    size_t mem = pi.memoryBytes() * 6;   // 过程中有多个大数

    cout << "π ≈ " << endl;
    pi.printPi(PRECISION);

    cout << "\n----------------------------------------" << endl;
    cout << "总运行时间: " << fixed << setprecision(3) << seconds << " 秒" << endl;
    cout << "估算内存峰值: " << mem / 1024.0 << " KB" << endl;
    cout << "----------------------------------------" << endl;

    return 0;
}