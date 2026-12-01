
/*1. 문제: 고급 회의실 배정
예상 난이도골드 상위권 (자체 추정)
시간 제한 2초 · 메모리 제한 128MB
문제
준규는 하나의 회의실을 관리하고 있다. 회의실을 사용하려는 N개의 회의가 있으며, 각 회의에는 다음 네 가지 정보가 주어진다.
- \(s_i\): 회의 시작 시간
- \(e_i\): 회의 종료 시간
- \(r_i\): 회의 종료 이후 회의실을 정리하는 데 필요한 시간
- \(p_i\): 해당 회의를 진행했을 때 얻는 이익
회의실 정리가 끝나기 전에는 다음 회의를 시작할 수 없다.

준규는 전체 N개의 회의 중 정확히 K개의 회의를 선택해야 한다.

시간이 겹치지 않도록 회의를 배정하면서 얻을 수 있는 최대 이익을 구하시오.

정확히 K개의 회의를 선택하는 것이 불가능하다면 -1을 출력한다.
입력
첫째 줄에 회의의 개수 N과 반드시 선택해야 하는 회의의 개수 K가 주어진다.

이후 N개의 줄에 각 회의의 시작 시간, 종료 시간, 정리 시간, 이익을 나타내는 네 정수가 주어진다.


출력
정확히 K개의 회의를 선택했을 때 얻을 수 있는 최대 이익을 출력한다. 불가능하다면 -1을 출력한다.
예제 입력
8 3
5 7 2 60
1 3 1 20
9 11 0 100
4 6 1 40
1 9 3 300
8 10 0 80
2 5 0 65
7 8 0 45


예제 출력
225
*/
#include <bits/stdc++.h>
using namespace std;

struct Meeting {
    long long s, e, r, p;
    long long ready;
};//ready=e+r

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    vector<Meeting> A(N);

    // 1. 회의 정보 입력
    for (int i = 0; i < N; i++) {
        cin >> A[i].s >> A[i].e
            >> A[i].r >> A[i].p;

        A[i].ready = A[i].e + A[i].r;
    }

    // 2. 정리 완료 시간 기준 오름차순 정렬
    sort(A.begin(), A.end(),
        [](const Meeting& a, const Meeting& b) {
            return a.ready < b.ready;
        }
    );

    // 3. 이분 탐색을 위한 배열 생성
    vector<long long> ends(N);

    for (int i = 0; i < N; i++) {
        ends[i] = A[i].ready;
    }

    // 4. 불가능한 상태를 나타내는 값
    const long long NEG = -(1LL << 60);

    // 5. 2차원 DP 배열 생성
    vector<vector<long long>> dp(
        N + 1, vector<long long>(K + 1, NEG)
    );//dp[i][k]:처음 i개의 회의 중 정확히 k개를 선택했을 때 얻을 수 있는 최대 이익

    // 회의를 0개 선택했을 때 이익은 0
    for (int i = 0; i <= N; i++) {
        dp[i][0] = 0;
    }

    // 6. DP 계산
    for (int i = 1; i <= N; i++) {

        int j = upper_bound(
            ends.begin(),
            ends.begin() + i - 1,
            A[i - 1].s
        ) - ends.begin();

        for (int k = 1; k <= min(i, K); k++) {

            // 현재 회의를 선택하지 않는 경우
            dp[i][k] = dp[i - 1][k];

            // 현재 회의를 선택하는 경우
            if (dp[j][k - 1] != NEG) {
                dp[i][k] = max(
                    dp[i][k],
                    dp[j][k - 1] + A[i - 1].p
                );
            }
        }
    }

    // 7. 정답 출력
    if (dp[N][K] == NEG)
        cout << -1 << '\n';
    else
        cout << dp[N][K] << '\n';

    return 0;
}
