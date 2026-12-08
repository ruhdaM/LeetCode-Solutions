class Solution {
public:
    using ll = long long;

    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size(), ans = 0;
        ll totalSum = 0, leftSum = 0;
        ll minDiff = LLONG_MAX;

        for (int x : nums) {
            totalSum += x;
        }

        for (int i = 0; i < n; i++) {
            leftSum += nums[i];
            ll rightSum = totalSum - leftSum;

            ll leftAvg = leftSum / (i + 1);
            ll rightAvg = (i == n - 1) ? 0 : rightSum / (n - i - 1);

            ll diff = abs(leftAvg - rightAvg);

            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
};