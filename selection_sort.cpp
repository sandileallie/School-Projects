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
Function: printPass
Purpose : Prints the state of the array after a pass.
*/
void printPass(const vector<int>& arr, int pass) {
    cout << "  After pass " << pass << ": ";
    for (int value : arr) cout << value << " ";
    cout << endl;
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
Function: selectionSort  (Option 1 - Standard)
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
        printPass(arr, i + 1);
    }
}

/*
Function: bidirectionalSelectionSort  (Option 2 - Bidirectional)
Each pass finds BOTH the smallest and the largest element in the unsorted portion.
The smallest is placed at the left end and the largest at the right end, so the
unsorted portion shrinks from both sides and only about n/2 passes are needed.
*/
void bidirectionalSelectionSort(vector<int>& arr) {
    int left = 0;
    int right = (int)arr.size() - 1;
    int pass = 1;

    while (left < right) {
        int minIndex = left;
        int maxIndex = left;

        for (int j = left; j <= right; j++) {
            if (arr[j] < arr[minIndex]) minIndex = j;
            if (arr[j] > arr[maxIndex]) maxIndex = j;
        }

        // Put the smallest element at the left end
        if (minIndex != left) {
            swapElements(arr[left], arr[minIndex]);
        }

        // If the largest element was at 'left', the swap above moved it to minIndex
        if (maxIndex == left) {
            maxIndex = minIndex;
        }

        // Put the largest element at the right end
        if (maxIndex != right) {
            swapElements(arr[right], arr[maxIndex]);
        }

        printPass(arr, pass);
        pass++;
        left++;
        right--;
    }
}

/*
Function: stableSelectionSort  (Option 3 - Stable)
Instead of swapping (which can jump an element over equal values and break their original order),
the smallest element is taken out and every element in between is shifted one place to the right.
The smallest is then inserted at the front of the unsorted portion. Equal values keep their original order.
*/
void stableSelectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIndex = findMinimumIndex(arr, i);
        int key = arr[minIndex];

        // Shift elements right to make room, instead of swapping
        while (minIndex > i) {
            arr[minIndex] = arr[minIndex - 1];
            minIndex--;
        }
        arr[i] = key;

        printPass(arr, i + 1);
    }
}

int main() {
    int n;
    cout << "Enter number of Elements ? ";
    cin >> n;

    vector<int> data = inputArray(n);

    int choice = 0;
    while (choice < 1 || choice > 3) {
        cout << "\nWhich algorithm do you want to use?\n";
        cout << "  1. Standard Selection Sort\n";
        cout << "  2. Bidirectional Selection Sort\n";
        cout << "  3. Stable Selection Sort\n";
        cout << "Enter your choice (1-3): ";
        cin >> choice;
        if (choice < 1 || choice > 3) {
            cout << "Invalid choice. Please enter 1, 2 or 3.\n";
        }
    }

    cout << "\nOriginal array: ";
    for (int value : data) cout << value << " ";
    cout << endl;

    if (choice == 1) {
        cout << "Using: Standard Selection Sort\n";
        selectionSort(data);
    } else if (choice == 2) {
        cout << "Using: Bidirectional Selection Sort\n";
        bidirectionalSelectionSort(data);
    } else {
        cout << "Using: Stable Selection Sort\n";
        stableSelectionSort(data);
    }

    cout << "Sorted array: ";
    for (int value : data) cout << value << " ";
    cout << endl;

    return 0;
}
