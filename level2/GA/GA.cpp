#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <cmath>
#include <chrono>
#include <windows.h>          // 仅用于清屏，可去掉
using namespace std;

// ==================== 迷宫定义 ====================
const int ROWS = 11;
const int COLS = 21;

// 示例迷宫（可替换成任意地图）
// S = 起点, E = 终点, # = 墙, 空格 = 通路
string maze[ROWS] = {
    "#####################",
    "#S        #         #",
    "# ####### # ####### #",
    "#       # #       # #",
    "####### # ####### # #",
    "#       #         # #",
    "# ############### # #",
    "#               # # #",
    "# ############# # # #",
    "#                 E #",
    "#####################"
};

// 方向定义：0上 1下 2左 3右
const int dx[] = { -1, 1, 0, 0 };
const int dy[] = { 0, 0, -1, 1 };
const char dirChar[] = { 'U', 'D', 'L', 'R' };

// ==================== 个体（染色体） ====================
struct Individual {
    vector<int> genes;      // 基因：移动序列（0~3）
    double fitness;         // 适应度
    int pathLength;         // 实际有效路径长度
    bool reached;           // 是否到达终点

    Individual() : fitness(0), pathLength(0), reached(false) {}
};

// ==================== 遗传算法类 ====================
class GeneticMaze {
private:
    int startX, startY;
    int endX, endY;
    int geneLength;                 // 染色体长度（最大步数）
    int populationSize;
    double crossoverRate;
    double mutationRate;
    int maxGenerations;

    vector<Individual> population;
    Individual bestIndividual;

    // 找到起点和终点
    void findStartEnd() {
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (maze[i][j] == 'S') {
                    startX = i; startY = j;
                }
                if (maze[i][j] == 'E') {
                    endX = i; endY = j;
                }
            }
        }
    }

    // 计算两点曼哈顿距离
    double manhattan(int x1, int y1, int x2, int y2) {
        return abs(x1 - x2) + abs(y1 - y2);
    }

    // 评估一个个体的适应度
    void evaluate(Individual& ind) {
        int x = startX, y = startY;
        int steps = 0;
        bool hitWall = false;
        ind.reached = false;

        for (int gene : ind.genes) {
            int nx = x + dx[gene];
            int ny = y + dy[gene];

            // 越界或撞墙
            if (nx < 0 || nx >= ROWS || ny < 0 || ny >= COLS || maze[nx][ny] == '#') {
                hitWall = true;
                break;
            }

            x = nx;
            y = ny;
            steps++;

            if (x == endX && y == endY) {
                ind.reached = true;
                break;
            }
        }

        ind.pathLength = steps;

        // 适应度设计（越大越好）
        if (ind.reached) {
            // 到达终点：步数越少越好
            ind.fitness = 10000.0 - steps * 10;
        }
        else {
            // 未到达：距离终点越近越好，同时惩罚撞墙和步数
            double dist = manhattan(x, y, endX, endY);
            ind.fitness = 5000.0 - dist * 50 - steps * 2;
            if (hitWall) ind.fitness -= 500;
        }
    }

    // 初始化种群
    void initPopulation() {
        population.clear();
        for (int i = 0; i < populationSize; i++) {
            Individual ind;
            ind.genes.resize(geneLength);
            for (int j = 0; j < geneLength; j++) {
                ind.genes[j] = rand() % 4;   // 随机方向
            }
            evaluate(ind);
            population.push_back(ind);
        }
    }

    // 选择（轮盘赌）
    Individual select() {
        double totalFitness = 0;
        for (auto& ind : population) totalFitness += max(0.0, ind.fitness);

        double r = (rand() * 1.0 / RAND_MAX) * totalFitness;
        double sum = 0;
        for (auto& ind : population) {
            sum += max(0.0, ind.fitness);
            if (sum >= r) return ind;
        }
        return population.back();
    }

    // 交叉（单点交叉）
    void crossover(Individual& p1, Individual& p2, Individual& c1, Individual& c2) {
        c1 = p1;
        c2 = p2;
        if ((rand() * 1.0 / RAND_MAX) < crossoverRate) {
            int point = rand() % geneLength;
            for (int i = point; i < geneLength; i++) {
                swap(c1.genes[i], c2.genes[i]);
            }
        }
    }

    // 变异
    void mutate(Individual& ind) {
        for (int i = 0; i < geneLength; i++) {
            if ((rand() * 1.0 / RAND_MAX) < mutationRate) {
                ind.genes[i] = rand() % 4;
            }
        }
    }

public:
    GeneticMaze(int popSize = 200, int maxGen = 500, int geneLen = 80) {
        populationSize = popSize;
        maxGenerations = maxGen;
        geneLength = geneLen;
        crossoverRate = 0.8;
        mutationRate = 0.05;

        findStartEnd();
        srand((unsigned)time(nullptr));
    }

    // 运行遗传算法
    void run() {
        auto startTime = chrono::high_resolution_clock::now();

        initPopulation();
        bestIndividual.fitness = -1e9;

        cout << "开始遗传算法寻径..." << endl;
        cout << "种群大小: " << populationSize
            << "  最大代数: " << maxGenerations
            << "  基因长度: " << geneLength << endl << endl;

        for (int gen = 1; gen <= maxGenerations; gen++) {
            // 记录当代最优
            for (auto& ind : population) {
                if (ind.fitness > bestIndividual.fitness) {
                    bestIndividual = ind;
                }
            }

            // 每50代输出一次进度
            if (gen % 50 == 0 || bestIndividual.reached) {
                cout << "第 " << gen << " 代 | 当前最优适应度: "
                    << bestIndividual.fitness
                    << " | 路径长度: " << bestIndividual.pathLength;
                if (bestIndividual.reached) cout << " | 已找到路径！";
                cout << endl;
            }

            if (bestIndividual.reached) break;

            // 生成新种群
            vector<Individual> newPop;
            // 精英保留
            newPop.push_back(bestIndividual);

            while ((int)newPop.size() < populationSize) {
                Individual p1 = select();
                Individual p2 = select();
                Individual c1, c2;
                crossover(p1, p2, c1, c2);
                mutate(c1);
                mutate(c2);
                evaluate(c1);
                evaluate(c2);
                newPop.push_back(c1);
                if ((int)newPop.size() < populationSize)
                    newPop.push_back(c2);
            }
            population = newPop;
        }

        auto endTime = chrono::high_resolution_clock::now();
        double seconds = chrono::duration<double>(endTime - startTime).count();

        cout << "\n========== 运算结果 ==========" << endl;
        cout << "运行时间: " << seconds << " 秒" << endl;

        if (bestIndividual.reached) {
            cout << "成功找到路径！步数: " << bestIndividual.pathLength << endl;
            drawPath();
        }
        else {
            cout << "未在限定代数内找到完整路径。" << endl;
            cout << "当前最接近终点的路径长度: " << bestIndividual.pathLength << endl;
            drawPath();   // 仍然画出当前最好路径
        }
    }

    // 在地图上绘制路径
    void drawPath() {
        // 复制地图
        vector<string> show = { maze, maze + ROWS };

        int x = startX, y = startY;
        show[x][y] = 'S';

        for (int i = 0; i < bestIndividual.pathLength; i++) {
            int dir = bestIndividual.genes[i];
            x += dx[dir];
            y += dy[dir];

            if (x == endX && y == endY) {
                show[x][y] = 'E';
                break;
            }
            if (show[x][y] != 'S' && show[x][y] != 'E') {
                show[x][y] = '*';   // 路径用 * 表示
            }
        }

        cout << "\n最佳路径地图（* 表示路径）：" << endl;
        for (int i = 0; i < ROWS; i++) {
            cout << show[i] << endl;
        }

        // 打印移动序列
        cout << "\n移动序列（前 " << bestIndividual.pathLength << " 步）: ";
        for (int i = 0; i < bestIndividual.pathLength; i++) {
            cout << dirChar[bestIndividual.genes[i]] << " ";
        }
        cout << endl;
    }
};

// ==================== 主函数 ====================
int main() {
    system("cls");
    cout << "========================================" << endl;
    cout << "       遗传算法（GA）迷宫寻径" << endl;
    cout << "========================================" << endl << endl;

    // 参数可根据迷宫复杂度调整
    // 种群大小、最大代数、染色体长度（最大允许步数）
    GeneticMaze ga(300, 800, 100);
    ga.run();

    cout << "\n按任意键退出..." << endl;
    system("pause > nul");
    return 0;
}