#include <iostream>
#include <vector>
#include <algorithm>
#include <cstring>

using namespace std;

struct Edge {
    int to;
    int weight;
};

vector<Edge> adj[26];
int memo[26]; // 記憶化陣列，記錄從該點出發的最大路徑權重

int dfs(int u) {
    if (memo[u] != -1) return memo[u];
    
    int max_w = 0;
    for (const auto& edge : adj[u]) {
        max_w = max(max_w, edge.weight + dfs(edge.to));
    }
    
    return memo[u] = max_w;
}

int main() {
    // 優化輸入輸出效率
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    char start_node;
    int n;

    while (cin >> start_node >> n) {
        // 初始化圖與記憶化陣列
        for (int i = 0; i < 26; i++) {
            adj[i].clear();
        }
        memset(memo, -1, sizeof(memo));

        for (int i = 0; i < n; i++) {
            char u, v;
            int w;
            cin >> u >> v >> w;
            adj[u - 'A'].push_back({v - 'A', w});
        }

        cout << dfs(start_node - 'A') << "\n";
    }

    return 0;
}
