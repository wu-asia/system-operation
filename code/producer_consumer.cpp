#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>

using namespace std;

// 仓库参数
const int K = 5;             // 仓库容量
const int TOTAL = 10;        // 总生产产品数量

// 循环缓冲区
vector<int> buffer(K, 0);

int in = 0;                  // 下一个存放位置
int out = 0;                 // 下一个取出位置
int count = 0;               // 当前库存数量

bool finished = false;       // 生产者是否完成生产

// 同步工具
mutex mtx;
// 不空
condition_variable notFull;
// 不满
condition_variable notEmpty;

// 生产者线程
void producer() {
    for (int item = 1; item <= TOTAL; ++item) {

        // 模拟生产产品所需时间
        this_thread::sleep_for(chrono::milliseconds(80));

        unique_lock<mutex> lock(mtx);

        // 仓库已满，生产者等待
        while (std::count == K) {
            cout << "(阻塞)生产者：仓库已满，等待空位。" << endl;
            notFull.wait(lock);
            if (count < K) {
                cout << "(唤醒)生产者：仓库出现空位，继续生产。" << endl;
            }
        }

        // 将产品放入缓冲区
        buffer[in] = item;
        in = (in + 1) % K;
        count++;

        cout << "(生产)产品" << item
             << "，当前库存：" << count << "/" << K << endl;

        // 通知消费者有新产品
        notEmpty.notify_one();
    }

    // 所有产品生产完毕
    {
        lock_guard<mutex> lock(mtx);
        finished = true;
    }

    notEmpty.notify_all();
    cout << "生产者：所有产品生产完毕。" << endl;
}

// 消费者线程
void consumer() {
    while (true) {
        unique_lock<mutex> lock(mtx);

        // 仓库为空且生产者尚未完成，消费者等待
        while (count == 0 && !finished) {
            cout << "(阻塞)消费者：仓库为空，等待产品。" << endl;
            notEmpty.wait(lock);

            if (count > 0) {

            }
        }

        // 生产结束且仓库为空，消费者退出
        if (count == 0 && finished) {
            break;
        }

        // 从缓冲区取出产品                cout << "(唤醒)消费者：有新产品入库，继续消费。" << endl;
        int item = buffer[out];
        buffer[out] = 0;

        out = (out + 1) % K;
        count--;

        cout << "(消费) 产品 " << item
             << "，当前库存：" << count << "/" << K << endl;

        // 通知生产者有空位
        notFull.notify_one();

        lock.unlock();

        // 模拟消费产品所需时间
        this_thread::sleep_for(chrono::milliseconds(250));
    }

    cout << "消费者：所有产品消费完毕。" << endl;
}

int main() {
    cout << "生产者-消费者实验" << endl;
    cout << "仓库容量：" << K << endl;
    cout << "生产总量：" << TOTAL << endl;
    cout << endl;
    // 先启动消费者，使其能够演示空仓等待
    thread tConsumer(consumer);

    // 延迟启动生产者
    this_thread::sleep_for(chrono::milliseconds(500));

    thread tProducer(producer);

    // 等待两个线程执行完毕
    tProducer.join();
    tConsumer.join();

    cout << endl;
    cout << "实验结束！" << endl;

    return 0;
}