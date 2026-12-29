
class Solution {
public:
    long long maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n, 0);

        for(int i = 0; i < edges.size(); i++) {
            int u = edges[i][0];
            int v = edges[i][1];

            pre[v] |= (1 << u);
        }

        int total = 1 << n;

        vector<long long> dp(total, -1);

        dp[0] = 0;

        for(int mask = 0; mask < total; mask++) {

            if(dp[mask] == -1) {
                continue;
            }

            int pos = __builtin_popcount(mask) + 1;

            for(int i = 0; i < n; i++) {

                int bit = (1 << i);

                if(mask & bit) {
                    continue;
                }

                if((mask & pre[i]) == pre[i]) {

                    int newMask = mask | bit;

                    long long profit = dp[mask] + 
                                       1LL * score[i] * pos;

                    dp[newMask] = max(dp[newMask], profit);
                }
            }
        }

        return dp[total - 1];
    }
};
