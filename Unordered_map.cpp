/*
[문제] 복합 조건을 만족하는 연속 부분 배열의 개수

길이가 N인 두 배열 A, B가 주어진다.
A는 음수를 포함하는 정수 배열이고,
B는 음이 아닌 정수 배열이다.

다음 세 조건을 모두 만족하는 구간 [l, r]의 개수를 구하라.

조건 1. A[l] + A[l+1] + ... + A[r] = K
조건 2. B[l] ^ B[l+1] ^ ... ^ B[r] = X
조건 3. L <= r-l+1 <= R

^는 비트 XOR 연산을 의미한다.

[입력]
첫째 줄: N K X L R
둘째 줄: 배열 A의 N개 원소
셋째 줄: 배열 B의 N개 원소

[제약 조건]
1 <= N <= 200,000
-10^9 <= A[i] <= 10^9
0 <= B[i], X <= 10^9
-2*10^14 <= K <= 2*10^14
1 <= L <= R <= N

[입력 예시]
5 3 3 1 3
1 2 -1 2 1
1 2 3 1 2

[출력 예시]
2

[예시 설명]
구간 [1, 2]:
    Sum = 1 + 2 = 3
    XOR = 1 ^ 2 = 3

구간 [4, 5]:
    Sum = 2 + 1 = 3
    XOR = 1 ^ 2 = 3

두 구간 모두 조건을 만족한다.

[알고리즘]

S[i] = A[1]부터 A[i]까지의 누적합
P[i] = B[1]부터 B[i]까지의 누적 XOR

구간 [l, r]에 대해

    S[r] - S[l-1] = K
    P[r] ^ P[l-1] = X

이를 변형하면

    S[l-1] = S[r] - K
    P[l-1] = P[r] ^ X

따라서 다음 쌍을 갖는 이전 누적값을 찾으면 된다.

    (S[r] - K, P[r] ^ X)

단, 구간 길이에 제한이 있으므로

    L <= r-l+1 <= R

    r-R <= l-1 <= r-L

즉, 현재 r에 대해 유효한 누적값만
unordered_map에 저장하고 관리한다.

[시간복잡도]
평균 O(N)
해시 충돌이 극단적으로 발생하면 최악 O(N^2)

[공간복잡도]
O(N)
*/

#include <iostream>
#include <vector>
#include <unordered_map>
#include <utility>
#include <functional>
using namespace std;

// pair를 unordered_map의 key로 사용하기 위한 해시 함수
struct PairHash {
    size_t operator()(const pair<long long, int>& p) const {
        return hash<long long>{}(p.first)
             ^ (hash<int>{}(p.second) << 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, X, L, R;
    long long K;

    cin >> N >> K >> X >> L >> R;

    vector<long long> S(N + 1, 0);
    vector<int> P(N + 1, 0);

    // Prefix Sum 계산
    for (int i = 1; i <= N; i++) {
        long long x;
        cin >> x;

        S[i] = S[i - 1] + x;
    }

    // Prefix XOR 계산
    for (int i = 1; i <= N; i++) {
        int x;
        cin >> x;

        P[i] = P[i - 1] ^ x;
    }

    // key: (누적합, 누적 XOR)
    // value: 해당 쌍의 등장 횟수
    unordered_map<pair<long long, int>, int, PairHash> freq;

    freq.max_load_factor(0.7f);
    freq.reserve(N + 1);

    long long ans = 0;

    for (int r = 1; r <= N; r++) {

        // 최소 길이 L을 만족하기 시작하는 누적값 추가
        int in = r - L;

        if (in >= 0) {
            freq[{S[in], P[in]}]++;
        }

        // 최대 길이 R을 초과하는 누적값 제거
        int out = r - R - 1;

        if (out >= 0) {
            auto it = freq.find({S[out], P[out]});

            if (it != freq.end()) {
                it->second--;

                if (it->second == 0) {
                    freq.erase(it);
                }
            }
        }

        // 현재 r에서 세 조건을 모두 만족하는 누적값
        pair<long long, int> target = {
            S[r] - K,
            P[r] ^ X
        };

        auto it = freq.find(target);

        if (it != freq.end()) {
            ans += it->second;
        }
    }

    cout << ans << '\n';

    return 0;
}
/*#include <iostream>
#include <vector>
#include <map>
#include <utility>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, X, L, R;
    long long K;

    cin >> N >> K >> X >> L >> R;

    vector<long long> S(N + 1, 0);
    vector<int> P(N + 1, 0);

    // Prefix Sum
    for (int i = 1; i <= N; i++) {
        long long x;
        cin >> x;

        S[i] = S[i - 1] + x;
    }

    // Prefix XOR
    for (int i = 1; i <= N; i++) {
        int x;
        cin >> x;

        P[i] = P[i - 1] ^ x;
    }

    map<pair<long long, int>, int> freq;

    long long ans = 0;

    for (int r = 1; r <= N; r++) {

        int in = r - L;

        if (in >= 0) {
            freq[{S[in], P[in]}]++;
        }

        int out = r - R - 1;

        if (out >= 0) {
            auto it = freq.find({S[out], P[out]});

            if (it != freq.end()) {
                it->second--;

                if (it->second == 0) {
                    freq.erase(it);
                }
            }
        }

        pair<long long, int> target = {
            S[r] - K,
            P[r] ^ X
        };

        auto it = freq.find(target);

        if (it != freq.end()) {
            ans += it->second;
        }
    }

    cout << ans << '\n';

    return 0;
}
*/