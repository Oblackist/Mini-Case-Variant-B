#include <iostream>
#include <vector>
using namespace std;

// Zaman Karmaşıklığı: O(N) 
int linearSearch(const vector<int>& arr, int digit) {
    for (int i = 0; i < arr.size(); i++) { // O(N) 
        if (arr[i] == digit) {
            return i; 
        }
    }
    return -1;
}

int main() {
    // Zaman: O(N) 
    vector<int> arr = {5, 6, 7, 4, 3};

    // Zaman: O(1) 
    arr.insert(arr.end(), 1); 

    // Zaman: O(N)
    arr.erase(arr.begin()); 

    int digit; // 
    // cin >> digit; 

    // Zaman: O(N)
    int result = linearSearch(arr, digit);

    // Zaman: O(1) 
    if (result != -1) {
        cout << "element var" << "\n";
    }
    /*else{
        cout<< "element yoxdur"<< "\n";
    }*/

    // Zaman: O(N) 
    for (int num : arr) {
        cout << num; 
    }

    return 0;
}