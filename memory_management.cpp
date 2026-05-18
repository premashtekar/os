#include <iostream>
using namespace std;

int main() {
    int numSegments;
    cout << "Enter number of segments: ";
    cin >> numSegments;

    int* base = new int[numSegments];
    int* limit = new int[numSegments];

    cout << "\nEnter Segment Table Entries:\n";
    for (int i = 0; i < numSegments; i++) {
        cout << "Segment " << i << " - Base address: ";
        cin >> base[i];
        cout << "Segment " << i << " - Limit: ";
        cin >> limit[i];
    }

    cout << "\n--- Segment Table ---\n";
    for (int i = 0; i < numSegments; i++)
        cout << "Segment " << i << ": Base=" << base[i] << ", Limit=" << limit[i] << endl;

    int choice = 1;
    while (choice == 1) {
        int segNum, offset;
        cout << "\nEnter Logical Address (Segment Number and Offset): ";
        cin >> segNum >> offset;

        if (segNum >= 0 && segNum < numSegments && offset >= 0 && offset < limit[segNum]) {
            cout << "Valid Address!\n";
            cout << "Logical Address: Segment=" << segNum << ", Offset=" << offset << endl;
            cout << "Physical Address: " << base[segNum] + offset << endl;
        } else {
            cout << "Segmentation Fault! Invalid address.\n";
            if (segNum < 0 || segNum >= numSegments)
                cout << "Reason: Invalid segment number\n";
            else if (offset < 0)
                cout << "Reason: Negative offset\n";
            else
                cout << "Reason: Offset exceeds segment limit\n";
        }

        cout << "\nDo you want to continue? (1 for Yes, 0 for No): ";
        cin >> choice;
    }

    delete[] base;
    delete[] limit;

    cout << "\nProgram terminated." << endl;
    return 0;
}
