class Solution {
public:
    vector<int> parent;
    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }
    void unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x != y)
            parent[x] = y;
    }
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        for (int i = 0; i < n; i++)
            parent[i] = i;
        for (auto& p : pairs)
            unite(p[0], p[1]);
        unordered_map<int, priority_queue<char, vector<char>, greater<char>>> groups;
        for (int i = 0; i < n; i++) {
            groups[find(i)].push(s[i]);
        }
        string ans = s;
        for (int i = 0; i < n; i++) {
            int root = find(i);
            ans[i] = groups[root].top();
            groups[root].pop();
        }
        return ans;
    }
};