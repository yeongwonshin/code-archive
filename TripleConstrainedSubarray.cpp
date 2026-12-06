
#include <bits/stdc++.h>
using namespace std;

const long long NEG = -(1LL << 60);

// 이전 단계 DP와 현재 부분 배열 합을 이용하여
// 다음 단계 DP 계산
//dpA[a]: A의 시작 위치가 정확히 a일 때의 합
//dpB[b]: B의 시작 위치가 정확히 b일 때 A와 B의 최대합
//dbC[c]: C의 시작 위치가 정확히 c일 때 A, B, C의 최대합
vector<long long> solve(
    const vector<long long>& prev,
    const vector<long long>& sum,
    int M, int L, int R
) {
    vector<long long> dp(M + 1, NEG);
    deque<int> dq;

    for (int i = 1; i <= M; i++) {

        // 1. 유효 범위를 벗어난 인덱스 제거
        while (!dq.empty() && dq.front() < i - R) {
            dq.pop_front();
        }

        // 2. 새롭게 고려할 이전 단계의 시작 위치
        int j = i - L;

        // 도달 가능한 상태만 덱에 삽입
        if (j >= 1 && prev[j] != NEG) {

            // 새 원소보다 작거나 같은 원소 제거
            while (!dq.empty() &&
                   prev[dq.back()] <= prev[j]) {
                dq.pop_back();
            }

            dq.push_back(j);
        }

        // 3. 현재 범위의 최댓값을 이용하여 DP 계산
        if (!dq.empty()) {
            dp[i] = prev[dq.front()] + sum[i];
        }//prev[dq.front()]자체가 이미 유효 범위 내 최댓값이므로 max를 굳이 안쓴것
    }

    return dp;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    int L1, R1, L2, R2;
    cin >> L1 >> R1 >> L2 >> R2;

    vector<long long> A(N + 1);
    vector<long long> B(N + 1);
    vector<long long> C(N + 1);

    vector<long long> preA(N + 1, 0);
    vector<long long> preB(N + 1, 0);
    vector<long long> preC(N + 1, 0);

    for (int i = 1; i <= N; i++) {
        cin >> A[i];
        preA[i] = preA[i - 1] + A[i];
    }

    for (int i = 1; i <= N; i++) {
        cin >> B[i];
        preB[i] = preB[i - 1] + B[i];
    }

    for (int i = 1; i <= N; i++) {
        cin >> C[i];
        preC[i] = preC[i - 1] + C[i];
    }

    int M = N - K + 1;

    vector<long long> sumA(M + 1);
    vector<long long> sumB(M + 1);
    vector<long long> sumC(M + 1);

    // 길이 K인 부분 배열의 합 계산
    for (int i = 1; i <= M; i++) {
        sumA[i] = preA[i + K - 1] - preA[i - 1];
        sumB[i] = preB[i + K - 1] - preB[i - 1];
        sumC[i] = preC[i + K - 1] - preC[i - 1];
    }

    // A에서 선택
    vector<long long> dpA = sumA;

    // A와 B에서 선택
    vector<long long> dpB = solve(
        dpA, sumB, M, L1, R1
    );

    // A, B, C에서 선택
    vector<long long> dpC = solve(
        dpB, sumC, M, L2, R2
    );

    long long ans = NEG;

    for (int i = 1; i <= M; i++) {
        ans = max(ans, dpC[i]);
    }

    if (ans == NEG)
        cout << -1 << '\n';
    else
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

    int L1, R1, L2, R2;
    cin >> L1 >> R1 >> L2 >> R2;

    vector<long long> preA(N + 1, 0);
    vector<long long> preB(N + 1, 0);
    vector<long long> preC(N + 1, 0);

    long long x;

    for (int i = 1; i <= N; i++) {
        cin >> x;
        preA[i] = preA[i - 1] + x;
    }

    for (int i = 1; i <= N; i++) {
        cin >> x;
        preB[i] = preB[i - 1] + x;
    }

    for (int i = 1; i <= N; i++) {
        cin >> x;
        preC[i] = preC[i - 1] + x;
    }

    int M = N - K + 1;

    deque<pair<int, long long>> dqA;
    deque<pair<int, long long>> dqAB;

    long long ans = LLONG_MIN;

    for (int c = 1; c <= M; c++) {

        int b = c - L2;
        int a = b - L1;

        // 1. 범위를 벗어난 A 제거
        while (!dqA.empty() &&
               dqA.front().first < b - R1) {
            dqA.pop_front();
        }

        // 2. 새로운 A 추가
        if (a >= 1) {
            long long sumA =
                preA[a + K - 1] - preA[a - 1];

            while (!dqA.empty() &&
                   dqA.back().second <= sumA) {
                dqA.pop_back();
            }

            dqA.push_back({a, sumA});
        }

        // 3. 범위를 벗어난 A+B 제거
        while (!dqAB.empty() &&
               dqAB.front().first < c - R2) {
            dqAB.pop_front();
        }

        // 4. 새로운 A+B 추가
        if (b >= 1 && !dqA.empty()) {
            long long sumB =
                preB[b + K - 1] - preB[b - 1];

            long long sumAB =
                dqA.front().second + sumB;

            while (!dqAB.empty() &&
                   dqAB.back().second <= sumAB) {
                dqAB.pop_back();
            }

            dqAB.push_back({b, sumAB});
        }

        // 5. A+B+C의 최댓값 계산
        if (!dqAB.empty()) {
            long long sumC =
                preC[c + K - 1] - preC[c - 1];

            ans = max(ans,
                      dqAB.front().second + sumC);
        }
    }

    if (ans == LLONG_MIN)
        cout << -1 << '\n';
    else
        cout << ans << '\n';

    return 0;
}

*/