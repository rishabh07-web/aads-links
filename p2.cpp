#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

int partition(vector<int>& a, int low, int high)
{
    int pivot = a[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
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

int randomSelect(vector<int>& a, int low, int high, int i)
{
    if (low == high)
        return a[low];

    int q = randomPartition(a, low, high);
    int k = q - low + 1;

    if (i == k)
        return a[q];

    else if (i < k)
        return randomSelect(a, low, q - 1, i);

    else
        return randomSelect(a, q + 1, high, i - k);
}

int main()
{
    srand(time(0));

    int n, i;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> a(n);

    cout << "Enter elements: ";
    for (int j = 0; j < n; j++)
        cin >> a[j];

    cout << "Enter rank: ";
    cin >> i;

    if (i < 1 || i > n)
    {
        cout << "Invalid rank";
        return 0;
    }

    cout << "Required smallest element: "
         << randomSelect(a, 0, n - 1, i);

    return 0;
}