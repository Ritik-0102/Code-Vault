#include <iostream>
#include <vector>

using namespace std;

int main() {
    vector<int> arr = {10, 25, 45, 35, 26};

    int maximum1 = INT_MIN;
    int maximum2 = INT_MIN;
    int maximum3 = INT_MIN;

    for (int i : arr) {
        if (i > maximum1) {
            maximum3 = maximum2;
            maximum2 = maximum1;
            maximum1 = i;
        } else if (i > maximum2) {
            maximum3 = maximum2;
            maximum2 = i;
        } else if (i > maximum3) {
            maximum3 = i;
        }
    }

    cout << "Maximum 1: " << maximum1 << endl;
    cout << "Maximum 2: " << maximum2 << endl;
    cout << "Maximum 3: " << maximum3 << endl;

    return 0;
}