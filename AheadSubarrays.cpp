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
/*
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    vector<long long> A(N + 1), B(N + 1);
    vector<long long> prefixA(N + 1, 0);
    vector<long long> prefixB(N + 1, 0);

    for (int i = 1; i <= N; i++) {
        cin >> A[i];
        prefixA[i] = prefixA[i - 1] + A[i];
    }

    for (int i = 1; i <= N; i++) {
        cin >> B[i];
        prefixB[i] = prefixB[i - 1] + B[i];
    }

    int M = N - K + 1; 길이가 k인 연속 부분 배열 만들 수 있는 시작 위치의 개수

    vector<long long> sumA(M + 1);
    vector<long long> sumB(M + 1);
    vector<long long> dp(M + 1, LLONG_MIN);

    for (int i = 1; i <= M; i++) {
        sumA[i] = prefixA[i + K - 1] - prefixA[i - 1];
        sumB[i] = prefixB[i + K - 1] - prefixB[i - 1];
    }

    for (int i = 1; i <= M; i++) {
        dp[i] = max(dp[i - 1], sumA[i]);
    }

    long long ans = LLONG_MIN;

    for (int i = 2; i <= M; i++) {
        ans = max(ans, dp[i - 1] + sumB[i]);
    }

    cout << ans << '\n';

    return 0;
}

*/