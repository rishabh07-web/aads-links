#include <iostream>
using namespace std;

const int t = 2;

class BTreeNode
{
public:
    int keys[2 * t - 1];
    BTreeNode* child[2 * t];
    int n;
    bool leaf;

    BTreeNode(bool l)
    {
        leaf = l;
        n = 0;
    }

    bool search(int k)
    {
        int i = 0;

        while (i < n && k > keys[i])
            i++;

        if (i < n && keys[i] == k)
            return true;

        if (leaf)
            return false;

        return child[i]->search(k);
    }

    void splitChild(int i)
    {
        BTreeNode* y = child[i];
        BTreeNode* z = new BTreeNode(y->leaf);

        z->n = t - 1;

        for (int j = 0; j < t - 1; j++)
            z->keys[j] = y->keys[j + t];

        if (!y->leaf)
        {
            for (int j = 0; j < t; j++)
                z->child[j] = y->child[j + t];
        }

        y->n = t - 1;

        for (int j = n; j >= i + 1; j--)
            child[j + 1] = child[j];

        child[i + 1] = z;

        for (int j = n - 1; j >= i; j--)
            keys[j + 1] = keys[j];

        keys[i] = y->keys[t - 1];
        n++;
    }

    void insertNonFull(int k)
    {
        int i = n - 1;

        if (leaf)
        {
            while (i >= 0 && keys[i] > k)
            {
                keys[i + 1] = keys[i];
                i--;
            }

            keys[i + 1] = k;
            n++;
        }

        else
        {
            while (i >= 0 && keys[i] > k)
                i--;

            i++;

            if (child[i]->n == 2 * t - 1)
            {
                splitChild(i);

                if (k > keys[i])
                    i++;
            }

            child[i]->insertNonFull(k);
        }
    }
};

class BTree
{
    BTreeNode* root = new BTreeNode(true);

public:
    void insert(int k)
    {
        if (root->n == 2 * t - 1)
        {
            BTreeNode* s = new BTreeNode(false);

            s->child[0] = root;
            s->splitChild(0);
            root = s;
        }

        root->insertNonFull(k);
    }

    bool search(int k)
    {
        return root->search(k);
    }
};

int main()
{
    BTree tree;
    int n, k;

    cout << "Enter number of elements: ";
    cin >> n;

    cout << "Enter elements: ";

    for (int i = 0; i < n; i++)
    {
        cin >> k;
        tree.insert(k);
    }

    cout << "Enter key to search: ";
    cin >> k;

    if (tree.search(k))
        cout << "Key found";
    else
        cout << "Key not found";

    return 0;
}
