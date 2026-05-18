#include <iostream>
using namespace std;

int main() {
    int n, m;
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter number of resource types: ";
    cin >> m;

    int alloc[n][m], request[n][m], avail[m];
    bool finish[n];

    // Input Allocation Matrix
    cout << "\nEnter Allocation Matrix:\n";
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            cin >> alloc[i][j];

    // Input Request Matrix
    cout << "\nEnter Request Matrix:\n";
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            cin >> request[i][j];

    // Input Available Resources
    cout << "\nEnter Available Resources:\n";
    for(int i = 0; i < m; i++)
        cin >> avail[i];

    // Initialize finish array (processes with zero allocation are finished)
    for(int i = 0; i < n; i++) {
        finish[i] = true;
        for(int j = 0; j < m; j++) {
            if(alloc[i][j] != 0) {
                finish[i] = false;
                break;
            }
        }
    }

    // Deadlock detection algorithm
    bool progress;
    do {
        progress = false;
        for(int i = 0; i < n; i++) {
            if(!finish[i]) {
                bool canRun = true;
                for(int j = 0; j < m; j++) {
                    if(request[i][j] > avail[j]) {
                        canRun = false;
                        break;
                    }
                }
                if(canRun) {
                    for(int j = 0; j < m; j++)
                        avail[j] += alloc[i][j];
                    finish[i] = true;
                    progress = true;
                }
            }
        }
    } while(progress);

    // Display results
    cout << "\nDeadlocked Processes: ";
    bool hasDeadlock = false;
    for(int i = 0; i < n; i++) {
        if(!finish[i]) {
            cout << "P" << i << " ";
            hasDeadlock = true;
        }
    }

    if(!hasDeadlock)
        cout << "None";

    cout << endl;
    return 0;
}
