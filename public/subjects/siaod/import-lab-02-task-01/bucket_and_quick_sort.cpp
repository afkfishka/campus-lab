#define NOMINMAX
#include <windows.h>
#ifdef max
#undef max
#endif
#include <iostream>
#include <cstdlib>
#include <vector>
#include <ctime>
#include <chrono>

using namespace std;

void insertionSort(vector<int>& values)
{
    for (int i = 1; i < static_cast<int>(values.size()); i++)
    {
        int value = values[i];
        int j = i - 1;

        while (j >= 0 && values[j] > value)
        {
            values[j + 1] = values[j];
            j--;
        }

        values[j + 1] = value;
    }
}

void bucketSort(vector<int>& values)
{
    if (values.empty())
        return;

    int minValue = values[0];
    int maxValue = values[0];

    for (int i = 1; i < static_cast<int>(values.size()); i++)
    {
        if (values[i] < minValue)
            minValue = values[i];
        if (values[i] > maxValue)
            maxValue = values[i];
    }

    if (minValue == maxValue)
        return;

    const int bucketCount = 100;
    vector<vector<int> > buckets(bucketCount);
    long long range = static_cast<long long>(maxValue) - minValue + 1;

    for (int i = 0; i < static_cast<int>(values.size()); i++)
    {
        long long offset = static_cast<long long>(values[i]) - minValue;
        int index = static_cast<int>(offset * bucketCount / range);
        if (index >= bucketCount)
            index = bucketCount - 1;
        buckets[index].push_back(values[i]);
    }

    int position = 0;
    for (int i = 0; i < bucketCount; i++)
    {
        insertionSort(buckets[i]);
        for (int j = 0; j < static_cast<int>(buckets[i].size()); j++)
        {
            values[position] = buckets[i][j];
            position++;
        }
    }
}

void quickSort(vector<int>& values, int left, int right)
{
    int i = left;
    int j = right;
    int pivot = values[(left + right) / 2];

    while (i <= j)
    {
        while (values[i] < pivot)
            i++;
        while (values[j] > pivot)
            j--;

        if (i <= j)
        {
            int temp = values[i];
            values[i] = values[j];
            values[j] = temp;
            i++;
            j--;
        }
    }

    if (left < j)
        quickSort(values, left, j);
    if (i < right)
        quickSort(values, i, right);
}

void printFirstValues(const vector<int>& values)
{
    int count = static_cast<int>(values.size());
    if (count > 20)
        count = 20;

    for (int i = 0; i < count; i++)
        cout << values[i] << ' ';
    cout << endl;
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    const int SIZE = 10000;
    vector<int> original(SIZE);
    srand(static_cast<unsigned int>(time(0)));

    for (int i = 0; i < SIZE; i++)
        original[i] = rand() % 100000;

    vector<int> bucketValues = original;
    vector<int> quickValues = original;

    chrono::high_resolution_clock::time_point start = chrono::high_resolution_clock::now();
    bucketSort(bucketValues);
    chrono::high_resolution_clock::time_point finish = chrono::high_resolution_clock::now();
    double bucketTime = chrono::duration<double, milli>(finish - start).count();

    start = chrono::high_resolution_clock::now();
    quickSort(quickValues, 0, static_cast<int>(quickValues.size()) - 1);
    finish = chrono::high_resolution_clock::now();
    double quickTime = chrono::duration<double, milli>(finish - start).count();

    cout << "Количество элементов: " << SIZE << endl;
    cout << "Карманная сортировка: " << bucketTime << " мс" << endl;
    cout << "Быстрая сортировка: " << quickTime << " мс" << endl;
    cout << "Результаты совпадают: " << (bucketValues == quickValues ? "да" : "нет") << endl;
    cout << "Первые 20 элементов после сортировки:" << endl;
    printFirstValues(bucketValues);

    return 0;
}
