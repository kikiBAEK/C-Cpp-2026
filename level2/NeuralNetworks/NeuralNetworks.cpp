#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <algorithm>
using namespace std;

// ==================== 工具函数 ====================
double sigmoid(double x) {
    return 1.0 / (1.0 + exp(-x));
}

double sigmoidDerivative(double y) {
    // y 已经是 sigmoid 的输出
    return y * (1.0 - y);
}

double randomWeight() {
    return (rand() / double(RAND_MAX)) * 2.0 - 1.0;  // [-1, 1]
}

// ==================== 神经网络类 ====================
class NeuralNetwork {
private:
    int inputSize;      // 64 (8x8)
    int hiddenSize;
    int outputSize;     // 10 (0~9)

    // 权重
    vector<vector<double>> W1;  // input -> hidden
    vector<double> b1;
    vector<vector<double>> W2;  // hidden -> output
    vector<double> b2;

    // 前向传播中间结果（用于反向传播）
    vector<double> hiddenOutput;
    vector<double> output;

public:
    NeuralNetwork(int input, int hidden, int output)
        : inputSize(input), hiddenSize(hidden), outputSize(output) {

        // 初始化权重
        W1.resize(hiddenSize, vector<double>(inputSize));
        b1.resize(hiddenSize);
        W2.resize(outputSize, vector<double>(hiddenSize));
        b2.resize(outputSize);

        for (int i = 0; i < hiddenSize; i++) {
            for (int j = 0; j < inputSize; j++)
                W1[i][j] = randomWeight() * 0.5;
            b1[i] = randomWeight() * 0.1;
        }
        for (int i = 0; i < outputSize; i++) {
            for (int j = 0; j < hiddenSize; j++)
                W2[i][j] = randomWeight() * 0.5;
            b2[i] = randomWeight() * 0.1;
        }
    }

    // 前向传播
    vector<double> forward(const vector<double>& input) {
        // 隐藏层
        hiddenOutput.resize(hiddenSize);
        for (int i = 0; i < hiddenSize; i++) {
            double sum = b1[i];
            for (int j = 0; j < inputSize; j++)
                sum += W1[i][j] * input[j];
            hiddenOutput[i] = sigmoid(sum);
        }

        // 输出层
        output.resize(outputSize);
        for (int i = 0; i < outputSize; i++) {
            double sum = b2[i];
            for (int j = 0; j < hiddenSize; j++)
                sum += W2[i][j] * hiddenOutput[j];
            output[i] = sigmoid(sum);
        }
        return output;
    }

    // 训练一个样本（反向传播）
    void train(const vector<double>& input, const vector<double>& target, double learningRate) {
        // 1. 前向
        forward(input);

        // 2. 计算输出层误差
        vector<double> outputDelta(outputSize);
        for (int i = 0; i < outputSize; i++) {
            double error = target[i] - output[i];
            outputDelta[i] = error * sigmoidDerivative(output[i]);
        }

        // 3. 计算隐藏层误差
        vector<double> hiddenDelta(hiddenSize);
        for (int i = 0; i < hiddenSize; i++) {
            double error = 0.0;
            for (int j = 0; j < outputSize; j++)
                error += outputDelta[j] * W2[j][i];
            hiddenDelta[i] = error * sigmoidDerivative(hiddenOutput[i]);
        }

        // 4. 更新 W2 和 b2
        for (int i = 0; i < outputSize; i++) {
            for (int j = 0; j < hiddenSize; j++)
                W2[i][j] += learningRate * outputDelta[i] * hiddenOutput[j];
            b2[i] += learningRate * outputDelta[i];
        }

        // 5. 更新 W1 和 b1
        for (int i = 0; i < hiddenSize; i++) {
            for (int j = 0; j < inputSize; j++)
                W1[i][j] += learningRate * hiddenDelta[i] * input[j];
            b1[i] += learningRate * hiddenDelta[i];
        }
    }

    // 预测数字（返回 0~9）
    int predict(const vector<double>& input) {
        vector<double> out = forward(input);
        return max_element(out.begin(), out.end()) - out.begin();
    }

    // 返回每个数字的置信度
    vector<double> getConfidence(const vector<double>& input) {
        return forward(input);
    }
};

// ==================== 8x8 数字样本数据 ====================
// 每个数字用 64 个 0/1 表示（按行优先）
vector<vector<double>> digitSamples[10];

// 初始化一些手写风格的 8x8 样本（每个数字准备 3 个变体）
void initSamples() {
    // 数字 0
    digitSamples[0] = {
        {
            0,1,1,1,1,1,1,0,
            1,1,0,0,0,0,1,1,
            1,0,0,0,0,0,0,1,
            1,0,0,0,0,0,0,1,
            1,0,0,0,0,0,0,1,
            1,0,0,0,0,0,0,1,
            1,1,0,0,0,0,1,1,
            0,1,1,1,1,1,1,0
        },
        {
            0,0,1,1,1,1,0,0,
            0,1,1,0,0,1,1,0,
            1,1,0,0,0,0,1,1,
            1,0,0,0,0,0,0,1,
            1,0,0,0,0,0,0,1,
            1,1,0,0,0,0,1,1,
            0,1,1,0,0,1,1,0,
            0,0,1,1,1,1,0,0
        }
    };

    // 数字 1
    digitSamples[1] = {
        {
            0,0,0,1,1,0,0,0,
            0,0,1,1,1,0,0,0,
            0,0,0,1,1,0,0,0,
            0,0,0,1,1,0,0,0,
            0,0,0,1,1,0,0,0,
            0,0,0,1,1,0,0,0,
            0,0,0,1,1,0,0,0,
            0,1,1,1,1,1,1,0
        },
        {
            0,0,0,0,1,0,0,0,
            0,0,0,1,1,0,0,0,
            0,0,1,1,1,0,0,0,
            0,0,0,1,1,0,0,0,
            0,0,0,1,1,0,0,0,
            0,0,0,1,1,0,0,0,
            0,0,0,1,1,0,0,0,
            0,0,1,1,1,1,0,0
        }
    };

    // 数字 2
    digitSamples[2] = {
        {
            0,1,1,1,1,1,1,0,
            1,1,0,0,0,0,1,1,
            0,0,0,0,0,0,1,1,
            0,0,0,0,0,1,1,0,
            0,0,0,1,1,0,0,0,
            0,0,1,1,0,0,0,0,
            0,1,1,0,0,0,0,0,
            1,1,1,1,1,1,1,1
        }
    };

    // 数字 3
    digitSamples[3] = {
        {
            0,1,1,1,1,1,0,0,
            1,1,0,0,0,1,1,0,
            0,0,0,0,0,0,1,1,
            0,0,1,1,1,1,0,0,
            0,0,0,0,0,1,1,0,
            0,0,0,0,0,0,1,1,
            1,1,0,0,0,1,1,0,
            0,1,1,1,1,1,0,0
        }
    };

    // 数字 4
    digitSamples[4] = {
        {
            0,0,0,0,1,1,0,0,
            0,0,0,1,1,1,0,0,
            0,0,1,0,1,1,0,0,
            0,1,0,0,1,1,0,0,
            1,1,1,1,1,1,1,1,
            0,0,0,0,1,1,0,0,
            0,0,0,0,1,1,0,0,
            0,0,0,0,1,1,0,0
        }
    };

    // 数字 5
    digitSamples[5] = {
        {
            1,1,1,1,1,1,1,1,
            1,1,0,0,0,0,0,0,
            1,1,0,0,0,0,0,0,
            1,1,1,1,1,1,0,0,
            0,0,0,0,0,0,1,1,
            0,0,0,0,0,0,1,1,
            1,1,0,0,0,1,1,0,
            0,1,1,1,1,1,0,0
        }
    };

    // 数字 6
    digitSamples[6] = {
        {
            0,0,1,1,1,1,0,0,
            0,1,1,0,0,0,0,0,
            1,1,0,0,0,0,0,0,
            1,1,1,1,1,1,0,0,
            1,1,0,0,0,0,1,1,
            1,1,0,0,0,0,1,1,
            0,1,1,0,0,1,1,0,
            0,0,1,1,1,1,0,0
        }
    };

    // 数字 7
    digitSamples[7] = {
        {
            1,1,1,1,1,1,1,1,
            0,0,0,0,0,0,1,1,
            0,0,0,0,0,1,1,0,
            0,0,0,0,1,1,0,0,
            0,0,0,1,1,0,0,0,
            0,0,1,1,0,0,0,0,
            0,1,1,0,0,0,0,0,
            1,1,0,0,0,0,0,0
        }
    };

    // 数字 8
    digitSamples[8] = {
        {
            0,1,1,1,1,1,1,0,
            1,1,0,0,0,0,1,1,
            1,1,0,0,0,0,1,1,
            0,1,1,1,1,1,1,0,
            1,1,0,0,0,0,1,1,
            1,1,0,0,0,0,1,1,
            1,1,0,0,0,0,1,1,
            0,1,1,1,1,1,1,0
        }
    };

    // 数字 9
    digitSamples[9] = {
        {
            0,1,1,1,1,1,0,0,
            1,1,0,0,0,1,1,0,
            1,1,0,0,0,0,1,1,
            0,1,1,1,1,1,1,1,
            0,0,0,0,0,0,1,1,
            0,0,0,0,0,1,1,0,
            0,0,0,0,1,1,0,0,
            0,1,1,1,1,0,0,0
        }
    };
}

// 把一维向量打印成 8x8 点阵
void printDigit(const vector<double>& data) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            cout << (data[i * 8 + j] > 0.5 ? "██" : "  ");
        }
        cout << endl;
    }
}

// ==================== 主函数 ====================
int main() {
    srand((unsigned)time(nullptr));
    initSamples();

    cout << "============================================" << endl;
    cout << "     8x8 手写数字识别 - 神经网络实现" << endl;
    cout << "============================================" << endl << endl;

    // 创建网络：64输入 -> 32隐藏 -> 10输出
    NeuralNetwork nn(64, 32, 10);

    // -------------------- 训练 --------------------
    cout << "开始训练神经网络..." << endl;
    const int epochs = 3000;
    const double lr = 0.3;

    for (int epoch = 1; epoch <= epochs; epoch++) {
        double totalError = 0.0;

        for (int digit = 0; digit <= 9; digit++) {
            for (auto& sample : digitSamples[digit]) {
                // 构造目标输出（one-hot）
                vector<double> target(10, 0.0);
                target[digit] = 1.0;

                nn.train(sample, target, lr);

                // 计算误差（可选）
                auto out = nn.forward(sample);
                for (int k = 0; k < 10; k++) {
                    double diff = target[k] - out[k];
                    totalError += diff * diff;
                }
            }
        }

        if (epoch % 500 == 0) {
            cout << "Epoch " << setw(4) << epoch
                << "  |  平均误差: " << totalError / 20.0 << endl;
        }
    }
    cout << "训练完成！\n" << endl;

    // -------------------- 测试识别 --------------------
    cout << "========== 识别测试 ==========" << endl;
    for (int digit = 0; digit <= 9; digit++) {
        if (digitSamples[digit].empty()) continue;

        auto& sample = digitSamples[digit][0];  // 取第一个样本测试
        int predicted = nn.predict(sample);
        auto conf = nn.getConfidence(sample);

        cout << "\n真实数字: " << digit << "    识别结果: " << predicted << endl;
        cout << "点阵图像:" << endl;
        printDigit(sample);

        cout << "置信度: ";
        for (int i = 0; i < 10; i++) {
            cout << i << ":" << fixed << setprecision(2) << conf[i] << "  ";
        }
        cout << endl;
        cout << (predicted == digit ? "【识别正确】" : "【识别错误】") << endl;
    }

    cout << "\n程序结束。" << endl;
    return 0;
}