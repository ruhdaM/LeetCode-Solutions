class Solution {
public:
    using ll = long long;

    ll maxProduct(vector<int>& nums) {
        ll first = 0, second = 0;

        for (int x : nums) {
            ll val = abs(x);

            if (val >= first) {
                second = first;
                first = val;
            } else if (val > second) {
                second = val;
            }
        }

        return first * second * 100000LL;
    }
};