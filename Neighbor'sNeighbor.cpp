#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<long long> A(N + 1);

    for (int i = 1; i <= N; i++) {
        cin >> A[i];
    }

    vector<vector<long long>> adj(N + 1);

    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(A[v]);
        adj[v].push_back(A[u]);
    }

    long long ans = LLONG_MAX;

    for (int i = 1; i <= N; i++) {

        if (adj[i].size() < 2)
            continue;

        sort(adj[i].begin(), adj[i].end());

        int l = 0;
        int r = adj[i].size() - 1;

        while (l < r) {
            long long sum = adj[i][l] + adj[i][r];

            ans = min(ans, abs(sum));

            if (sum < 0) {
                l++;
            }
            else if (sum > 0) {
                r--;
            }
            else {
                cout << 0 << '\n';
                return 0;
            }
        }
    }

    cout << ans << '\n';

    return 0;
}