#include <iostream>
using namespace std;

bool isPrime(long long n) {
    if (n <= 1) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;

    // 只检查 6k ± 1 形式的数，并且防止溢出
    for (long long i = 5; i <= n / i; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    }
    return true;
}

int main() {
    long long n;
    cout << "请输入一个正整数 n: ";

    if (!(cin >> n) || n <= 0) {
        cout << "输入不合法，请输入正整数！" << endl;
        return 1;
    }

    if (isPrime(n)) {
        cout << n << " 是素数。" << endl;
    }
    else {
        cout << n << " 不是素数。" << endl;
    }

    return 0;
}