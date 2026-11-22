class Trie {
private:
    struct Node {
        Node () {
            children.fill(nullptr);
            eow = false;
        }

        array<Node*, 26> children;
        bool eow;
    };

    Node* root;
    unordered_set<string> words;

public:
    Trie() {
        root = new Node{};
    }

    ~Trie() {
        // implemente cleanup using DFS
    }

    void insert(string word) {
        Node* current = root;
        words.insert(word);

        for (char c : word) {
            if (current->children[c-'a'] == nullptr) {
                current->children[c-'a'] = new Node{};
            }

            current = current->children[c-'a'];
        }

        current->eow = true;
    }

    bool search(string word) {
        Node* current = root;

        for (char c : word) {
            if (current->children[c-'a'] == nullptr) {
                return false;
            }
            current = current->children[c-'a'];
        }

        return current->eow;
    }

    bool startsWith(string prefix) {
        Node* current = root;

        for (char c : prefix) {
            if (current->children[c-'a'] == nullptr) {
                return false;
            }
            current = current->children[c-'a'];
        }

        return true;
    }
};

/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * bool param_2 = obj->search(word);
 * bool param_3 = obj->startsWith(prefix);
 */
