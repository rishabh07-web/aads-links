#include <iostream>
#include <map>
#include <string>
using namespace std;

struct Node
{
    map<char, Node*> children;
};

class SuffixTrie
{
    Node* root = new Node();

public:
    void bruteForceSuffixTrie(string T)
    {
        int n = T.length();

        for (int i = n - 1; i >= 0; i--)
        {
            Node* node = root;
            int j = i;

            // Traverse existing edges
            while (j < n &&
                   node->children.count(T[j]))
            {
                node = node->children[T[j]];
                j++;
            }

            // Create remaining edges
            for (int k = j; k < n; k++)
            {
                Node* newNode = new Node();

                node->children[T[k]] = newNode;
                node = newNode;
            }
        }
    }

    void display(Node* node, int depth)
    {
        for (auto entry : node->children)
        {
            for (int i = 0; i < depth; i++)
                cout << "    ";

            cout << "|-- " << entry.first << endl;

            display(entry.second, depth + 1);
        }
    }

    void print()
    {
        cout << "Root\n";
        display(root, 0);
    }
};

int main()
{
    string text;

    cout << "Enter string: ";
    cin >> text;

    SuffixTrie tree;

    tree.bruteForceSuffixTrie(text);

    cout << "Suffix Trie:\n";
    tree.print();

    return 0;
}