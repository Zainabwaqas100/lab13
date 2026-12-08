#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

struct Student {
    string name;
    int marks;
};

struct Stats {
    long long comparisons = 0;
    long long swaps = 0;
};

void printList(const vector<Student>& a) {
    cout << left << setw(6) << "Rank" << setw(20) << "Name" << "Marks\n";
    for (size_t i = 0; i < a.size(); i++)
        cout << left << setw(6) << i + 1 << setw(20) << a[i].name << a[i].marks << "\n";
}

// Bubble sort (descending)
Stats bubbleSort(vector<Student>& a) {
    Stats s;
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            s.comparisons++;
            if (a[j].marks < a[j + 1].marks) {
                swap(a[j], a[j + 1]);
                s.swaps++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
    return s;
}

// Selection sort (descending)
Stats selectionSort(vector<Student>& a) {
    Stats s;
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < n; j++) {
            s.comparisons++;
            if (a[j].marks > a[maxIdx].marks) maxIdx = j;
        }
        if (maxIdx != i) {
            swap(a[i], a[maxIdx]);
            s.swaps++;
        }
    }
    return s;
}

// Insertion sort (descending).
Stats insertionSort(vector<Student>& a) {
    Stats s;
    int n = a.size();
    for (int i = 1; i < n; i++) {
        int j = i;
        while (j > 0) {
            s.comparisons++;
            if (a[j].marks > a[j - 1].marks) {
                swap(a[j], a[j - 1]);
                s.swaps++;
                j--;
            } else {
                break;
            }
        }
    }
    return s;
}

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    vector<Student> original(n);
    cout << "Enter name and marks for each student:\n";
    for (int i = 0; i < n; i++) cin >> original[i].name >> original[i].marks;

    cout << "\nOriginal (Unsorted) List\n";
    printList(original);

    // Three separate copies
    vector<Student> b = original, s = original, ins = original;

    Stats sb = bubbleSort(b);
    Stats ss = selectionSort(s);
    Stats si = insertionSort(ins);

    cout << "\nBubble Sort (descending)\n";
    printList(b);
    cout << "Comparisons: " << sb.comparisons << "   Swaps: " << sb.swaps << "\n";

    cout << "\nSelection Sort (descending)\n";
    printList(s);
    cout << "Comparisons: " << ss.comparisons << "   Swaps: " << ss.swaps << "\n";

    cout << "\nInsertion Sort (descending)\n";
    printList(ins);
    cout << "Comparisons: " << si.comparisons << "   Swaps: " << si.swaps << "\n";

    // Summary table
    cout << "\nSummary\n";
    cout << left << setw(16) << "Algorithm" << setw(14) << "Comparisons" << "Swaps\n";
    cout << left << setw(16) << "Bubble" << setw(14) << sb.comparisons << sb.swaps << "\n";
    cout << left << setw(16) << "Selection" << setw(14) << ss.comparisons << ss.swaps << "\n";
    cout << left << setw(16) << "Insertion" << setw(14) << si.comparisons << si.swaps << "\n";

    // Conclusion
    const char* names[3] = {"Bubble Sort", "Selection Sort", "Insertion Sort"};
    long long cmp[3] = {sb.comparisons, ss.comparisons, si.comparisons};
    long long swp[3] = {sb.swaps, ss.swaps, si.swaps};
    int minSwap = 0, maxCmp = 0;
    for (int i = 1; i < 3; i++) {
        if (swp[i] < swp[minSwap]) minSwap = i;
        if (cmp[i] > cmp[maxCmp]) maxCmp = i;
    }

    cout << "\n===== Conclusion =====\n";
    cout << "* Least swaps: " << names[minSwap] << " (" << swp[minSwap] << " swaps).\n";
    cout << "  Selection sort performs at most one swap per pass (N-1 maximum),\n"
            "  so it is usually the cheapest when writes/moves are expensive.\n";
    cout << "* Most comparisons: " << names[maxCmp] << " (" << cmp[maxCmp] << " comparisons).\n"
            "  Selection sort always does N(N-1)/2 comparisons regardless of input order.\n";
    cout << "* Preferred for small N: Insertion Sort. It is simple, adaptive (fast\n"
            "  on nearly sorted data), stable, and has low overhead. Bubble sort is\n"
            "  generally the slowest due to its many swaps.\n";

    return 0;
}