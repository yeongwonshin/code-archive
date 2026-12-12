/*
[문제] 사전순 K번째 유효 순열

1부터 N까지의 정수를 한 번씩 사용하여 순열을 만든다.

순열에는 두 종류의 제약 조건이 존재한다.

첫 번째는 선행 조건이다.

a b
a는 반드시 b보다 앞에 등장해야 한다.

두 번째는 인접 금지 조건이다.

a b
a와 b는 서로 바로 이웃할 수 없다.

모든 조건을 만족하는 순열의 개수와
사전순으로 K번째에 해당하는 순열을 구하라.

K번째 순열이 존재하지 않으면 -1을 출력한다.

[입력]
N M F K

이후 M개의 줄에는 선행 조건 a b가 주어진다.
이후 F개의 줄에는 인접 금지 조건 a b가 주어진다.

[제한 조건]
1 <= N <= 15
0 <= M, F <= 100
1 <= K <= 10^18
a와 b는 서로 다르다.

[예제 입력]
4 1 1 2
1 3
2 4

[예제 출력]
6
1 4 3 2

[시간복잡도]
O(N^2 * 2^N)

[공간복잡도]
O(N * 2^N)

[핵심]
mask : 현재까지 선택한 숫자의 집합
last : 가장 마지막에 선택한 숫자

현재 상태에서 만들 수 있는 유효 순열 개수를
메모이제이션을 통해 구한다.
*/

#include <bits/stdc++.h>
using namespace std;

int N, M, F;

long long K;

// prereq[i] : i보다 먼저 선택되어야 하는 숫자들의 집합
int prereq[15];

// forbidden[i][j] : i와 j가 이웃할 수 없는지 여부
bool forbidden[15][15];

int fullMask;

vector<long long> memo;

// mask와 last를 1차원 배열 인덱스로 변환
int getIndex(int mask, int last) {
    return mask * (N + 1) + last;
}

bool canSelect(int mask, int last, int x) {
    // 이미 선택한 숫자인가?
    if (mask & (1 << x))
        return false;

    // 선행 조건을 모두 만족하는가?
    if ((mask & prereq[x]) != prereq[x])
        return false;

    // 직전에 선택한 숫자와 이웃할 수 있는가?
    // last == N은 아직 아무것도 선택하지 않았음을 의미한다.
    if (last != N && forbidden[last][x])
        return false;

    return true;
}

// 현재 상태에서 생성할 수 있는 유효 순열의 개수
long long dfs(int mask, int last) {
    // 모든 숫자를 선택했다면 하나의 순열 완성
    if (mask == fullMask)
        return 1;

    long long& ret = memo[getIndex(mask, last)];

    if (ret != -1)
        return ret;

    ret = 0;

    for (int x = 0; x < N; x++) {
        if (!canSelect(mask, last, x))
            continue;

        int nextMask = mask | (1 << x);

        ret += dfs(nextMask, x);
    }

    return ret;
}

// 사전순 K번째 순열 생성
void construct(long long k) {
    int mask = 0;
    int last = N;

    vector<int> result;

    while (mask != fullMask) {

        // 사전순으로 작은 숫자부터 선택
        for (int x = 0; x < N; x++) {
            if (!canSelect(mask, last, x))
                continue;

            int nextMask = mask | (1 << x);

            // 현재 숫자를 선택했을 때 만들어지는
            // 모든 유효 순열의 개수
            long long cnt = dfs(nextMask, x);

            if (k > cnt) {
                // 원하는 순열이 현재 후보에 존재하지 않는다.
                // 따라서 해당 후보에 속한 순열 전체를 건너뛴다.
                k -= cnt;
            }
            else {
                // 원하는 순열이 현재 후보에 존재한다.
                result.push_back(x + 1);

                mask = nextMask;
                last = x;

                break;
            }
        }
    }

    for (int x : result)
        cout << x << ' ';

    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M >> F >> K;

    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;

        a--;
        b--;

        // b를 선택하기 전에 a가 선택되어야 한다.
        prereq[b] |= 1 << a;
    }

    for (int i = 0; i < F; i++) {
        int a, b;
        cin >> a >> b;

        a--;
        b--;

        forbidden[a][b] = true;
        forbidden[b][a] = true;
    }

    fullMask = (1 << N) - 1;

    memo.assign((1 << N) * (N + 1), -1);

    long long total = dfs(0, N);

    cout << total << '\n';

    if (K > total) {
        cout << -1 << '\n';
    }
    else {
        construct(K);
    }

    return 0;
}