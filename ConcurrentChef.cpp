#include<iostream>
#include<mutex>
#include<queue>
#include<condition_variable>
#include<thread>
#include<chrono>
using namespace std;

mutex mtx;
queue<int>serving_area;//待餐区

const int MAX_DISHES_serving = 5;//待餐区最大容量
const int TOTAL_DISHES_cook = 10;
const int MAX_CUSTOMER = 10;
condition_variable cv_full;
condition_variable cv_empty;

int dishes_done;

void cook() {
    while (dishes_done < TOTAL_DISHES_cook) {
        unique_lock<mutex>ul(mtx);
        cv_full.wait(ul, [] {return serving_area.size() < MAX_DISHES_serving; });
        dishes_done++;
        serving_area.push(dishes_done);
        cv_empty.notify_all();
        cout << "厨师做了菜： " << dishes_done << " 待餐区大小：" << serving_area.size() << endl;
        ul.unlock();
        this_thread::sleep_for(chrono::seconds(1));
    }
}

void customer(int id) {//每个顾客只能取一道菜
        unique_lock<mutex>ul(mtx);
        cv_empty.wait(ul, [] {return !empty(serving_area) || dishes_done >= TOTAL_DISHES_cook; });
        //可以取餐（有饭）||直接退出（菜数达最大了）

        if (!empty(serving_area) ) {
           int dishes = serving_area.front();
        serving_area.pop();
        cv_full.notify_one();
        cout << "顾客" << id << " 取了菜：" << dishes << " 待餐区还有：" << serving_area.size() << "道菜" << endl;
        ul.unlock();
        this_thread::sleep_for(chrono::seconds(1));
        }
}

int main() {
    thread t1(cook);
    thread t2[MAX_CUSTOMER];
    for (int i = 0; i < MAX_CUSTOMER; i++) {
        t2[i] = thread(customer, i + 1);
    }
    t1.join();
    for (int i = 0; i < MAX_CUSTOMER; i++) {
        t2[i].join();
    }
    cout << "餐馆结束营业" << endl;
    return 0;
}

//
//
