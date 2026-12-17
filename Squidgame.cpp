#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, K;
    cin >> N >> K;

    vector<ll> A(N), B(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    for (int i = 0; i < N; i++) cin >> B[i];

    vector<vector<ll>> dp(K+1, vector<ll>(2, LLONG_MIN));
    //dp[k][b]:k는 전환횟수, b는 A일때 0, B일때 1. 현재까지 최대 점수
    vector<vector<ll>> newdp(K+1, vector<ll>(2, LLONG_MIN));

    dp[0][0] = 0;

    //dp[k][b]:i-1번째 위치까지 왔고, 전환을 k번 사용했고, 현재 다리는 b이다.
    
    for (int i = 0; i < N; i++) {//i는 스텝 진행 현황을 표현

        for (int k = 0; k <= K; k++)
            for (int b = 0; b < 2; b++)
                newdp[k][b] = LLONG_MIN;//방향이 두 갈래이므로 newdp추가

        for (int k = 0; k <= K; k++) {
            for (int b = 0; b < 2; b++) {

                if (dp[k][b] == LLONG_MIN) continue;//도달불가하면 스킵

                ll score_same = (b == 0 ? A[i] : B[i]);
                newdp[k][b] = max(newdp[k][b],
                                  dp[k][b] + score_same);//같은다리유지

                if (k < K) {
                    int nb = 1 - b;//방향 전환
                    ll score_switch = (nb == 0 ? A[i] : B[i]);
                    newdp[k+1][nb] = max(newdp[k+1][nb],
                                         dp[k][b] + score_switch);
                }//방향전환을 했기에 k+1
            }
        }

        dp = newdp;
    }

    ll ans = LLONG_MIN;
    for (int k = 0; k <= K; k++)
        for (int b = 0; b < 2; b++)
            ans = max(ans, dp[k][b]);

    cout << ans << "\n";
}
