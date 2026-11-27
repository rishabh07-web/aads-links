#include <iostream>
#include <string>
using namespace std;

void computeLPS(string& pattern, int lps[])
{
    int length = 0;
    int i = 1;

    lps[0] = 0;

    while (i < pattern.length())
    {
        if (pattern[i] == pattern[length])
        {
            length++;
            lps[i] = length;
            i++;
        }
        else
        {
            if (length != 0)
                length = lps[length - 1];

            else
            {
                lps[i] = 0;
                i++;
            }
        }
    }
}

void KMP(string& text, string& pattern)
{
    int n = text.length();
    int m = pattern.length();

    if (m == 0)
        return;

    int* lps = new int[m];

    computeLPS(pattern, lps);

    cout << "LPS array: ";
    for (int i = 0; i < m; i++)
        cout << lps[i] << " ";

    cout << endl;

    int i = 0, j = 0;
    bool found = false;

    while (i < n)
    {
        if (text[i] == pattern[j])
        {
            i++;
            j++;
        }

        if (j == m)
        {
            cout << "Pattern found at index "
                 << i - j << endl;

            found = true;
            j = lps[j - 1];
        }

        else if (i < n && text[i] != pattern[j])
        {
            if (j != 0)
                j = lps[j - 1];

            else
                i++;
        }
    }

    if (!found)
        cout << "Pattern not found";

    delete[] lps;
}

int main()
{
    string text, pattern;

    cout << "Enter text: ";
    getline(cin, text);

    cout << "Enter pattern: ";
    getline(cin, pattern);

    KMP(text, pattern);

    return 0;
}
