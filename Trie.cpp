#include <iostream>
using namespace std;

class Trienode
{
public:
    Trienode *child[26];
    bool IsEnd;
    Trienode()
    {
        IsEnd = false;
        for (int i = 0; i < 26; i++)
        {
            child[i] = nullptr;
        }
    }
};
class Trie
{
private:
    Trienode *Root;

public:
    Trie()
    {

        Root = new Trienode();
    }
    void insert(string word)
    {
        Trienode *node = Root;
        for (int i = 0; i < word.length(); i++)
        {
            char c = word[i];
            int index = c - 'a';
            if (!node->child[index])
                node->child[index] = new Trienode();
            node = node->child[index];
        }
        node->IsEnd = true;
    }
    bool search(string word)
    {
        Trienode *node = Root;
        for (int i = 0; i < word.length(); i++)
        {
            char c = word[i];
            int index = c - 'a';
            if (!node->child[index])
                return false;

            node = node->child[index];
        }
        return node->IsEnd;
    }
    void remove(string word)
    {
        Trienode *node = Root;
        Trienode *nodes[word.length()];
        int indices[word.length()];

        for (int i = 0; i < word.length(); i++)
        {
            int index = word[i] - 'a';
            if (!node->child[index])
            {
                cout << "word" << word << "not exist in trie" << endl;
                return;
            }
            nodes[i] = node;
            indices[i] = index;
            node = node->child[index];
        }

        node->IsEnd = false;

        for (int i = word.length() - 1; i >= 0; i--)
        {
            Trienode *parent = nodes[i];
            int index = indices[i];

            bool hasChild = false;
            for (int j = 0; j < 26; j++)
                if (node->child[j])
                    hasChild = true;

            if (node->IsEnd || hasChild)
                break;

            delete node;
            parent->child[index] = nullptr;

            node = parent;
        }
    }
};

int main()
{    //test pishnahadi 
    Trie T;

    T.insert("app");
    T.insert("apple");
    T.insert("bat");

    cout << "Search 'app': " << T.search("app") << endl;
    cout << "Search   'apple': " << T.search("apple") << endl;
    cout << "Search bat: " << T.search("bat") << endl;

    cout << "remo app" << endl;
    T.remove("app");
    cout << "Search 'app': " << T.search("app") << endl;

    cout << "remo apple" << endl;
    T.remove("apple");
    cout << "Search 'apple': " << T.search("apple") << endl;

    cout << "remo bat" << endl;
    T.remove("bat");
    cout << "Search 'bat': " << T.search("bat") << endl;

    return 0;
}
