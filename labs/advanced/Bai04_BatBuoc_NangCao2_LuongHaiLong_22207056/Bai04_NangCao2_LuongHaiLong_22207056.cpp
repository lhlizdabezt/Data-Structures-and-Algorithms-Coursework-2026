/*
 * LAB 04 - ADVANCED EXERCISE 2: RADIX SORT AND NINE-ALGORITHM BENCHMARK
 * Student   : Luong Hai Long
 * Student ID: 22207056
 *
 * The program creates a master array from a fixed seed, extracts several
 * input sizes, and runs nine sorting algorithms against identical data.
 * Copy time is excluded from each measurement. Results are validated with
 * both is_sorted and an element-by-element comparison against std::sort.
 */

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace std;
using Clock = chrono::steady_clock;

struct Result {
    string name;
    double milliseconds;
    bool sorted;
    bool sameAsExpected;
};

struct Algorithm {
    string name;
    string complexity;
    function<void(vector<int> &)> sortFunction;
};

void writeVector(const string &filename, const vector<int> &values, size_t limit = 0) {
    ofstream output(filename);
    size_t n = limit == 0 ? values.size() : min(limit, values.size());
    for (size_t i = 0; i < n; ++i) {
        output << values[i] << (i + 1 == n ? '\n' : ' ');
    }
}

void writePreviewLine(ostream &output, const vector<int> &values) {
    const size_t firstCount = 12;
    const size_t lastCount = 4;

    if (values.size() <= firstCount + lastCount) {
        for (size_t i = 0; i < values.size(); ++i) {
            output << values[i] << (i + 1 == values.size() ? '\n' : ' ');
        }
        return;
    }

    for (size_t i = 0; i < firstCount; ++i) {
        output << values[i] << ' ';
    }
    output << "... ";
    for (size_t i = values.size() - lastCount; i < values.size(); ++i) {
        output << values[i] << (i + 1 == values.size() ? '\n' : ' ');
    }
}

void interchangeSort(vector<int> &a) {
    int n = static_cast<int>(a.size());
    for (int i = 0; i < n - 1; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (a[j] < a[i]) {
                swap(a[i], a[j]);
            }
        }
    }
}

void selectionSort(vector<int> &a) {
    int n = static_cast<int>(a.size());
    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < n; ++j) {
            if (a[j] < a[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swap(a[i], a[minIndex]);
        }
    }
}

void insertionSort(vector<int> &a) {
    int n = static_cast<int>(a.size());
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

void bubbleSort(vector<int> &a) {
    int n = static_cast<int>(a.size());
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = n - 1; j > i; --j) {
            if (a[j] < a[j - 1]) {
                swap(a[j], a[j - 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

void quickSortRecursive(vector<int> &a, int left, int right) {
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
            swap(a[i], a[j]);
            ++i;
            --j;
        }
    }

    if (left < j) {
        quickSortRecursive(a, left, j);
    }
    if (i < right) {
        quickSortRecursive(a, i, right);
    }
}

void quickSort(vector<int> &a) {
    if (a.size() > 1) {
        quickSortRecursive(a, 0, static_cast<int>(a.size()) - 1);
    }
}

void heapify(vector<int> &a, int root, int end) {
    int value = a[root];
    int parent = root;

    while (true) {
        int child = 2 * parent + 1;
        if (child > end) {
            break;
        }
        if (child + 1 <= end && a[child] < a[child + 1]) {
            ++child;
        }
        if (a[child] <= value) {
            break;
        }
        a[parent] = a[child];
        parent = child;
    }

    a[parent] = value;
}

void heapSort(vector<int> &a) {
    int n = static_cast<int>(a.size());
    for (int i = n / 2 - 1; i >= 0; --i) {
        heapify(a, i, n - 1);
    }
    for (int end = n - 1; end > 0; --end) {
        swap(a[0], a[end]);
        heapify(a, 0, end - 1);
    }
}

vector<int> buildShellGaps(size_t n) {
    vector<int> gaps;
    if (n <= 1) {
        return gaps;
    }

    size_t gap = 1;
    while (gap <= (n - 1) / 2) {
        gap = 2 * gap + 1;
    }
    if (gap >= n) {
        gap = (gap - 1) / 2;
    }

    while (gap >= 1) {
        gaps.push_back(static_cast<int>(gap));
        if (gap == 1) {
            break;
        }
        gap = (gap - 1) / 2;
    }

    return gaps;
}

void shellSort(vector<int> &a) {
    int n = static_cast<int>(a.size());
    vector<int> gaps = buildShellGaps(a.size());
    for (int gap : gaps) {
        for (int i = gap; i < n; ++i) {
            int x = a[i];
            int j = i;
            while (j >= gap && a[j - gap] > x) {
                a[j] = a[j - gap];
                j -= gap;
            }
            a[j] = x;
        }
    }
}

long long countInsertionMoves(vector<int> a) {
    long long moves = 0;
    int n = static_cast<int>(a.size());

    for (int i = 1; i < n; ++i) {
        int x = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > x) {
            a[j + 1] = a[j];
            --j;
            ++moves;
        }
        a[j + 1] = x;
    }

    return moves;
}

long long countShellMoves(vector<int> a) {
    long long moves = 0;
    int n = static_cast<int>(a.size());
    vector<int> gaps = buildShellGaps(a.size());

    for (int gap : gaps) {
        for (int i = gap; i < n; ++i) {
            int x = a[i];
            int j = i;
            while (j >= gap && a[j - gap] > x) {
                a[j] = a[j - gap];
                j -= gap;
                ++moves;
            }
            a[j] = x;
        }
    }

    return moves;
}

void mergeRange(vector<int> &a, vector<int> &temp, int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (a[i] <= a[j]) {
            temp[k++] = a[i++];
        } else {
            temp[k++] = a[j++];
        }
    }
    while (i <= mid) {
        temp[k++] = a[i++];
    }
    while (j <= right) {
        temp[k++] = a[j++];
    }
    for (int p = left; p <= right; ++p) {
        a[p] = temp[p];
    }
}

void mergeSortRecursive(vector<int> &a, vector<int> &temp, int left, int right) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    mergeSortRecursive(a, temp, left, mid);
    mergeSortRecursive(a, temp, mid + 1, right);
    mergeRange(a, temp, left, mid, right);
}

void mergeSort(vector<int> &a) {
    if (a.size() <= 1) {
        return;
    }
    vector<int> temp(a.size());
    mergeSortRecursive(a, temp, 0, static_cast<int>(a.size()) - 1);
}

void radixSort(vector<int> &a) {
    if (a.empty()) {
        return;
    }

    int maxValue = *max_element(a.begin(), a.end());
    vector<int> output(a.size());

    for (long long exp = 1; maxValue / exp > 0; exp *= 10) {
        int count[10] = {0};

        for (int value : a) {
            ++count[(value / exp) % 10];
        }
        for (int i = 1; i < 10; ++i) {
            count[i] += count[i - 1];
        }
        for (int i = static_cast<int>(a.size()) - 1; i >= 0; --i) {
            int digit = static_cast<int>((a[i] / exp) % 10);
            output[--count[digit]] = a[i];
        }
        a.swap(output);
    }
}

Result measureSort(const string &name, const vector<int> &original,
                   const vector<int> &expected,
                   const function<void(vector<int> &)> &sortFunction,
                   int repeats) {
    double totalMs = 0.0;
    bool sorted = true;
    bool sameAsExpected = true;

    for (int run = 0; run < repeats; ++run) {
        vector<int> work = original;
        Clock::time_point start = Clock::now();
        sortFunction(work);
        Clock::time_point finish = Clock::now();
        totalMs += chrono::duration<double, milli>(finish - start).count();
        sorted = sorted && is_sorted(work.begin(), work.end());
        sameAsExpected = sameAsExpected && (work == expected);
    }

    return {name, totalMs / repeats, sorted, sameAsExpected};
}

vector<Algorithm> buildAlgorithms() {
    return {
        {"Interchange", "O(n^2)", interchangeSort},
        {"Selection", "O(n^2)", selectionSort},
        {"Insertion", "O(n^2)", insertionSort},
        {"Bubble", "O(n^2)", bubbleSort},
        {"Quick", "avg O(n log n)", quickSort},
        {"Heap", "O(n log n)", heapSort},
        {"Shell", "~O(n^1.2)", shellSort},
        {"Merge", "O(n log n)", mergeSort},
        {"Radix", "O(d(n+10))", radixSort},
    };
}

void writeSampleEvidence(const vector<int> &sample,
                         const vector<Algorithm> &algorithms) {
    ofstream output("outputs/example_input_output.txt");
    output << "Sample input (" << sample.size() << " elements):\n";
    for (size_t i = 0; i < sample.size(); ++i) {
        output << sample[i] << (i + 1 == sample.size() ? '\n' : ' ');
    }

    output << "\nSample output in ascending order:\n";
    vector<int> expected = sample;
    sort(expected.begin(), expected.end());
    for (size_t i = 0; i < expected.size(); ++i) {
        output << expected[i] << (i + 1 == expected.size() ? '\n' : ' ');
    }

    output << "\nNine-algorithm comparison on the same sample:\n";
    for (const Algorithm &algorithm : algorithms) {
        vector<int> work = sample;
        algorithm.sortFunction(work);
        output << algorithm.name << ": " << (work == expected ? "PASS" : "FAIL") << '\n';
    }
}

void writeSurveyPreview(const vector<int> &master, const vector<int> &sizes) {
    ofstream output("outputs/survey_input_output_preview.txt");
    output << "Input/output evidence for the larger benchmark arrays\n";
    output << "Each row shows the first 12 and last 4 elements for a concise report.\n\n";

    for (int n : sizes) {
        vector<int> source(master.begin(), master.begin() + n);
        vector<int> expected = source;
        sort(expected.begin(), expected.end());

        output << "n = " << n << '\n';
        output << "Input : ";
        writePreviewLine(output, source);
        output << "Output: ";
        writePreviewLine(output, expected);
        output << '\n';
    }
}

void writeShiftComparison(const vector<int> &master) {
    long long insertionMoves = countInsertionMoves(master);
    long long shellMoves = countShellMoves(master);
    double reduction = insertionMoves == 0
                           ? 0.0
                           : 100.0 * (static_cast<double>(insertionMoves - shellMoves) /
                                      static_cast<double>(insertionMoves));

    ofstream output("outputs/shift_comparison.txt");
    output << "Element-move comparison on the " << master.size() << "-element master array\n";
    output << "Insertion Sort: " << insertionMoves << " moves\n";
    output << "Shell Sort    : " << shellMoves << " moves\n";
    output << fixed << setprecision(2)
           << "Shell Sort uses approximately " << reduction
           << "% fewer moves than Insertion Sort on the same data.\n";
}

int main() {
    filesystem::create_directories("outputs");

    const unsigned int seed = 22207056;
    const int maxSize = 20000;
    const vector<int> sizes = {1000, 5000, 10000, 20000};
    const int repeats = 3;
    mt19937 rng(seed);
    uniform_int_distribution<int> dist(0, 999999);

    vector<int> master(maxSize);
    for (int &value : master) {
        value = dist(rng);
    }

    writeVector("outputs/master_array_20000.txt", master);
    vector<int> sample(master.begin(), master.begin() + 24);
    writeVector("outputs/sample_input_24.txt", sample);

    auto algorithms = buildAlgorithms();
    writeSampleEvidence(sample, algorithms);
    writeSurveyPreview(master, sizes);
    writeShiftComparison(master);

    ofstream csv("outputs/benchmark_ms.csv");
    csv << "n,repeats";
    for (const Algorithm &algorithm : algorithms) {
        csv << ',' << algorithm.name;
    }
    csv << '\n';

    ofstream fastestCsv("outputs/fastest_by_size.csv");
    fastestCsv << "n,fastest_algorithm,time_ms\n";

    cout << fixed << setprecision(6);
    cout << "LAB 04 - ADVANCED EXERCISE 2: NINE-ALGORITHM BENCHMARK\n";
    cout << "Seed: " << seed << '\n';
    cout << "Master array: " << maxSize << " elements in the range 0..999999\n";
    cout << "Each algorithm receives an independent copy of the same input array.\n\n";
    cout << "Each measurement runs " << repeats << " times and is checked with is_sorted and std::sort.\n\n";

    cout << left << setw(8) << "n" << setw(8) << "runs";
    for (const Algorithm &algorithm : algorithms) {
        cout << setw(14) << algorithm.name;
    }
    cout << '\n';

    for (int n : sizes) {
        vector<int> original(master.begin(), master.begin() + n);
        vector<int> expected = original;
        sort(expected.begin(), expected.end());
        vector<Result> row;

        for (const Algorithm &algorithm : algorithms) {
            row.push_back(measureSort(algorithm.name, original, expected, algorithm.sortFunction, repeats));
        }

        auto fastest = min_element(row.begin(), row.end(), [](const Result &a, const Result &b) {
            return a.milliseconds < b.milliseconds;
        });

        csv << n << ',' << repeats;
        cout << left << setw(8) << n << setw(8) << repeats;
        for (const Result &result : row) {
            csv << ',' << fixed << setprecision(6) << result.milliseconds;
            cout << setw(14) << result.milliseconds;
            if (!result.sorted || !result.sameAsExpected) {
                cerr << "Algorithm " << result.name
                     << " produced an incorrect result for n = " << n << '\n';
                return 1;
            }
        }
        csv << '\n';
        cout << '\n';
        fastestCsv << n << ',' << fastest->name << ',' << fixed << setprecision(6)
                   << fastest->milliseconds << '\n';
    }

    vector<int> sortedSample = sample;
    radixSort(sortedSample);
    writeVector("outputs/sample_output_sorted_24.txt", sortedSample);

    cout << "\nWrote benchmark data, input/output evidence, and element-move statistics.\n";
    return 0;
}
