#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

int comparisons = 0;

int partition(vector<int>& a, int low, int high)
{
    int pivot = a[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        comparisons++;

        if (a[j] <= pivot)
        {
            i++;
            swap(a[i], a[j]);
        }
    }

    swap(a[i + 1], a[high]);
    return i + 1;
}

int randomPartition(vector<int>& a, int low, int high)
{
    int r = low + rand() % (high - low + 1);
    swap(a[r], a[high]);
    return partition(a, low, high);
}

void randomQuickSort(vector<int>& a, int low, int high)
{
    if (low < high)
    {
        int p = randomPartition(a, low, high);

        randomQuickSort(a, low, p - 1);
        randomQuickSort(a, p + 1, high);
    }
}

int main()
{
    srand(time(0));

    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> a(n);

    cout << "Enter elements: ";
    for (int i = 0; i < n; i++)
        cin >> a[i];

    randomQuickSort(a, 0, n - 1);

    cout << "Sorted array: ";
    for (int x : a)
        cout << x << " ";

    cout << "\nNumber of comparisons: " << comparisons;

    return 0;
}