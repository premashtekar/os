#include <iostream>
#include <vector>
#include <iomanip>
#include <algorithm>
using namespace std;

struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int completion_time;
    int turnaround_time;
    int waiting_time;
};

void calculateFCFS(vector<Process>& processes) {
    int current_time = 0;
    int n = processes.size();

    sort(processes.begin(), processes.end(),
         [](const Process& a, const Process& b) {
             if(a.arrival_time == b.arrival_time)
                 return a.pid < b.pid;
             return a.arrival_time < b.arrival_time;
         });

    for (int i = 0; i < n; i++) {
        if(current_time < processes[i].arrival_time) {
            current_time = processes[i].arrival_time;
        }
        processes[i].completion_time = current_time + processes[i].burst_time;
        processes[i].turnaround_time = processes[i].completion_time - processes[i].arrival_time;
        processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
        current_time = processes[i].completion_time;
    }
}

void displayResults(const vector<Process>& processes) {
    cout << "\n" << string(80, '=') << endl;
    cout << "FCFS Scheduling Results" << endl;
    cout << string(80, '=') << endl;
    cout << left << setw(10) << "Process"
         << setw(15) << "AT"
         << setw(15) << "BT"
         << setw(20) << "CT"
         << setw(20) << "TAT"
         << setw(15) << "WT" << endl;
    cout << string(80, '-') << endl;

    float total_tat = 0, total_wt = 0;
    for (const auto& p : processes) {
        cout << left << setw(10) << ("P" + to_string(p.pid))
             << setw(15) << p.arrival_time
             << setw(15) << p.burst_time
             << setw(20) << p.completion_time
             << setw(20) << p.turnaround_time
             << setw(15) << p.waiting_time << endl;
        total_tat += p.turnaround_time;
        total_wt += p.waiting_time;
    }

    cout << string(80, '-') << endl;
    cout << "\nAverage Turnaround Time = " << fixed << setprecision(2)
         << total_tat / processes.size() << endl;
    cout << "Average Waiting Time = " << fixed << setprecision(2)
         << total_wt / processes.size() << endl;
}

void displayGanttChart(const vector<Process>& processes) {
    cout << "\n" << string(80, '=') << endl;
    cout << "Gantt Chart" << endl;
    cout << string(80, '=') << endl;

    cout << " ";
    for (const auto& p : processes) {
        cout << "+---------";
    }
    cout << "+\n";

    cout << " ";
    for (const auto& p : processes) {
        cout << "| P" << p.pid << "     ";
    }
    cout << "|\n";

    cout << " ";
    for (const auto& p : processes) {
        cout << "+---------";
    }
    cout << "+\n";

    cout << processes[0].arrival_time;
    for (const auto& p : processes) {
        cout << "         " << p.completion_time;
    }
    cout << endl;
}

int main() {
    int n;
    cout << string(80, '=') << endl;
    cout << "First Come First Serve (FCFS) CPU Scheduling Algorithm" << endl;
    cout << string(80, '=') << endl;
    cout << "\nEnter number of processes: ";
    cin >> n;

    vector<Process> processes(n);

    cout << "\nEnter process details:\n";
    for (int i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        cout << "\nProcess " << i + 1 << ":\n";
        cout << "  Arrival Time: ";
        cin >> processes[i].arrival_time;
        cout << "  Burst Time: ";
        cin >> processes[i].burst_time;
    }

    calculateFCFS(processes);
    displayResults(processes);
    displayGanttChart(processes);

    return 0;
}
