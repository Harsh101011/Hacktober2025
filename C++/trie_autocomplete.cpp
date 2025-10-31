#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <unordered_map>
using namespace std;

struct TrieNode {
    unordered_map<char, TrieNode*> children;
    bool isEndOfWord;
    int frequency;
    
    TrieNode() : isEndOfWord(false), frequency(0) {}
};

class Trie {
private:
    TrieNode* root;
    
    void collectWords(TrieNode* node, string prefix, vector<pair<string, int>>& results) {
        if (node->isEndOfWord) {
            results.push_back({prefix, node->frequency});
        }
        
        for (auto& p : node->children) {
            collectWords(p.second, prefix + p.first, results);
        }
    }
    
    void deleteHelper(TrieNode* node) {
        for (auto& p : node->children) {
            deleteHelper(p.second);
        }
        delete node;
    }
    
public:
    Trie() {
        root = new TrieNode();
    }
    
    ~Trie() {
        deleteHelper(root);
    }
    
    // Insert word with frequency tracking
    void insert(const string& word) {
        TrieNode* curr = root;
        for (char ch : word) {
            if (curr->children.find(ch) == curr->children.end()) {
                curr->children[ch] = new TrieNode();
            }
            curr = curr->children[ch];
        }
        curr->isEndOfWord = true;
        curr->frequency++;
    }
    
    // Search for exact word
    bool search(const string& word) {
        TrieNode* curr = root;
        for (char ch : word) {
            if (curr->children.find(ch) == curr->children.end()) {
                return false;
            }
            curr = curr->children[ch];
        }
        return curr->isEndOfWord;
    }
    
    // Check if prefix exists
    bool startsWith(const string& prefix) {
        TrieNode* curr = root;
        for (char ch : prefix) {
            if (curr->children.find(ch) == curr->children.end()) {
                return false;
            }
            curr = curr->children[ch];
        }
        return true;
    }
    
    // Get autocomplete suggestions sorted by frequency
    vector<string> autocomplete(const string& prefix, int maxResults = 5) {
        TrieNode* curr = root;
        
        // Navigate to prefix
        for (char ch : prefix) {
            if (curr->children.find(ch) == curr->children.end()) {
                return {};
            }
            curr = curr->children[ch];
        }
        
        // Collect all words with this prefix
        vector<pair<string, int>> results;
        collectWords(curr, prefix, results);
        
        // Sort by frequency (descending)
        sort(results.begin(), results.end(), 
             [](const pair<string, int>& a, const pair<string, int>& b) {
                 return a.second > b.second;
             });
        
        // Return top results
        vector<string> suggestions;
        for (int i = 0; i < min(maxResults, (int)results.size()); i++) {
            suggestions.push_back(results[i].first + " (" + to_string(results[i].second) + ")");
        }
        
        return suggestions;
    }
};

int main() {
    Trie trie;
    
    // Insert words with frequencies
    trie.insert("apple");
    trie.insert("apple");
    trie.insert("apple");
    trie.insert("application");
    trie.insert("application");
    trie.insert("apply");
    trie.insert("append");
    trie.insert("apropos");
    trie.insert("banana");
    trie.insert("band");
    
    // Search
    cout << "Search 'apple': " << (trie.search("apple") ? "Found" : "Not found") << endl;
    cout << "Search 'app': " << (trie.search("app") ? "Found" : "Not found") << endl;
    
    // Prefix check
    cout << "\nStarts with 'app': " << (trie.startsWith("app") ? "Yes" : "No") << endl;
    
    // Autocomplete
    cout << "\nAutocomplete suggestions for 'app':" << endl;
    vector<string> suggestions = trie.autocomplete("app");
    for (const string& s : suggestions) {
        cout << "  " << s << endl;
    }
    
    cout << "\nAutocomplete suggestions for 'ban':" << endl;
    suggestions = trie.autocomplete("ban");
    for (const string& s : suggestions) {
        cout << "  " << s << endl;
    }
    
    return 0;
}
