#include <iostream>
#include <vector>
using namespace std;

const int t = 2;

class BTreeNode
{
public:
    vector<int> keys;
    vector<BTreeNode*> child;
    bool leaf;

    BTreeNode(bool l)
    {
        leaf = l;
    }

    bool search(int k)
    {
        int i = 0;

        while (i < keys.size() && k > keys[i])
            i++;

        if (i < keys.size() && keys[i] == k)
            return true;

        if (leaf)
            return false;

        return child[i]->search(k);
    }

    void splitChild(int i)
    {
        BTreeNode* y = child[i];
        BTreeNode* z = new BTreeNode(y->leaf);

        int mid = y->keys[t - 1];

        z->keys.assign(y->keys.begin() + t, y->keys.end());
        y->keys.resize(t - 1);

        if (!y->leaf)
        {
            z->child.assign(y->child.begin() + t, y->child.end());
            y->child.resize(t);
        }

        keys.insert(keys.begin() + i, mid);
        child.insert(child.begin() + i + 1, z);
    }

    void insertNonFull(int k)
    {
        int i = keys.size();

        while (i > 0 && keys[i - 1] > k)
            i--;

        if (leaf)
            keys.insert(keys.begin() + i, k);

        else
        {
            if (child[i]->keys.size() == 2 * t - 1)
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
        if (root->keys.size() == 2 * t - 1)
        {
            BTreeNode* s = new BTreeNode(false);

            s->child.push_back(root);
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