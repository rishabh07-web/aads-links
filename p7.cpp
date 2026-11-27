
#include <iostream>
#include <map>
#include <string>
using namespace std;

class Node {
public:
    map<char, Node*> child;
    string label;
    bool end = false;
};

class SuffixTree {
    Node* root = new Node;

public:
    void bruteForceSuffixTrie(string T) {
        int n = T.length();

        for (int i = n - 1; i >= 0; i--) {
            Node* node = root;
            int j = i;

            while (j < n && node->child.count(T[j])) {
                node = node->child[T[j]];
                j++;
            }

            for (int k = j; k < n; k++) {
                Node* newNode = new Node;
                newNode->label = T[k];
                node->child[T[k]] = newNode;
                node = newNode;
            }

            node->end = true;
        }
    }

    void compress(Node* node) {
        for (auto p : node->child) {
            Node* v = p.second;

            while (!v->end && v->child.size() == 1) {
                Node* u = v->child.begin()->second;

                v->label += u->label;
                v->end = u->end;
                v->child = u->child;

                delete u;
            }

            compress(v);
        }
    }

    void display(Node* node, string space) {
        for (auto p : node->child) {
            Node* v = p.second;

            cout << space << v->label;
            if (v->end)
                cout << " *";
            cout << endl;

            display(v, space + "    ");
        }
    }

    void build(string T) {
        bruteForceSuffixTrie(T);
        compress(root);
        display(root, "");
    }
};

int main() {
    string T;
    cout << "Enter string: ";
    cin >> T;

    SuffixTree tree;
    cout << "Suffix Tree:" << endl;
    tree.build(T);

    return 0;
}
