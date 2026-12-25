#include <iostream>
#include <vector>
#include <list>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <algorithm>
#include <string>

using namespace std;

const int TOTAL = 400;       // 指令总数
const int PAGE_COUNT = 40;   // 页面总数
const int MIN_CAPACITY = 4;
const int MAX_CAPACITY = 40;

// 页面结构
struct Page {
    int pageNum;       // 页面号
    int count;         // 访问次数
    int A;             // 访问位
    int M;             // 修改位
    int loadTime;      // 调入时间
    int lastAccess;    // 最近访问时间

    Page(int num, int time, bool write)
        : pageNum(num),
          count(1),
          A(1),
          M(write ? 1 : 0),
          loadTime(time),
          lastAccess(time) {}
};

// 算法运行结果
struct Result {
    int hits = 0;
    int faults = 0;
    int replacements = 0;
    int writeBacks = 0;

    double hitRate = 0.0;
};

// 一次实验使用的统一访问序列
struct TestData {
    vector<int> instructions;
    vector<int> pages;
    vector<bool> writes;
};

// 生成测试数据
TestData generateTestData() {
    TestData data;

    srand(2026);

    for (int i = 0; i < TOTAL; ++i) {
        int instruction = rand() % 400;

        data.instructions.push_back(instruction);

        // 每10条指令对应一个页面
        data.pages.push_back(instruction / 10);

        // 额外生成读写标志：0为读，1为写
        data.writes.push_back(rand() % 2 == 1);
    }

    return data;
}

// 创建新页面
Page createPage(int pageNum, int time, bool write) {
    return Page(pageNum, time, write);
}

// 查找页面
list<Page>::iterator findPage(
    list<Page>& frames, int pageNum
) {
    for (auto it = frames.begin(); it != frames.end(); ++it) {
        if (it->pageNum == pageNum) {
            return it;
        }
    }

    return frames.end();
}

// 计算命中率
void calculateHitRate(Result& result) {
    result.hitRate =
        static_cast<double>(result.hits) / TOTAL * 100.0;
}

// 获取页面下一次访问位置
int getNextUse(
    const vector<int>& pages,
    int currentTime,
    int pageNum
) {
    for (int i = currentTime + 1; i < TOTAL; ++i) {
        if (pages[i] == pageNum) {
            return i;
        }
    }

    // 后续不再访问，返回无穷远标记
    return TOTAL + 1;
}

// 获取 CLOCK 链表中的下一个迭代器
list<Page>::iterator nextCircular(
    list<Page>& frames,
    list<Page>::iterator it
) {
    ++it;

    if (it == frames.end()) {
        it = frames.begin();
    }

    return it;
}

// 1. OPT 最佳置换算法
Result OPT(
    const vector<int>& pages,
    const vector<bool>& writes,
    int capacity
) {
    Result result;
    list<Page> frames;

    for (int i = 0; i < TOTAL; ++i) {
        int pageNum = pages[i];
        auto it = findPage(frames, pageNum);

        // 页面命中
        if (it != frames.end()) {
            result.hits++;

            it->count++;
            it->A = 1;
            it->lastAccess = i;

            if (writes[i]) {
                it->M = 1;
            }
        }
        // 页面缺页
        else {
            result.faults++;

            Page newPage = createPage(pageNum, i, writes[i]);

            // 尚有空闲物理块
            if (static_cast<int>(frames.size()) < capacity) {
                frames.push_back(newPage);
            }
            // 内存已满，进行置换
            else {
                auto victim = frames.begin();
                int farthest = -1;

                for (auto p = frames.begin(); p != frames.end(); ++p) {
                    int next = getNextUse(pages, i, p->pageNum);

                    if (next > farthest) {
                        farthest = next;
                        victim = p;
                    }
                }

                if (victim->M == 1) {
                    result.writeBacks++;
                }

                *victim = newPage;
                result.replacements++;
            }
        }
    }

    calculateHitRate(result);
    return result;
}

// 2. FIFO 先进先出算法
Result FIFO(
    const vector<int>& pages,
    const vector<bool>& writes,
    int capacity
) {
    Result result;
    list<Page> frames;

    for (int i = 0; i < TOTAL; ++i) {
        int pageNum = pages[i];
        auto it = findPage(frames, pageNum);

        if (it != frames.end()) {
            result.hits++;

            it->count++;
            it->A = 1;
            it->lastAccess = i;

            if (writes[i]) {
                it->M = 1;
            }
        }
        else {
            result.faults++;

            Page newPage = createPage(pageNum, i, writes[i]);

            if (static_cast<int>(frames.size()) < capacity) {
                frames.push_back(newPage);
            }
            else {
                auto victim = frames.begin();

                if (victim->M == 1) {
                    result.writeBacks++;
                }

                // 淘汰最早进入内存的页面
                frames.pop_front();
                frames.push_back(newPage);

                result.replacements++;
            }
        }
    }

    calculateHitRate(result);
    return result;
}

// 3. LRU 最近最久未使用算法
Result LRU(
    const vector<int>& pages,
    const vector<bool>& writes,
    int capacity
) {
    Result result;
    list<Page> frames;

    for (int i = 0; i < TOTAL; ++i) {
        int pageNum = pages[i];
        auto it = findPage(frames, pageNum);

        if (it != frames.end()) {
            result.hits++;

            it->count++;
            it->A = 1;
            it->lastAccess = i;

            if (writes[i]) {
                it->M = 1;
            }
        }
        else {
            result.faults++;

            Page newPage = createPage(pageNum, i, writes[i]);

            if (static_cast<int>(frames.size()) < capacity) {
                frames.push_back(newPage);
            }
            else {
                // 查找最近最久未使用的页面
                auto victim = frames.begin();

                for (auto p = frames.begin(); p != frames.end(); ++p) {
                    if (p->lastAccess < victim->lastAccess) {
                        victim = p;
                    }
                }

                if (victim->M == 1) {
                    result.writeBacks++;
                }

                *victim = newPage;
                result.replacements++;
            }
        }
    }

    calculateHitRate(result);
    return result;
}

// 4. LFU 最少使用算法
Result LFU(
    const vector<int>& pages,
    const vector<bool>& writes,
    int capacity
) {
    Result result;
    list<Page> frames;

    for (int i = 0; i < TOTAL; ++i) {
        int pageNum = pages[i];
        auto it = findPage(frames, pageNum);

        if (it != frames.end()) {
            result.hits++;

            it->count++;
            it->A = 1;
            it->lastAccess = i;

            if (writes[i]) {
                it->M = 1;
            }
        }
        else {
            result.faults++;

            Page newPage = createPage(pageNum, i, writes[i]);

            if (static_cast<int>(frames.size()) < capacity) {
                frames.push_back(newPage);
            }
            else {
                // 访问次数最少者优先淘汰
                auto victim = frames.begin();

                for (auto p = frames.begin(); p != frames.end(); ++p) {
                    if (p->count < victim->count ||
                        (p->count == victim->count &&
                         p->loadTime < victim->loadTime)) {
                        victim = p;
                    }
                }

                if (victim->M == 1) {
                    result.writeBacks++;
                }

                *victim = newPage;
                result.replacements++;
            }
        }
    }

    calculateHitRate(result);
    return result;
}

// 5. NRU 最近未使用算法
Result NRU(
    const vector<int>& pages,
    const vector<bool>& writes,
    int capacity
) {
    Result result;
    list<Page> frames;

    for (int i = 0; i < TOTAL; ++i) {

        // 每执行10条指令，清除所有驻留页面的访问位
        if (i > 0 && i % 10 == 0) {
            for (auto& p : frames) {
                p.A = 0;
            }
        }

        int pageNum = pages[i];
        auto it = findPage(frames, pageNum);

        if (it != frames.end()) {
            result.hits++;

            it->count++;
            it->A = 1;
            it->lastAccess = i;

            if (writes[i]) {
                it->M = 1;
            }
        }
        else {
            result.faults++;

            Page newPage = createPage(pageNum, i, writes[i]);

            if (static_cast<int>(frames.size()) < capacity) {
                frames.push_back(newPage);
            }
            else {
                // NRU分类：
                // 0: (0,0)
                // 1: (0,1)
                // 2: (1,0)
                // 3: (1,1)
                auto victim = frames.begin();
                int minClass = 4;

                for (auto p = frames.begin(); p != frames.end(); ++p) {
                    int pageClass = p->A * 2 + p->M;

                    if (pageClass < minClass) {
                        minClass = pageClass;
                        victim = p;
                    }
                }

                if (victim->M == 1) {
                    result.writeBacks++;
                }

                *victim = newPage;
                result.replacements++;
            }
        }
    }

    calculateHitRate(result);
    return result;
}

// 6. CLOCK 基本时钟置换算法
Result CLOCK(
    const vector<int>& pages,
    const vector<bool>& writes,
    int capacity
) {
    Result result;
    list<Page> frames;

    auto hand = frames.end();

    for (int i = 0; i < TOTAL; ++i) {
        int pageNum = pages[i];
        auto it = findPage(frames, pageNum);

        // 页面命中
        if (it != frames.end()) {
            result.hits++;

            it->count++;
            it->A = 1;
            it->lastAccess = i;

            if (writes[i]) {
                it->M = 1;
            }
        }
        else {
            result.faults++;

            Page newPage = createPage(pageNum, i, writes[i]);

            // 有空闲物理块
            if (static_cast<int>(frames.size()) < capacity) {
                frames.push_back(newPage);

                if (static_cast<int>(frames.size()) == capacity) {
                    hand = frames.begin();
                }
            }
            else {
                // 查找 A=0 的页面
                while (hand->A == 1) {
                    hand->A = 0;
                    hand = nextCircular(frames, hand);
                }

                if (hand->M == 1) {
                    result.writeBacks++;
                }

                *hand = newPage;
                result.replacements++;

                hand = nextCircular(frames, hand);
            }
        }
    }

    calculateHitRate(result);
    return result;
}

// 7. 改进 CLOCK 算法
Result EnhancedCLOCK(
    const vector<int>& pages,
    const vector<bool>& writes,
    int capacity
) {
    Result result;
    list<Page> frames;

    auto hand = frames.end();

    for (int i = 0; i < TOTAL; ++i) {
        int pageNum = pages[i];
        auto it = findPage(frames, pageNum);

        if (it != frames.end()) {
            result.hits++;

            it->count++;
            it->A = 1;
            it->lastAccess = i;

            if (writes[i]) {
                it->M = 1;
            }
        }
        else {
            result.faults++;

            Page newPage = createPage(pageNum, i, writes[i]);

            if (static_cast<int>(frames.size()) < capacity) {
                frames.push_back(newPage);

                if (static_cast<int>(frames.size()) == capacity) {
                    hand = frames.begin();
                }
            }
            else {
                auto victim = frames.end();

                // 改进CLOCK：
                // 第一类：优先查找 (0,0)
                // 第二类：其次查找 (0,1)
                while (victim == frames.end()) {

                    // 第一轮：寻找 (0,0)
                    auto p = hand;

                    do {
                        if (p->A == 0 && p->M == 0) {
                            victim = p;
                            break;
                        }

                        p = nextCircular(frames, p);
                    } while (p != hand);

                    if (victim != frames.end()) {
                        break;
                    }

                    // 第二轮：寻找 (0,1)，同时清除访问位
                    p = hand;

                    do {
                        if (p->A == 0 && p->M == 1) {
                            victim = p;
                            break;
                        }

                        if (p->A == 1) {
                            p->A = 0;
                        }

                        p = nextCircular(frames, p);
                    } while (p != hand);
                }

                if (victim->M == 1) {
                    result.writeBacks++;
                }

                *victim = newPage;
                result.replacements++;

                // 时钟指针移动到被置换页面的下一个位置
                hand = nextCircular(frames, victim);
            }
        }
    }

    calculateHitRate(result);
    return result;
}

// 打印单组算法结果
void printResult(
    const string& name,
    const Result& result
) {
    cout << left << setw(14) << name
         << right << setw(10) << result.hits
         << setw(10) << result.faults
         << setw(10) << result.replacements
         << setw(12) << result.writeBacks
         << setw(11) << fixed << setprecision(2)
         << result.hitRate << "%" << endl;
}

// 主函数
int main() {
    // 生成一次统一测试数据
    TestData data = generateTestData();

    cout << "请求页式存储管理实验" << endl;
    cout << "指令总数：" << TOTAL << endl;
    cout << "页面总数：" << PAGE_COUNT << endl;
    cout << "物理块范围：" << MIN_CAPACITY
         << "-" << MAX_CAPACITY << endl;
    cout << "随机种子：2026" << endl;
    cout << endl;
    cout << "页面访问序列已生成，所有算法共用同一序列。" << endl;

    // 不同物理块数量
    for (int capacity = MIN_CAPACITY;
         capacity <= MAX_CAPACITY;
         ++capacity) {

        cout << endl;
        cout << "物理块数量：" << capacity << endl;
        cout << endl;

        cout << left << setw(14) << "算法"
             << right << setw(10) << "命中次数"
             << setw(10) << "缺页次数"
             << setw(10) << "置换次数"
             << setw(12) << "脏页写回"
             << setw(12) << "命中率" << endl;

        cout << "--------------------------------------------------------"
             << endl;

        vector<pair<string, Result>> results;

        results.push_back({
            "OPT",
            OPT(data.pages, data.writes, capacity)
        });

        results.push_back({
            "FIFO",
            FIFO(data.pages, data.writes, capacity)
        });

        results.push_back({
            "LRU",
            LRU(data.pages, data.writes, capacity)
        });

        results.push_back({
            "LFU",
            LFU(data.pages, data.writes, capacity)
        });

        results.push_back({
            "NRU",
            NRU(data.pages, data.writes, capacity)
        });

        results.push_back({
            "CLOCK",
            CLOCK(data.pages, data.writes, capacity)
        });

        results.push_back({
            "Enhanced CLOCK",
            EnhancedCLOCK(data.pages, data.writes, capacity)
        });

        for (const auto& item : results) {
            printResult(item.first, item.second);

            // 检查命中次数和缺页次数
            if (item.second.hits + item.second.faults != TOTAL) {
                cerr << "错误：命中次数与缺页次数之和不等于400！"
                     << endl;
                return 1;
            }

            // 检查置换次数
            if (item.second.replacements > item.second.faults) {
                cerr << "错误：置换次数大于缺页次数！"
                     << endl;
                return 1;
            }
        }
    }

    cout << endl;
    cout << "所有算法测试完成，统计检查通过！" << endl;

    return 0;
}
