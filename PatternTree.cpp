#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <algorithm>

#define pattern_size 16

struct BKNode {
    std::string pattern;
    int id; // Optional: can be used to store an identifier for the pattern
    std::unordered_map<int, BKNode*> children;
    BKNode(const std::string &p, int i) : pattern(p), id(i) {}
};

// Hamming distance for fixed-size patterns
static int hamming(const std::string &a, const std::string &b) {
    if (a.size() != b.size()) return (int)std::max(a.size(), b.size());
    int d = 0;
    for (size_t i = 0; i < a.size(); ++i) if (a[i] != b[i]) ++d;
    return d;
}

class BKTree {
    BKNode *root = nullptr;
public:
    BKTree() = default;
    ~BKTree() { clear(root); }

    void insert(const std::string &p, int i) {
        if (!root) { root = new BKNode(p, i); return; }
        BKNode *node = root;
        while (true) {
            int d = hamming(node->pattern, p);
            auto it = node->children.find(d);
            if (it != node->children.end()) { node = it->second; continue; }
            BKNode *child = new BKNode(p, i);
            node->children[d] = child;
            break;
        }
    }

    void search(const std::string &q, int radius, std::vector<std::pair<std::string,int>> &out) const {
        if (!root) return;
        search_node(root, q, radius, out);
    }

private:
    void search_node(BKNode *node, const std::string &q, int radius, std::vector<std::pair<std::string,int>> &out) const {
        int d = hamming(node->pattern, q);
        if (d <= radius) out.emplace_back(node->pattern, d);
        int lo = d - radius;
        int hi = d + radius;
        for (const auto &kv : node->children) {
            int edge = kv.first;
            if (edge < lo || edge > hi) continue;
            search_node(kv.second, q, radius, out);
        }
    }

    void clear(BKNode *n) {
        if (!n) return;
        for (auto &kv : n->children) clear(kv.second);
        delete n;
    }
};

int main() {
    return 0;
}
