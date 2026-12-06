
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll NEG = -(1LL << 60);

// res[i] = max(v[j])
// 단, i-R <= j <= i-L
vector<ll> rangeMax(
    const vector<ll>& v,
    int N, int L, int R
) {
    vector<ll> res(N + 1, NEG);
    deque<int> dq;

    for (int i = 0; i <= N; i++) {

        // 범위를 벗어난 후보 제거
        while (!dq.empty() && dq.front() < i - R) {
            dq.pop_front();
        }

        // 새로운 후보
        int j = i - L;

        if (j >= 0 && v[j] != NEG) {

            // 새로운 후보보다 열등한 후보 제거
            while (!dq.empty() &&
                   v[dq.back()] <= v[j]) {
                dq.pop_back();
            }

            dq.push_back(j);
        }

        // 유효 범위 내 최댓값
        if (!dq.empty()) {
            res[i] = v[dq.front()];
        }
    }

    return res;
}

// 시작 위치별 이전 최대 합을 이용해
// 종료 위치별 DP 계산
vector<ll> finish(
    const vector<ll>& pre,
    const vector<ll>& best,
    int N, int Kmin, int Kmax
) {
    vector<ll> cand(N + 1, NEG);

    for (int q = 0; q <= N; q++) {
        if (best[q] != NEG) {
            cand[q] = best[q] - pre[q];
        }
    }//bestB[q]: B가 q+1에서 시작할 때 선택 가능한 A의 최대 합
//q: 시작 위치 바로 앞의 인덱스, i: 종료 위치, i-q: 부분배열의 길이
    // 길이 제한을 만족하는 cand의 최댓값
    vector<ll> dp = rangeMax(
        cand, N, Kmin, Kmax
    );

    // 현재 부분 배열의 누적 합 반영
    for (int i = 1; i <= N; i++) {
        if (dp[i] != NEG) {
            dp[i] += pre[i];
        }//dpB[i]: B의 종료 위치가 정확히 i일 때 A+B의 최대 합
    }

    return dp;
}

// 배열 입력 및 누적 합 계산
vector<ll> readPrefix(int N) {

    vector<ll> pre(N + 1, 0);

    for (int i = 1; i <= N; i++) {
        ll x;
        cin >> x;

        pre[i] = pre[i - 1] + x;
    }

    return pre;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Kmin, Kmax;
    cin >> N >> Kmin >> Kmax;

    int L1, R1, L2, R2;
    cin >> L1 >> R1 >> L2 >> R2;

    vector<ll> preA = readPrefix(N);
    vector<ll> preB = readPrefix(N);
    vector<ll> preC = readPrefix(N);

    // A는 이전 배열이 없으므로
    // 어느 위치에서 시작하든 이전 합은 0
    vector<ll> initial(N + 1, 0);

    // A 선택
    vector<ll> dpA = finish(
        preA, initial, N, Kmin, Kmax
    );

    // A와 B 사이의 간격 조건
    vector<ll> bestB = rangeMax(
        dpA, N, L1, R1
    );

    // B 선택
    vector<ll> dpB = finish(
        preB, bestB, N, Kmin, Kmax
    );

    // B와 C 사이의 간격 조건
    vector<ll> bestC = rangeMax(
        dpB, N, L2, R2
    );

    // C 선택
    vector<ll> dpC = finish(
        preC, bestC, N, Kmin, Kmax
    );

    ll ans = *max_element(
        dpC.begin() + 1, dpC.end()
    );

    if (ans == NEG)
        cout << -1 << '\n';
    else
        cout << ans << '\n';

    return 0;
}
