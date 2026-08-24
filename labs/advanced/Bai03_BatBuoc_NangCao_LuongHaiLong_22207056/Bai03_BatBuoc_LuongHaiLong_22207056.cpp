#include <fstream>
#include <iostream>

using namespace std;

const int MAX_SIZE = 1000;

void hoanvi(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

void selectionsort(int a[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < n; ++j) {
            if (a[j] < a[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            hoanvi(a[i], a[minIndex]);
        }
    }
}

void insertsort(int a[], int n) {
    for (int i = 1; i < n; ++i) {
        int x = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > x) {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = x;
    }
}

void interchangesort(int a[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (a[j] < a[i]) {
                hoanvi(a[i], a[j]);
            }
        }
    }
}

void bubblesort(int a[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = n - 1; j > i; --j) {
            if (a[j] < a[j - 1]) {
                hoanvi(a[j], a[j - 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

void quicksortRecursive(int a[], int left, int right) {
    int i = left;
    int j = right;
    int pivot = a[left + (right - left) / 2];

    while (i <= j) {
        while (a[i] < pivot) {
            ++i;
        }
        while (a[j] > pivot) {
            --j;
        }
        if (i <= j) {
            hoanvi(a[i], a[j]);
            ++i;
            --j;
        }
    }

    if (left < j) {
        quicksortRecursive(a, left, j);
    }
    if (i < right) {
        quicksortRecursive(a, i, right);
    }
}

void quicksort(int a[], int n) {
    if (n > 1) {
        quicksortRecursive(a, 0, n - 1);
    }
}

void readfile(int a[], int &n, char * filename) {
    ifstream input(filename);
    n = 0;

    while (n < MAX_SIZE && input >> a[n]) {
        ++n;
    }
}

void writefile(int a[], int n, char * filename) {
    ofstream output(filename);

    for (int i = 0; i < n; ++i) {
        output << a[i];
        if (i + 1 < n) {
            output << ' ';
        }
    }
    output << '\n';
}

void copyArray(int destination[], const int source[], int n) {
    for (int i = 0; i < n; ++i) {
        destination[i] = source[i];
    }
}

void printArray(const int a[], int n) {
    for (int i = 0; i < n; ++i) {
        cout << a[i] << (i + 1 == n ? '\n' : ' ');
    }
}

int main() {
    int original[MAX_SIZE];
    int work[MAX_SIZE];
    int n = 0;
    char inputFile[] = "input.txt";
    char interchangeFile[] = "output_interchange.txt";
    char selectionFile[] = "output_selection.txt";
    char insertionFile[] = "output_insertion.txt";
    char bubbleFile[] = "output_bubble.txt";
    char quickFile[] = "output_quick.txt";

    readfile(original, n, inputFile);
    if (n == 0) {
        cout << "Unable to read data from input.txt.\n";
        return 1;
    }

    cout << "Original array: ";
    printArray(original, n);

    copyArray(work, original, n);
    interchangesort(work, n);
    writefile(work, n, interchangeFile);

    copyArray(work, original, n);
    selectionsort(work, n);
    writefile(work, n, selectionFile);

    copyArray(work, original, n);
    insertsort(work, n);
    writefile(work, n, insertionFile);

    copyArray(work, original, n);
    bubblesort(work, n);
    writefile(work, n, bubbleFile);

    copyArray(work, original, n);
    quicksort(work, n);
    writefile(work, n, quickFile);

    cout << "Sorting complete; results were written to five output files.\n";
    return 0;
}
