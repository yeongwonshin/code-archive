/*
[문제]
N개의 파일이 순서대로 배치되어 있다.
서로 인접한 두 파일만 합칠 수 있으며,
합치는 비용은 두 파일의 크기의 합이다.

모든 파일을 하나의 파일로 합치는 최소 비용을 구하라.
일반적인 O(N^3) 구간 DP로는 시간 제한을 만족할 수 없다.

입력: N
      A1 A2 ... AN
출력: 최소 비용

1 <= N <= 3,000
1 <= Ai <= 1,000,000,000

시간복잡도: O(N^2)
공간복잡도: O(N^2)
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

using ll = long long;
const ll INF = (1LL << 60);

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<ll> a(n + 1);
    vector<ll> prefix(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        prefix[i] = prefix[i - 1] + a[i];
    }

    vector<vector<ll>> dp(
        n + 2, vector<ll>(n + 2, 0)
    );

    vector<vector<int>> opt(
        n + 2, vector<int>(n + 2, 0)
    );

    for (int i = 1; i <= n; i++) {
        dp[i][i] = 0;
        opt[i][i] = i;
    }

    for (int len = 2; len <= n; len++) {
        for (int i = 1; i + len - 1 <= n; i++) {
            int j = i + len - 1;

            dp[i][j] = INF;

            ll cost = prefix[j] - prefix[i - 1];

            // Knuth Optimization
            int left = opt[i][j - 1];
            int right = min(j - 1, opt[i + 1][j]);

            for (int k = left; k <= right; k++) {
                ll candidate =
                    dp[i][k] + dp[k + 1][j] + cost;

                if (candidate < dp[i][j]) {
                    dp[i][j] = candidate;
                    opt[i][j] = k;
                }
            }
        }
    }

    cout << dp[1][n] << '\n';

    return 0;
}