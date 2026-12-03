/*1. 문제
1번부터 N번까지 번호가 매겨진 N개의 국가가 있다.

한 학생이 1번 국가에서 출발하여 모든 국가를 정확히 한 번씩 방문한 뒤, 다시 1번 국가로 돌아오는 여행을 계획하고 있다.

국가 사이를 이동할 때는 다음 두 가지 요소가 존재한다.
- T[i][j]: i번 국가에서 j번 국가까지 이동하는 데 필요한 시간
- C[i][j]: i번 국가에서 j번 국가까지 이동하는 데 필요한 비용
이동 시간과 이동 비용은 모두 비대칭적일 수 있다.

또한 각 국가에는 출입국 심사가 가능한 시간 구간 [L, R]가 존재한다.

학생이 L보다 일찍 도착한다면 L까지 대기해야 한다. R보다 늦게 도착한다면 해당 국가는 방문할 수 없다.

대기하는 동안에는 추가 비용이 발생하지 않으며, 출입국 심사 자체에 걸리는 시간은 0이라고 가정한다.

학생은 시각 0에 1번 국가에서 출발하며, 모든 국가를 방문한 뒤 시각 H 이내에 1번 국가로 돌아와야 한다.

모든 조건을 만족하는 최소 여행 비용을 구하시오. 여행이 불가능하다면 -1을 출력한다.
2. 입력
첫 번째 줄에 국가의 개수 N과 여행 제한 시간 H가 주어진다.

이후 N개의 줄에 이동 시간 행렬 T가 주어진다.

이후 N개의 줄에 이동 비용 행렬 C가 주어진다.

이후 N-1개의 줄에 2번 국가부터 N번 국가까지의 방문 가능 시간 L_i, R_i가 주어진다.
*/

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

long long travelling(
    int N, int H,
    const vector<vector<int>>& time_graph,
    const vector<vector<int>>& cost_graph,
    const vector<int>& L,
    const vector<int>& R
) {
    const long long INF = 1LL << 60;
    int FULL = (1 << N) - 1;

    // dp[방문 집합][현재 국가][현재 시각]
    vector<vector<vector<long long>>> dp(
        1 << N,
        vector<vector<long long>>(
            N, vector<long long>(H + 1, INF)
        )
    );

    dp[1][0][0] = 0;

    for (int mask = 1; mask <= FULL; mask++) {
        for (int i = 0; i < N; i++) {
            for (int t = 0; t <= H; t++) {

                if (dp[mask][i][t] == INF)
                    continue;

                for (int j = 0; j < N; j++) {

                    // 이미 방문한 국가 제외
                    if (mask & (1 << j))
                        continue;

                    // 다음 국가에 도착하는 시각
                    int arrival = t + time_graph[i][j];

                    // 출입국 심사 시작 전이면 대기
                    int nextTime = max(arrival, L[j]);

                    // 방문 가능 시간 및 전체 시간 검사
                    if (nextTime > R[j] || nextTime > H)
                        continue;

                    // 방문 집합 갱신
                    int nextMask = mask | (1 << j);

                    // 최소 비용 갱신
                    dp[nextMask][j][nextTime] = min(
                        dp[nextMask][j][nextTime],
                        dp[mask][i][t] + cost_graph[i][j]
                    );
                }
            }
        }
    }

    long long answer = INF;

    // 모든 국가 방문 후 출발 국가로 복귀
    for (int i = 0; i < N; i++) {
        for (int t = 0; t <= H; t++) {

            if (dp[FULL][i][t] == INF)
                continue;

            int returnTime = t + time_graph[i][0];
//1번 국가는 처음부터 시각 0에 출발하는 국가이면서, 마지막에 돌아와야 하는 국가이기 때문에 별도의 시간 구간을 입력받지 않도록 설계한 거야.
            if (returnTime > H)
                continue;

            answer = min(
                answer,
                dp[FULL][i][t] + cost_graph[i][0]
            );
        }
    }

    if (answer == INF)
        return -1;

    return answer;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, H;
    cin >> N >> H;

    vector<vector<int>> time_graph(
        N, vector<int>(N)
    );

    vector<vector<int>> cost_graph(
        N, vector<int>(N)
    );

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> time_graph[i][j];
        }
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> cost_graph[i][j];
        }
    }

    vector<int> L(N, 0);
    vector<int> R(N, H);

    for (int i = 1; i < N; i++) {
        cin >> L[i] >> R[i];
    }

    long long ans = travelling(
        N, H, time_graph, cost_graph, L, R
    );

    cout << ans << '\n';

    return 0;
}
