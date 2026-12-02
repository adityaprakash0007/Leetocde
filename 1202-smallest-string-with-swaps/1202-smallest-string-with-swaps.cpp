class Solution {
public:
    void dfs(int node, vector<int>& vis, vector<vector<int>>& adj,
             string& s, vector<int>& indices) {

        vis[node] = 1;
        indices.push_back(node);

        for(int i = 0; i < adj[node].size(); i++) {
            int next = adj[node][i];

            if(!vis[next]) {
                dfs(next, vis, adj, s, indices);
            }
        }
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {

        int n = s.size();

        vector<vector<int>> adj(n);

        for(int i = 0; i < pairs.size(); i++) {
            int u = pairs[i][0];
            int v = pairs[i][1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> vis(n, 0);

        for(int i = 0; i < n; i++) {

            if(!vis[i]) {

                vector<int> indices;

                dfs(i, vis, adj, s, indices);

                string chars = "";

                for(int j = 0; j < indices.size(); j++) {
                    chars += s[indices[j]];
                }

                sort(indices.begin(), indices.end());
                sort(chars.begin(), chars.end());

                for(int j = 0; j < indices.size(); j++) {
                    s[indices[j]] = chars[j];
                }
            }
        }

        return s;
    }
};