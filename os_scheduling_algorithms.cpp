#include<iostream>
#include<algorithm>
#include<vector>
#include<iomanip>
#include<ctime>
#include<cstdlib>
#include<queue>
using namespace std;

//设计Process进程结构体
struct Process {
	int name;
	int arrivalTime;//到达时间
	int burstTime;//执行时间
	int completionTime;//完成时间
	int waitTime;//等待时间
	int turnAroundTime;//周转时间
	bool isCompleted;//(SJF)标记位：记录进程是否执行完毕
	int priority;//优先级
  bool done=false;
};

//实现打印
void printTable(const vector<Process>& processes) {
	cout << left << setw(10) << "进程ID"
		<< setw(10) << "到达时间"
		<< setw(10) << "优先级"
		<< setw(10) << "执行时间"
		<< setw(10) << "周转时间"
		<< setw(10) << "等待时间"
		<< setw(10) << "完成时间" << endl;
	double TotalTT = 0, totalWT = 0;
	for (int i = 0; i < processes.size(); i++) {
		TotalTT += processes[i].turnAroundTime;
		totalWT += processes[i].waitTime;
		cout << left << setw(10) << processes[i].name
			<< setw(10) << processes[i].arrivalTime
			<< setw(10) << processes[i].priority
			<< setw(10) << processes[i].burstTime
			<< setw(10) << processes[i].turnAroundTime
			<< setw(10) << processes[i].waitTime
			<< setw(10) << processes[i].completionTime << endl;
	}
	cout << "平均周转时间：" << fixed << setprecision(2) << TotalTT / processes.size() << endl;
	cout << "平均等待时间：" << fixed << setprecision(2) << totalWT / processes.size() << endl;
}

//按arrivalTmie排序
bool cmpProcess_arrival(Process& a,Process& b) {
	return a.arrivalTime < b.arrivalTime;
}

//实现FCFS
void calculateFCFS(vector<Process>& processes) {
	sort(processes.begin(), processes.end(),cmpProcess_arrival);
	int currentTime = 0;
	for (int i = 0; i < processes.size(); i++) {
		if (currentTime < processes[i].arrivalTime) {
			currentTime = processes[i].arrivalTime;//CPU等待
		}
		processes[i].completionTime = currentTime + processes[i].burstTime;
		processes[i].turnAroundTime = processes[i].completionTime - processes[i].arrivalTime;
		processes[i].waitTime = processes[i].turnAroundTime - processes[i].burstTime;
		currentTime += processes[i].burstTime;
	}
}

//实现优先级调度算法(非抢占式)
void calculatePriority(vector<Process>& processes) {
	int n = processes.size();
	int completed = 0;
	int currentTime = 0;
	while (completed < n) {
		int idx = -1;
		for (int i = 0; i < n; i++) {
			if (!processes[i].done && processes[i].arrivalTime <= currentTime) {
				if (idx == -1 || processes[i].priority < processes[idx].priority) {
					idx = i;
				}
			}
		}
     if (idx == -1) {
          currentTime++;
          continue;
		}
		processes[idx].completionTime = currentTime + processes[idx].burstTime;
		processes[idx].turnAroundTime = processes[idx].completionTime - processes[idx].arrivalTime;
		processes[idx].waitTime = processes[idx].turnAroundTime - processes[idx].burstTime;
		currentTime += processes[idx].burstTime;
		processes[idx].done = true;
		completed++;
	}
	
} 

//实现SJF
void calculateSJF(vector<Process>& proc) {
	int n = proc.size();
	int completed = 0;
	int currentTime = 0;
	for (int i = 0; i < proc.size(); i++) {
		proc[i].isCompleted = false;}
	while (completed != n) {
		int idx = -1;
		int minBurst = 1e9;
		for (int i = 0; i < n; i++) {
			if (proc[i].arrivalTime <= currentTime && !proc[i].isCompleted) {
				if (proc[i].burstTime < minBurst) {
					minBurst = proc[i].burstTime;
					idx = i;}
				else if (proc[i].burstTime == currentTime) {
					if (proc[i].arrivalTime < proc[idx].arrivalTime) {
						idx = i;}
				}
			}
		}
		if (idx != -1) {
			proc[idx].completionTime = currentTime + proc[idx].burstTime;
			proc[idx].turnAroundTime = proc[idx].completionTime - proc[idx].arrivalTime;
			proc[idx].waitTime = proc[idx].turnAroundTime - proc[idx].burstTime;
			proc[idx].isCompleted = true;
			completed++;
			currentTime = proc[idx].completionTime;}
		else {
			currentTime++;}
	}
}

int main() {
	srand(time(0));
	vector<Process> processes;
	for (int i = 1; i <= 5; i++) {
		Process p;
		p.name = i;
		p.arrivalTime = rand() % 11;
		p.burstTime = (rand() % 10) + 1;
		p.priority = (rand() % 5)+1;
		processes.push_back(p);
	}
	cout << "FCFS" << endl;
	calculateFCFS(processes);
	printTable(processes);
	cout << endl;
	cout << "优先级调度算法（非抢占式）" << endl;
	calculatePriority(processes);
	printTable(processes);
	cout << endl;
	cout << "SJF" << endl;
	calculateSJF(processes);
	printTable(processes);
	cout << endl;
	return 0;
}



//
////RR
////
//#include<iostream>
//#include<algorithm>
//#include<vector>
//#include<iomanip>
//#include<ctime>
//#include<cstdlib>
//#include<queue>
//using namespace std;
//
////设计Process进程结构体
//struct Process {
//	int name;
//	int arrivalTime;//到达时间
//	int burstTime;//执行时间
//	int completionTime;//完成时间
//	int waitTime;//等待时间
//	int turnAroundTime;//周转时间
//	bool done = false;
//	bool in_queue = false;
//	int remainingTime;
//};
//
////实现打印
//void printTable(const vector<Process>& processes) {
//	cout << left << setw(10) << "进程ID"
//		<< setw(10) << "到达时间"
//		<< setw(10) << "执行时间"
//		<< setw(10) << "周转时间"
//		<< setw(10) << "等待时间"
//		<< setw(10) << "完成时间" << endl;
//	double TotalTT = 0, totalWT = 0;
//	for (int i = 0; i < processes.size(); i++) {
//		TotalTT += processes[i].turnAroundTime;
//		totalWT += processes[i].waitTime;
//		cout << left << setw(10) << processes[i].name
//			<< setw(10) << processes[i].arrivalTime
//			<< setw(10) << processes[i].burstTime
//			<< setw(10) << processes[i].turnAroundTime
//			<< setw(10) << processes[i].waitTime
//			<< setw(10) << processes[i].completionTime << endl;
//	}
//	cout << "平均周转时间：" << fixed << setprecision(2) << TotalTT / processes.size() << endl;
//	cout << "平均等待时间：" << fixed << setprecision(2) << totalWT / processes.size() << endl;
//}
//
////按arrivalTmie排序
//bool cmpProcess_arrival(Process& a, Process& b) {
//	return a.arrivalTime < b.arrivalTime;
//}
//
////RR算法实现
//void calculateRR(vector<Process>& processes, int Quantum) {
//	int completed = 0;
//	int time = 0;
//	int n = processes.size();
//	queue<int> ready_queue;//就绪队列
//	sort(processes.begin(), processes.end(), cmpProcess_arrival);
//	while (completed < n) {
//		for (int i = 0; i < n; i++) {
//			if (processes[i].arrivalTime <= time && !processes[i].done && !processes[i].in_queue) {
//				ready_queue.push(i);
//				processes[i].in_queue = true;
//			}
//		}
//		if (ready_queue.empty()) {
//			bool allArrive = true;
//			int temp = INT_MAX;
//			for (int i = 0; i < n; i++) {
//				if (!processes[i].done) {
//					allArrive = false;
//					if (processes[i].remainingTime > 0) {
//						temp = min(temp, processes[i].arrivalTime);
//					}
//				}
//				
//				
//			}
//			if (allArrive)break;
//			time = temp;
//			continue;
//		}
//		int idx = ready_queue.front();
//		ready_queue.pop();
//		processes[idx].in_queue = false;
//		int exec_time = min(Quantum, processes[idx].remainingTime);
//		processes[idx].remainingTime -= exec_time;
//		time += exec_time;
//
//		
//		for (int i = 0; i < n; i++) {
//			if (processes[i].arrivalTime <= time && !processes[i].done && !processes[i].in_queue && i != idx) {
//				ready_queue.push(i);
//				processes[i].in_queue = true;
//			}
//		}
//
//		//把剩余加入队尾，所以前提是再检查是否有进程可进到队尾
//		if (processes[idx].remainingTime > 0) {
//			ready_queue.push(idx);
//			processes[idx].in_queue = true;
//		}
//		else {
//			completed++;
//			processes[idx].completionTime = time;
//			processes[idx].turnAroundTime = time - processes[idx].arrivalTime;
//			processes[idx].waitTime = processes[idx].turnAroundTime - processes[idx].burstTime;
//			processes[idx].done = true;
//		}
//			
//
//
//	}
//	
//	
//}
//
//int main(){
//	srand(time(0));
//	vector<Process> processes;
//	for (int i = 1; i <= 5; i++) {
//		Process p;
//		p.name = i;
//		p.arrivalTime = rand() % 11;
//		p.burstTime = (rand() % 10) + 1;
//		p.remainingTime = p.burstTime;
//		processes.push_back(p);
//		
//	}
//	cout << "RR" << endl;
//	calculateRR(processes,3);
//	printTable(processes);
//	cout << endl;
//	return 0;
//}




////实时系统调度算法
//#include<iostream>
//#include<algorithm>
//#include<vector>
//#include<iomanip>
//#include<ctime>
//#include<cstdlib>
//#include<queue>
//using namespace std;
//
////设计Process进程结构体
//struct Process {
//	int name;
//	int arrivalTime;//到达时间
//	int burstTime;//执行时间
//	int deadline;//截止日期
//	int completionTime;//完成时间
//	int waitTime;//等待时间
//	int turnAroundTime;//周转时间
//	int beginTime;//(第一次)开始时间
//	int remaining = 0;//剩余执行时间
//	bool started = false;
//	bool done = false;
//};
//
////实现打印
//void printTable(const vector<Process>& processes) {
//	cout << left << setw(10) << "进程ID"
//		<< setw(10) << "到达时间"
//		<< setw(10) << "截止时间"
//		<< setw(10) << "执行时间"
//		<< setw(10) << "开始时间"
//		<< setw(10) << "周转时间"
//		<< setw(10) << "等待时间"
//		<< setw(10) << "完成时间" << endl;
//	double TotalTT = 0, totalWT = 0;
//	for (int i = 0; i < processes.size(); i++) {
//		TotalTT += processes[i].turnAroundTime;
//		totalWT += processes[i].waitTime;
//		cout << left << setw(10) << processes[i].name
//			<< setw(10) << processes[i].arrivalTime
//			<< setw(10) << processes[i].deadline
//			<< setw(10) << processes[i].burstTime
//			<< setw(10) << processes[i].beginTime
//			<< setw(10) << processes[i].turnAroundTime
//			<< setw(10) << processes[i].waitTime
//			<< setw(10) << processes[i].completionTime << endl;
//	}
//	cout << "平均周转时间：" << fixed << setprecision(2) << TotalTT / processes.size() << endl;
//	cout << "平均等待时间：" << fixed << setprecision(2) << totalWT / processes.size() << endl;
//}
//
//bool cmpProcess_Deadline(Process &a,Process &b) {
//	return a.deadline < b.deadline;
//}
//
////实现EDF调度算法(非抢占式)
//void EDF_NonPreemptive(vector<Process>& processes) {
//	int time = 0;
//	int completed = 0;
//	int n = processes.size();
//	while (completed < n) {
//		int idx = -1;
//		for (int i = 0; i < n; i++) {
//			if (!processes[i].done && processes[i].arrivalTime <= time) {
//				if (idx == -1 || processes[i].deadline < processes[idx].deadline) {
//					idx = i;
//				}
//			}
//		}
//		if (idx == -1) {
//			time++;
//			continue;
//		}
//		processes[idx].beginTime = time;
//		processes[idx].completionTime = time + processes[idx].burstTime;
//		processes[idx].turnAroundTime = processes[idx].completionTime - processes[idx].arrivalTime;
//		processes[idx].waitTime = processes[idx].turnAroundTime - processes[idx].arrivalTime;
//		time += processes[idx].burstTime;
//		processes[idx].done = true;
//		completed++;
//	}
//} 
//
////实现EDF调度算法(抢占式)
//void EDF_Preemptive(vector<Process>& processes) {
//	int time = 0;
//	int completed = 0;
//	int n = processes.size();
//	int lastIdx = -1;
//	for (auto& p : processes) {
//		p.remaining = p.burstTime;
//	}
//	while (completed < n) {
//		int idx = -1;
//		for (int i = 0; i < n; i++) {
//			if (!processes[i].done && processes[i].arrivalTime <= time) {
//				if (idx == -1 || processes[i].deadline < processes[idx].deadline) {
//					idx = i;
//				}
//			}
//		}
//		if (idx == -1) {
//			time++;
//			continue;
//		}
//		if (!processes[idx].started) {
//			processes[idx].beginTime = time;
//			processes[idx].started = true;
//		}
//
//		if (idx != lastIdx) {
//			cout << "时间" << time << "切换到进程" << processes[idx].name;
//			lastIdx = idx;
//		}
//		processes[idx].remaining--;
//		time++;
//		if (processes[idx].remaining == 0) {
//			processes[idx].completionTime = time;
//			processes[idx].turnAroundTime = processes[idx].completionTime - processes[idx].arrivalTime;
//			processes[idx].waitTime = processes[idx].turnAroundTime - processes[idx].burstTime;
//			processes[idx].done = true;
//			completed++;
//			lastIdx = -1;
//		}
//	}
//
//
//
//}
//
//int main() {
//	vector<Process> processes1 = { {1,0,4,8 }, {2, 1, 1, 10}, {3, 2, 3, 9}, {4, 1, 3, 5}};
//	cout << "最早截止时间优先（非抢占式）" << endl;
//	EDF_NonPreemptive(processes1);
//	printTable(processes1);
//	cout << endl;
//	vector<Process> processes = { {1,0,4,8 }, {2, 1, 1, 10}, {3, 2, 3, 9}, {4, 1, 3, 5} };
//	cout << "最早截止时间优先（抢占式）" << endl;
//	EDF_Preemptive(processes);
//	printTable(processes);
//	cout << endl;
//	return 0;
//}