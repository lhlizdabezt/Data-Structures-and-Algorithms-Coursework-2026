/*
 * LAB 04 - REQUIRED EXERCISE
 * Student   : Luong Hai Long
 * Student ID: 22207056
 *
 * The program reads integers from input.txt, creates three independent copies,
 * and sorts them with Heap Sort, Shell Sort, and Merge Sort. Each result is
 * written to a separate file and checked against std::sort.
 */

#include <algorithm>
#include <cstring>
#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

const int MAX_SIZE = 100000;

void hoanvi(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

void heapify(int arr[], int l, int r) {
    int value = arr[l];
    int parent = l;

    while (true) {
        int child = 2 * parent + 1;
        if (child > r) {
            break;
        }
        if (child + 1 <= r && arr[child] < arr[child + 1]) {
            ++child;
        }
        if (arr[child] <= value) {
            break;
        }
        arr[parent] = arr[child];
        parent = child;
    }

    arr[parent] = value;
}

void buildHeap(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; --i) {
        heapify(arr, i, n - 1);
    }
}

void heapSort(int arr[], int n) {
    buildHeap(arr, n);
    for (int r = n - 1; r > 0; --r) {
        hoanvi(arr[0], arr[r]);
        heapify(arr, 0, r - 1);
    }
}

void shellSort(int arr[], int n, int h[], int k) {
    for (int gapIndex = 0; gapIndex < k; ++gapIndex) {
        int gap = h[gapIndex];
        for (int i = gap; i < n; ++i) {
            int x = arr[i];
            int j = i;
            while (j >= gap && arr[j - gap] > x) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = x;
        }
    }
}

void readfile(int a[], int &n, char *filename) {
    ifstream input(filename);
    n = 0;
    if (!input) {
        cerr << "Unable to open input file: " << filename << '\n';
        return;
    }
    while (n < MAX_SIZE && input >> a[n]) {
        ++n;
    }
}

void writefile(int a[], int n, char *filename) {
    ofstream output(filename);
    for (int i = 0; i < n; ++i) {
        output << a[i] << (i + 1 == n ? '\n' : ' ');
    }
}

void Distribute(int a[], int n, int &pb, int &pc, int k, int b[], int c[]) {
    pb = 0;
    pc = 0;
    int i = 0;

    while (i < n) {
        for (int count = 0; count < k && i < n; ++count) {
            b[pb++] = a[i++];
        }
        for (int count = 0; count < k && i < n; ++count) {
            c[pc++] = a[i++];
        }
    }
}

void Merge(int a[], int nb, int nc, int k, int b[], int c[]) {
    int ia = 0;
    int ib = 0;
    int ic = 0;

    while (ib < nb || ic < nc) {
        int endB = min(ib + k, nb);
        int endC = min(ic + k, nc);
        int rb = ib;
        int rc = ic;

        while (rb < endB && rc < endC) {
            if (b[rb] <= c[rc]) {
                a[ia++] = b[rb++];
            } else {
                a[ia++] = c[rc++];
            }
        }
        while (rb < endB) {
            a[ia++] = b[rb++];
        }
        while (rc < endC) {
            a[ia++] = c[rc++];
        }

        ib = endB;
        ic = endC;
    }
}

void MergeSort(int a[], int n) {
    if (n <= 1) {
        return;
    }

    vector<int> b(n);
    vector<int> c(n);

    for (int k = 1; k < n; k *= 2) {
        int nb = 0;
        int nc = 0;
        Distribute(a, n, nb, nc, k, b.data(), c.data());
        Merge(a, nb, nc, k, b.data(), c.data());
        if (k > n / 2) {
            break;
        }
    }
}

void copyArray(int dest[], const int src[], int n) {
    for (int i = 0; i < n; ++i) {
        dest[i] = src[i];
    }
}

void printArray(const int a[], int n) {
    for (int i = 0; i < n; ++i) {
        cout << a[i] << (i + 1 == n ? '\n' : ' ');
    }
}

vector<int> buildShellGaps(int n) {
    vector<int> gaps;
    if (n <= 1) {
        return gaps;
    }

    int gap = 1;
    while (gap <= (n - 1) / 2) {
        gap = 2 * gap + 1;
    }
    if (gap >= n) {
        gap = (gap - 1) / 2;
    }

    while (gap >= 1) {
        gaps.push_back(gap);
        if (gap == 1) {
            break;
        }
        gap = (gap - 1) / 2;
    }
    return gaps;
}

int main() {
    int original[MAX_SIZE];
    int work[MAX_SIZE];
    int n = 0;

    char inputFile[] = "input.txt";
    char heapFile[] = "output_heap.txt";
    char shellFile[] = "output_shell.txt";
    char mergeFile[] = "output_merge.txt";

    readfile(original, n, inputFile);
    if (n <= 0) {
        cout << "Unable to read data from input.txt.\n";
        return 1;
    }

    cout << "Original array: ";
    printArray(original, n);

    copyArray(work, original, n);
    heapSort(work, n);
    writefile(work, n, heapFile);

    vector<int> gaps = buildShellGaps(n);
    copyArray(work, original, n);
    shellSort(work, n, gaps.data(), static_cast<int>(gaps.size()));
    writefile(work, n, shellFile);

    copyArray(work, original, n);
    MergeSort(work, n);
    writefile(work, n, mergeFile);

    vector<int> expected(original, original + n);
    sort(expected.begin(), expected.end());

    cout << "Heap Sort: ";
    copyArray(work, original, n);
    heapSort(work, n);
    printArray(work, n);

    cout << "Shell Sort: ";
    copyArray(work, original, n);
    shellSort(work, n, gaps.data(), static_cast<int>(gaps.size()));
    printArray(work, n);

    cout << "Merge Sort: ";
    copyArray(work, original, n);
    MergeSort(work, n);
    printArray(work, n);

    int heapCheck[MAX_SIZE];
    int shellCheck[MAX_SIZE];
    int mergeCheck[MAX_SIZE];

    copyArray(heapCheck, original, n);
    heapSort(heapCheck, n);
    copyArray(shellCheck, original, n);
    shellSort(shellCheck, n, gaps.data(), static_cast<int>(gaps.size()));
    copyArray(mergeCheck, original, n);
    MergeSort(mergeCheck, n);

    bool heapOk = equal(heapCheck, heapCheck + n, expected.begin());
    bool shellOk = equal(shellCheck, shellCheck + n, expected.begin());
    bool mergeOk = equal(mergeCheck, mergeCheck + n, expected.begin());

    cout << "Validation against std::sort:\n";
    cout << "Heap Sort : " << (heapOk ? "PASS" : "FAIL") << '\n';
    cout << "Shell Sort: " << (shellOk ? "PASS" : "FAIL") << '\n';
    cout << "Merge Sort: " << (mergeOk ? "PASS" : "FAIL") << '\n';
    cout << "Wrote output_heap.txt, output_shell.txt, and output_merge.txt.\n";
    return (heapOk && shellOk && mergeOk) ? 0 : 2;
}
