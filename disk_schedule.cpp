#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int main() {
    int n, head, totalmovement = 0;

    cout << "Enter the number of requests: ";
    cin >> n;

    vector<int> requests(n);
    cout << "Enter the request sequence: ";
    for (int i = 0; i < n; i++) {
        cin >> requests[i];
    }

    cout << "Enter the initial head position: ";
    cin >> head;

    cout << "\nFCFS Disk Scheduling Order\n";
    cout << head;
    for (int i = 0; i < n; i++) {
        int distance = abs(requests[i] - head);
        totalmovement += distance;
        head = requests[i];

        cout << " -> " << head;
    }

    cout << "\n\nTotal Seek Operations (Head Movement): " << totalmovement << "\n";
    float avgseek = (float)totalmovement / n;
    cout << "Average Seek Time: " << avgseek << "\n";

    return 0;
}
