
class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        auto count = [&](bool down) -> long long {
            vector<int> dp(n, 0);
            long long ans = 0;

            for (int step = 0; step < m; step++) {
                int i = down ? m - 1 - step : step;

                vector<int> curr(n, 0);

                for (int j = 0; j < n; j++) {
                    if (grid[i][j] == 0)
                        continue;

                    int left = (j > 0) ? dp[j - 1] : 0;
                    int mid = dp[j];
                    int right = (j + 1 < n) ? dp[j + 1] : 0;

                    curr[j] = 1 + min({left, mid, right});

                    ans += curr[j] - 1;
                }

                dp.swap(curr);
            }

            return ans;
        };

        return count(true) + count(false);
    }
};
