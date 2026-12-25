#include <iostream>
#include <vector>
using namespace std;

/*
 This function inputArray will ask the user to enter the number of element on theire array
*/
vector<int> inputArray(int n) {
    vector<int> arr(n);
    cout << "Enter " << n << " integers:\n";
    for (int i = 0; i < n; i++) {
        cout << "  Element " << (i + 1) << ": ";
        cin >> arr[i];
    }
    return arr;
}
/*
Function: findMinimumIndex
Purpose : Finds the index of the smallest element in the unsorted portion of the array, starting at 'start'.
*/
int findMinimumIndex(const vector<int>& arr, int start) {
    int minIndex = start;
    for (int j = start + 1; j < (int)arr.size(); j++) {
        if (arr[j] < arr[minIndex]) {
            minIndex = j;
        }
    }
    return minIndex;
}

/*
Function: swapElements Purpose : Swaps two elements in the array by reference.
*/
void swapElements(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}
/*
Function: selectionSort
Sorts the array in ascending order using the Selection Sort algorithm. Each pass finds the smallest remaining element and swaps it into
its correct position at the front of the unsorted portion.
*/
void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIndex = findMinimumIndex(arr, i);
        if (minIndex != i) {
            swapElements(arr[i], arr[minIndex]);
        }
        //show the array state after each pass
        cout << "  After pass " << (i + 1) << ": ";
        for (int value : arr) cout << value << " ";
        cout << endl;
    }
}
int main() {
    int n;
    cout << "Enter number of Elements ? ";
    cin >> n;
    vector<int> data = inputArray(n);
    cout << "Original array: ";
    for (int value : data) cout << value << " ";
    cout << endl;
    selectionSort(data);
    cout << "Sorted array: ";
    for (int value : data) cout << value << " ";
    cout << endl;
    return 0;
}
