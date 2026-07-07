#include<iostream>
#include<mutex>
#include<condition_variable>
#include<chrono>
#include<thread>
using namespace std;
mutex mtx;
condition_variable cv;
bool ready = false;
void cook() {
	this_thread::sleep_for(chrono::seconds(3));
	lock_guard<mutex>lg(mtx);
	ready = true;
	cout << "厨师：饭好了！" << endl;
	cv.notify_one();
}

void customer_poll() {
	cout << "----------轮询----------" << endl;
	cout << "顾客：点餐" << endl;
	while (true) {
		mtx.lock();
		if (ready) {
			mtx.unlock();
			break;
		}
		mtx.unlock();
	}
	cout << "顾客：吃饭了！" << endl;
}

void customer_wait() {
	cout << "----------wait----------" << endl;
	cout << "顾客：点餐" << endl;
	unique_lock<mutex>ul(mtx);
	cv.wait(ul, [] {return ready; });
	cout << "顾客：开饭了！" << endl;
}

int main() {
	thread t1(cook);
	thread t2(customer_poll);
	t1.join();
	t2.join();
	ready = false;
	thread t3(cook);
	thread t4(customer_wait);
	t3.join();
	t4.join();
	system("pause");
	return 0;
}