#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include <chrono>
#include <fstream>


class StringGenerator {
private:
    std::mt19937 rng;
    std::string alphabet;
    std::vector<std::string> base;
    std::vector<std::string> baseWithPrefix;

    std::string randomString(int len) {
        std::uniform_int_distribution<int> pick(0, (int)alphabet.size() - 1);
        std::string s;
        s.reserve(len);
        for (int i = 0; i < len; i++) {
            s += alphabet[pick(rng)];
        }
        return s;
    }

    void generateBase(int maxCount, const std::string& prefix) {
        std::uniform_int_distribution<int> lenDist(10, 200);
        base.reserve(maxCount);
        for (int i = 0; i < maxCount; i++) {
            base.push_back(randomString(lenDist(rng)));
        }
        baseWithPrefix.reserve(maxCount);
        for (int i = 0; i < maxCount; i++) {
            int total = lenDist(rng);
            int tailLen = std::max(1, total - (int)prefix.size());
            baseWithPrefix.push_back(prefix + randomString(tailLen));
        }
    }

public:
    StringGenerator(int seed = 42, int maxCount = 3000, const std::string& prefix = "PREFIX_")
        : rng(seed),
          alphabet("ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                   "abcdefghijklmnopqrstuvwxyz"
                   "0123456789"
                   "!@#%:;^&*()-.")
    {
        generateBase(maxCount, prefix);
    }

    std::vector<std::string> getRandom(int n) {
        return std::vector<std::string>(base.begin(), base.begin() + n);
    }

    std::vector<std::string> getReverseSorted(int n) {
        std::vector<std::string> arr(base.begin(), base.begin() + n);
        std::sort(arr.begin(), arr.end());
        std::reverse(arr.begin(), arr.end());
        return arr;
    }

    std::vector<std::string> getNearlySorted(int n) {
        std::vector<std::string> arr(base.begin(), base.begin() + n);
        std::sort(arr.begin(), arr.end());
        std::uniform_int_distribution<int> idx(0, n - 1);
        int swaps = std::max(1, n / 20);
        for (int i = 0; i < swaps; i++) {
            std::swap(arr[idx(rng)], arr[idx(rng)]);
        }
        return arr;
    }

    std::vector<std::string> getWithPrefix(int n) {
        return std::vector<std::string>(baseWithPrefix.begin(), baseWithPrefix.begin() + n);
    }
};



static long long charComparisons = 0;

static int compareStrings(const std::string& a, const std::string& b) {
    int n = (int)std::min(a.size(), b.size());
    for (int i = 0; i < n; i++) {
        charComparisons++;
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    return 0;
}

static int charAt(const std::string& s, int d) {
    if (d < (int)s.size()) {
        charComparisons++;
        return (unsigned char)s[d];
    }
    return -1;
}

static std::pair<int, int> lcpCompare(const std::string& a, const std::string& b, int k) {
    int n = (int)std::min(a.size(), b.size());
    int i = k;
    while (i < n) {
        charComparisons++;
        if (a[i] != b[i]) return { a[i] < b[i] ? -1 : 1, i };
        i++;
    }
    if (a.size() != b.size()) return { a.size() < b.size() ? -1 : 1, i };
    return { 0, i };
}



static int medianOfThree(std::vector<std::string>& arr, int lo, int hi) {
    int mid = lo + (hi - lo) / 2;
    if (compareStrings(arr[lo], arr[mid]) > 0) std::swap(arr[lo], arr[mid]);
    if (compareStrings(arr[lo], arr[hi])  > 0) std::swap(arr[lo], arr[hi]);
    if (compareStrings(arr[mid], arr[hi]) > 0) std::swap(arr[mid], arr[hi]);
    return mid;
}

static void quickSortRec(std::vector<std::string>& arr, int lo, int hi) {
    if (lo >= hi) return;
    int mid = medianOfThree(arr, lo, hi);
    std::swap(arr[mid], arr[hi]);
    const std::string pivot = arr[hi];
    int i = lo - 1;
    for (int j = lo; j < hi; j++) {
        if (compareStrings(arr[j], pivot) < 0) std::swap(arr[++i], arr[j]);
    }
    std::swap(arr[i + 1], arr[hi]);
    int p = i + 1;
    quickSortRec(arr, lo, p - 1);
    quickSortRec(arr, p + 1, hi);
}

static void quickSort(std::vector<std::string>& arr) {
    if (arr.size() < 2) return;
    quickSortRec(arr, 0, (int)arr.size() - 1);
}



static void merge(std::vector<std::string>& arr, int lo, int mid, int hi) {
    std::vector<std::string> tmp(arr.begin() + lo, arr.begin() + hi + 1);
    int i = 0, j = mid - lo + 1, k = lo;
    int leftSize = mid - lo + 1, rightSize = hi - mid;
    while (i < leftSize && j < leftSize + rightSize) {
        if (compareStrings(tmp[i], tmp[j]) <= 0) arr[k++] = tmp[i++];
        else                                      arr[k++] = tmp[j++];
    }
    while (i < leftSize)             arr[k++] = tmp[i++];
    while (j < leftSize + rightSize) arr[k++] = tmp[j++];
}

static void mergeSortRec(std::vector<std::string>& arr, int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    mergeSortRec(arr, lo, mid);
    mergeSortRec(arr, mid + 1, hi);
    merge(arr, lo, mid, hi);
}

static void mergeSort(std::vector<std::string>& arr) {
    if (arr.size() < 2) return;
    mergeSortRec(arr, 0, (int)arr.size() - 1);
}



static void stringQuickSortRec(std::vector<std::string>& arr, int lo, int hi, int d) {
    if (lo >= hi) return;

    int mid = lo + (hi - lo) / 2;
    int cl = charAt(arr[lo], d);
    int cm = charAt(arr[mid], d);
    int ch = charAt(arr[hi], d);
    if (cl > cm) { std::swap(arr[lo], arr[mid]); std::swap(cl, cm); }
    if (cl > ch) { std::swap(arr[lo], arr[hi]); std::swap(cl, ch); }
    if (cm > ch) { std::swap(arr[mid], arr[hi]); std::swap(cm, ch); }
    int pivot = cm;
    std::swap(arr[mid], arr[hi]);

    int lt = lo, gt = hi, i = lo;
    while (i <= gt) {
        int c = charAt(arr[i], d);
        if      (c < pivot) std::swap(arr[lt++], arr[i++]);
        else if (c > pivot) std::swap(arr[i], arr[gt--]);
        else                i++;
    }

    stringQuickSortRec(arr, lo, lt - 1, d);
    if (pivot >= 0) stringQuickSortRec(arr, lt, gt, d + 1);
    stringQuickSortRec(arr, gt + 1, hi, d);
}

static void stringQuickSort(std::vector<std::string>& arr) {
    if (arr.size() < 2) return;
    stringQuickSortRec(arr, 0, (int)arr.size() - 1, 0);
}



struct Item {
    int idx;
    int lcp;
};

static void stringMergeImpl(
    const std::vector<std::string>& arr,
    std::vector<Item>& items,
    std::vector<Item>& buf,
    int lo, int mid, int hi)
{
    int i = lo, j = mid, k = lo;

    while (i < mid && j < hi) {
        int ki = items[i].lcp;
        int pj = items[j].lcp;

        if (ki > pj) {
            buf[k++] = items[i++];
        } else if (ki < pj) {
            buf[k++] = items[j++];
        } else {
            auto [cmp, h] = lcpCompare(arr[items[i].idx], arr[items[j].idx], ki);
            if (cmp <= 0) {
                buf[k++] = items[i++];
                items[j].lcp = h;
            } else {
                buf[k++] = items[j++];
                items[i].lcp = h;
            }
        }
    }

    while (i < mid) buf[k++] = items[i++];
    while (j < hi)  buf[k++] = items[j++];

    for (int t = lo; t < hi; t++) items[t] = buf[t];
}

static void stringMergeSortRec(
    const std::vector<std::string>& arr,
    std::vector<Item>& items,
    std::vector<Item>& buf,
    int lo, int hi)
{
    if (hi - lo < 2) return;
    int mid = lo + (hi - lo) / 2;
    stringMergeSortRec(arr, items, buf, lo, mid);
    stringMergeSortRec(arr, items, buf, mid, hi);
    stringMergeImpl(arr, items, buf, lo, mid, hi);
}

static void stringMergeSort(std::vector<std::string>& arr) {
    if (arr.size() < 2) return;

    int n = (int)arr.size();
    std::vector<Item> items(n), buf(n);
    for (int i = 0; i < n; i++) items[i] = {i, 0};

    stringMergeSortRec(arr, items, buf, 0, n);

    // переставляем строки согласно найденному порядку
    std::vector<std::string> tmp(n);
    for (int i = 0; i < n; i++) tmp[i] = arr[items[i].idx];
    arr.swap(tmp);
}



static const int ALPHABET_SIZE = 256; // ASCII

static void msdRec(std::vector<std::string>& arr, int lo, int hi, int d,
                   bool useSwitch, int switchThreshold)
{
    if (lo >= hi) return;

    if (useSwitch && hi - lo + 1 < switchThreshold) {
        stringQuickSortRec(arr, lo, hi, d);
        return;
    }

    std::vector<int> count(ALPHABET_SIZE + 2, 0);
    for (int i = lo; i <= hi; i++) {
        count[charAt(arr[i], d) + 2]++;
    }

    for (int r = 0; r < ALPHABET_SIZE + 1; r++) {
        count[r + 1] += count[r];
    }

    std::vector<std::string> aux(hi - lo + 1);
    for (int i = lo; i <= hi; i++) {
        aux[count[charAt(arr[i], d) + 1]++] = arr[i];
    }

    for (int i = lo; i <= hi; i++) {
        arr[i] = aux[i - lo];
    }

    for (int r = 0; r < ALPHABET_SIZE; r++) {
        int newLo = lo + count[r];
        int newHi = lo + count[r + 1] - 1;
        if (newLo < newHi) msdRec(arr, newLo, newHi, d + 1, useSwitch, switchThreshold);
    }
}

static void msdRadixSort(std::vector<std::string>& arr) {
    if (arr.size() < 2) return;
    msdRec(arr, 0, (int)arr.size() - 1, 0, false, 0);
}

static void msdRadixSortWithSwitch(std::vector<std::string>& arr) {
    if (arr.size() < 2) return;
    msdRec(arr, 0, (int)arr.size() - 1, 0, true, 74);
}



struct MeasureResult {
    std::string algorithm;
    std::string arrayType;
    int size;
    double timeMs;
    long long comparisons;
};

class StringSortTester {
private:
    int runs;
    std::vector<MeasureResult> results;

    MeasureResult measure(
        const std::string& algoName,
        void (*sortFn)(std::vector<std::string>&),
        const std::string& arrayType,
        const std::vector<std::string>& data)
    {
        double bestTime = 1e18;
        long long lastComparisons = 0;

        for (int r = 0; r < runs; r++) {
            std::vector<std::string> arr = data;
            charComparisons = 0;
            auto t0 = std::chrono::high_resolution_clock::now();
            sortFn(arr);
            auto t1 = std::chrono::high_resolution_clock::now();
            double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            if (ms < bestTime) bestTime = ms;
            lastComparisons = charComparisons;
        }

        return {algoName, arrayType, (int)data.size(), bestTime, lastComparisons};
    }

public:
    StringSortTester(int runs = 5) : runs(runs) {}

    void test(const std::string& arrayType, const std::vector<std::string>& data) {
        results.push_back(measure("quicksort",              quickSort,              arrayType, data));
        results.push_back(measure("mergesort",              mergeSort,              arrayType, data));
        results.push_back(measure("string_quicksort",       stringQuickSort,        arrayType, data));
        results.push_back(measure("string_mergesort",       stringMergeSort,        arrayType, data));
        results.push_back(measure("msd_radix",              msdRadixSort,           arrayType, data));
        results.push_back(measure("msd_radix_with_switch",  msdRadixSortWithSwitch, arrayType, data));
    }

    void saveCsv(const std::string& filename) {
        std::ofstream csv(filename);
        csv << "algorithm,array_type,size,time_ms,char_comparisons\n";
        for (auto& r : results) {
            csv << r.algorithm   << ","
                << r.arrayType   << ","
                << r.size        << ","
                << r.timeMs      << ","
                << r.comparisons << "\n";
        }
    }
};



int main() {
    StringGenerator gen(42);
    StringSortTester tester(5);

    for (int n = 100; n <= 3000; n += 100) {
        tester.test("random",        gen.getRandom(n));
        tester.test("reverse",       gen.getReverseSorted(n));
        tester.test("nearly_sorted", gen.getNearlySorted(n));
        tester.test("prefix",        gen.getWithPrefix(n));
    }

    tester.saveCsv("result.csv");
}