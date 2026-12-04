#include <algorithm>
#include <array>
#include <deque>
#include <string>
#include <vector>

using namespace std;

class StreamChecker {
private:
    struct TrieNode {
        array<TrieNode*, 26> children{};
        bool isEnd = false;

        TrieNode() {
            children.fill(nullptr);
        }
    };

    TrieNode* root;
    deque<char> stream;
    size_t maxLen = 0;

public:
    StreamChecker(vector<string>& words) {
        root = new TrieNode();
        for (const string& word : words) {
            maxLen = max(maxLen, word.size());
            TrieNode* curr = root;
            for (int i = static_cast<int>(word.size()) - 1; i >= 0; --i) {
                int idx = word[i] - 'a';
                if (curr->children[idx] == nullptr) {
                    curr->children[idx] = new TrieNode();
                }
                curr = curr->children[idx];
            }
            curr->isEnd = true;
        }
    }

    bool query(char letter) {
        stream.push_front(letter);
        if (stream.size() > maxLen) {
            stream.pop_back();
        }

        TrieNode* curr = root;
        for (char c : stream) {
            int idx = c - 'a';
            if (curr->children[idx] == nullptr) {
                return false;
            }
            curr = curr->children[idx];
            if (curr->isEnd) {
                return true;
            }
        }
        return false;
    }
};