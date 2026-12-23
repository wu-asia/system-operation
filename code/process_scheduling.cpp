#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>
#include <algorithm>
#include <numeric>

using namespace std;

// 进程结构体
struct Process {
    char name;                       // 进程名称
    int arrivalTime;                 // 到达时间
    int serviceTime;                 // 服务时间
    int remainingTime;                // 剩余服务时间
    int completionTime = 0;          // 完成时间
    int turnaroundTime = 0;          // 周转时间
    double weightedTurnaroundTime = 0.0; // 带权周转时间
};

// 调度时间片记录
struct ScheduleItem {
    char processName; // 执行进程，'-' 表示 CPU 空闲
    int startTime;
    int endTime;
};

// 初始化进程
vector<Process> createProcesses() {
    return {
        {'A', 0, 3, 3},
        {'B', 2, 6, 6},
        {'C', 4, 4, 4},
        {'D', 6, 5, 5},
        {'E', 8, 2, 2}
    };
}


// 计算进程统计指标
void calculateResults(vector<Process>& processes) {
    for (auto& p : processes) {
        // 计算周转时间
        p.turnaroundTime =
            p.completionTime - p.arrivalTime;

        p.weightedTurnaroundTime =
            static_cast<double>(p.turnaroundTime)
            / p.serviceTime;
    }
}

void printGanttChart(const vector<ScheduleItem>& schedule) {
    cout << endl;
    cout << "进程执行时间图：" << endl;

    if (schedule.empty()) {
        return;
    }

    const int cellWidth = 3;

    // 第一行：输出进程执行区间
    for (const auto& item : schedule) {
        cout << "|";

        int leftSpace = (cellWidth - 1) / 2;
        int rightSpace = cellWidth - 1 - leftSpace;

        cout << string(leftSpace, ' ')
             << item.processName
             << string(rightSpace, ' ');
    }
    cout << "|" << endl;

    // 第二行：输出时间刻度
    cout << left << setw(cellWidth + 1)
         << schedule.front().startTime;

    for (const auto& item : schedule) {
        cout << left << setw(cellWidth + 1)
             << item.endTime;
    }

    cout << endl;
}

// 输出统计结果
void printResults(const vector<Process>& processes) {
    double totalTurnaroundTime = 0.0;
    double totalWeightedTurnaroundTime = 0.0;

    cout << endl;
    cout << left
         << setw(10) << "进程"
         << setw(12) << "到达时间"
         << setw(12) << "服务时间"
         << setw(12) << "完成时间"
         << setw(12) << "周转时间"
         << setw(16) << "带权周转时间"
         << endl;

    cout << endl;

    for (const auto& p : processes) {
        cout << left
             << setw(10) << p.name
             << setw(12) << p.arrivalTime
             << setw(12) << p.serviceTime
             << setw(12) << p.completionTime
             << setw(12) << p.turnaroundTime
             << fixed << setprecision(2)
             << setw(16) << p.weightedTurnaroundTime
             << endl;

        totalTurnaroundTime += p.turnaroundTime;
        totalWeightedTurnaroundTime +=
            p.weightedTurnaroundTime;
    }

    cout << endl;

    cout << "平均周转时间："
         << fixed << setprecision(2)
         << totalTurnaroundTime / processes.size()
         << endl;

    cout << "平均带权周转时间："
         << fixed << setprecision(2)
         << totalWeightedTurnaroundTime / processes.size()
         << endl;
}

// 算法一：抢占式短作业优先（SRTF）
void SRTF(vector<Process>& processes) {
    cout << endl;
    cout << "抢占式短作业优先算法（SRTF）" << endl;

    vector<ScheduleItem> schedule;

    int n = processes.size();
    int completed = 0;
    int currentTime = 0;

    while (completed < n) {
        int selected = -1;

        // 寻找已经到达且剩余时间最短的进程
        for (int i = 0; i < n; i++) {
            if (processes[i].arrivalTime <= currentTime &&
                processes[i].remainingTime > 0) {

                if (selected == -1 ||
                    processes[i].remainingTime <
                    processes[selected].remainingTime) {

                    selected = i;
                }
                else if (
                    processes[i].remainingTime ==
                    processes[selected].remainingTime) {

                    // 剩余时间相同时，优先选择先到达的进程
                    if (processes[i].arrivalTime <
                        processes[selected].arrivalTime) {
                        selected = i;
                    }
                }
            }
        }

        // 没有就绪进程，CPU 空闲
        if (selected == -1) {
            if (!schedule.empty() &&
                schedule.back().processName == '-') {
                schedule.back().endTime++;
            }
            else {
                schedule.push_back({
                    '-', currentTime, currentTime + 1
                });
            }

            currentTime++;
            continue;
        }

        // 执行一个时间单位
        if (!schedule.empty() &&
            schedule.back().processName ==
            processes[selected].name) {

            schedule.back().endTime++;
        }
        else {
            schedule.push_back({
                processes[selected].name,
                currentTime,
                currentTime + 1
            });
        }

        processes[selected].remainingTime--;
        currentTime++;

        // 判断进程是否完成
        if (processes[selected].remainingTime == 0) {
            processes[selected].completionTime = currentTime;
            completed++;
        }
    }

    calculateResults(processes);

    printGanttChart(schedule);
    printResults(processes);
}

// 算法二：时间片轮转（RR）

void RR(vector<Process>& processes, int quantum) {
    cout << endl;
    cout << "时间片轮转算法（RR）" << endl;
    cout << "时间片长度：" << quantum << endl;

    vector<ScheduleItem> schedule;
    queue<int> readyQueue;

    int n = processes.size();
    int currentTime = 0;
    int completed = 0;

    // 标记进程是否已经进入过就绪队列
    vector<bool> entered(n, false);

    while (completed < n) {

        // 将当前时刻已经到达的进程加入队列
        for (int i = 0; i < n; i++) {
            if (!entered[i] &&
                processes[i].arrivalTime <= currentTime) {

                readyQueue.push(i);
                entered[i] = true;
            }
        }

        // 没有就绪进程，CPU 空闲
        if (readyQueue.empty()) {
            if (!schedule.empty() &&
                schedule.back().processName == '-') {
                schedule.back().endTime++;
            }
            else {
                schedule.push_back({
                    '-', currentTime, currentTime + 1
                });
            }

            currentTime++;
            continue;
        }

        // 取出队首进程
        int index = readyQueue.front();
        readyQueue.pop();

        // 执行一个时间片
        int runTime = min(quantum, 
            processes[index].remainingTime);

        if (!schedule.empty() &&
            schedule.back().processName ==
            processes[index].name) {

            schedule.back().endTime += runTime;
        }
        else {
            schedule.push_back({
                processes[index].name,
                currentTime,
                currentTime + runTime
            });
        }

        processes[index].remainingTime -= runTime;
        currentTime += runTime;

        // 先加入时间片内到达的新进程
        for (int i = 0; i < n; i++) {
            if (!entered[i] &&
                processes[i].arrivalTime <= currentTime) {

                readyQueue.push(i);
                entered[i] = true;
            }
        }

        // 当前进程尚未完成，放回队尾
        if (processes[index].remainingTime > 0) {
            readyQueue.push(index);
        }
        else {
            processes[index].completionTime = currentTime;
            completed++;
        }
    }

    calculateResults(processes);

    printGanttChart(schedule);
    printResults(processes);
}


int main() {
    // 设置输出编码环境
    cout << fixed << setprecision(2);

    // 两种算法使用独立的数据副本
    vector<Process> srtfProcesses = createProcesses();
    vector<Process> rrProcesses = createProcesses();

    cout << "操作系统进程调度模拟" << endl;

    // 执行 SRTF 算法
    SRTF(srtfProcesses);

    // 执行 RR 算法，时间片为 1
    RR(rrProcesses, 1);

    cout << "模拟结束" << endl;

    return 0;
}
