
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> freq(n + 1, 0);

        int minPrice = INT_MAX;

        for (auto &it : items) {
            freq[it[0]]++;
            minPrice = min(minPrice, it[1]);
        }

        // Count items whose factors are multiples
        vector<int> gain(n + 1, 0);

        for (int i = 1; i <= n; i++) {
            for (int j = i; j <= n; j += i) {
                gain[i] += freq[j];
            }
            gain[i]--;
        }

        // Store useful boosted purchases
        vector<pair<int, int>> v;

        for (auto &it : items) {
            int f = it[0];
            int p = it[1];

            if (gain[f] > 0 && 1LL * p < 2LL * minPrice) {
                v.push_back({p, gain[f]});
            }
        }

        // Cheapest boosted purchases first
        sort(v.begin(), v.end());

        long long ans = 0;
        long long rem = budget;

        for (auto &[p, g] : v) {
            long long cnt = min(1LL * g, rem / p);

            ans += 2 * cnt;
            rem -= cnt * p;
        }

        // Spend remaining budget on cheapest normal items
        ans += rem / minPrice;

        return (int)ans;
    }
};

