#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    vector<int> A(N + 1), B(N + 1);
    vector<int> preA(N + 1, 0), preB(N + 1, 0);

    for (int i = 1; i <= N; i++) {
        cin >> A[i];
        preA[i] = preA[i - 1] + A[i];
    }

    for (int i = 1; i <= N; i++) {
        cin >> B[i];
        preB[i] = preB[i - 1] + B[i];
    }

    int maxA = INT_MIN;
    int ans = INT_MIN;

    for (int b = 2; b <= N - K + 1; b++) {
        int a = b - 1;

        int sumA = preA[a + K - 1] - preA[a - 1];
        int sumB = preB[b + K - 1] - preB[b - 1];

        maxA = max(maxA, sumA);

        ans = max(ans, maxA + sumB);
    }

    cout << ans << '\n';

    return 0;
}