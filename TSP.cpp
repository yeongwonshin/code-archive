/*외판원이 총 N개의 도시를 방문하려고 한다.

외판원은 1번 도시에서 출발하여 나머지 모든 도시를 정확히 한 번씩 방문한 후, 다시 1번 도시로 돌아와야 한다.

도시 사이의 이동 비용은 방향에 따라 다를 수 있으며, 일부 도시 사이에는 이동 가능한 도로가 존재하지 않는다.

또한 다음과 같은 추가 조건이 존재한다.
- 방문 순서 제약: \((A,B)\)가 주어지면 반드시 A번 도시를 방문한 이후에 B번 도시를 방문해야 한다.
- 할인권: 전체 순회 과정에서 단 한 번, 이동 비용을 50% 할인받을 수 있다. 소수점 이하는 버린다.
- 할인권은 출발 도시로 돌아오는 마지막 이동에도 사용할 수 있으며, 반드시 사용할 필요는 없다.
모든 조건을 만족하는 최소 순회 비용을 구하여라. 순회가 불가능하다면 -1을 출력한다.
방문 제약 개수는 K개이고, 이를 N과 함께 입력으로 받는다.
*/

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll INF = (1LL << 62);

// dp[방문 집합][현재 도시][할인권 사용 여부]
ll dp[1 << 18][18][2];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    vector<vector<ll>> W(N, vector<ll>(N));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> W[i][j];
        }
    }

    // 각 도시의 선행 방문 조건
    vector<int> pre(N, 0);

    for (int i = 0; i < K; i++) {
        int A, B;
        cin >> A >> B;

        A--;
        B--;
//도시 번호는 1부터 시작하지만, 코드에서는 배열 인덱스와 비트마스크를 
//0부터 시작하도록 설계했기 때문에 A--; B--;
        pre[B] |= (1 << A);
    }

    int FULL = (1 << N) - 1;

    // DP 배열 초기화
    for (int mask = 0; mask <= FULL; mask++) {
        for (int u = 0; u < N; u++) {
            dp[mask][u][0] = INF;
            dp[mask][u][1] = INF;
        }
    }

    // 1번 도시에서 출발
    dp[1][0][0] = 0;

    for (int mask = 1; mask <= FULL; mask++) {

        // 출발 도시가 포함되지 않은 상태 제외
        if (!(mask & 1))
            continue;

        for (int u = 0; u < N; u++) {

            // 현재 도시가 방문 집합에 없다면 제외
            if (!(mask & (1 << u)))
                continue;

            // 도달할 수 없는 상태 제외
            if (dp[mask][u][0] == INF &&
                dp[mask][u][1] == INF)
                continue;

            for (int v = 1; v < N; v++) {

                // 이미 방문한 도시 제외
                if (mask & (1 << v))
                    continue;

                // 이동 가능한 도로가 없다면 제외
                if (W[u][v] == -1)
                    continue;

                // 선행 방문 조건을 충족하지 못하면 제외
                if ((mask & pre[v]) != pre[v])
                    continue;

                int newMask = mask | (1 << v);

                for (int used = 0; used < 2; used++) {

                    ll cur = dp[mask][u][used];

                    if (cur == INF)
                        continue;

                    // Case 1. 할인권 없이 이동
                    dp[newMask][v][used] = min(
                        dp[newMask][v][used],
                        cur + W[u][v]
                    );

                    // Case 2. 할인권을 사용하여 이동
                    if (used == 0) {
                        dp[newMask][v][1] = min(
                            dp[newMask][v][1],
                            cur + W[u][v] / 2
                        );
                    }
                }
            }
        }
    }

    ll ans = INF;

    // 모든 도시 방문 후 출발 도시로 복귀
    for (int u = 1; u < N; u++) {

        if (W[u][0] == -1)
            continue;

        // 할인권을 이미 사용한 경우
        if (dp[FULL][u][1] != INF) {
            ans = min(
                ans,
                dp[FULL][u][1] + W[u][0]
            );
        }

        // 할인권을 아직 사용하지 않은 경우
        if (dp[FULL][u][0] != INF) {

            // 할인권을 사용하지 않고 복귀
            ans = min(
                ans,
                dp[FULL][u][0] + W[u][0]
            );

            // 마지막 이동에서 할인권 사용
            ans = min(
                ans,
                dp[FULL][u][0] + W[u][0] / 2
            );
        }
    }

    if (ans == INF)
        cout << -1 << '\n';
    else
        cout << ans << '\n';

    return 0;
}
