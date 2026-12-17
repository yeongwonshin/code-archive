/*문제 요약

정수 배열 A[0], A[1], ..., A[N-1]가 주어진다.
각 숫자 앞에 + 또는 -를 하나씩 붙여서 전체 합이 목표값 K가 되도록 만드는 문제이다.

즉, 다음과 같은 식을 만들어야 한다.

±A[0] ± A[1] ± A[2] ... ± A[N-1] = K

가능한 식이 있으면 그 식을 출력하고, 불가능하면

There is no solution.

을 출력한다.

N이 최대 35 정도로 크기 때문에 모든 경우의 수 2^N을 직접 확인하면 너무 오래 걸린다.

예제 입력 / 출력 1개
입력
1
3
1 2 3
0
출력
-(1)-(2)+(3)=0

설명:

-1 -2 +3 = 0

이므로 목표값 0을 만들 수 있다.
*/


#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

struct Node {
    ll sum;
    unsigned int mask;
};

int N, n1, n2;
ll K;
ll A[35];

vector<Node> right;

unsigned int answerLeft;
unsigned int answerRight;

// 오른쪽 부분의 모든 부호 조합 생성
void dfsRight(int i, ll sum, unsigned int mask) {
    if (i == n2) {
        right.push_back({sum, mask});
        return;
    }

    // - 부호 선택
    dfsRight(i + 1, sum - A[n1 + i], mask);

    // + 부호 선택
    dfsRight(i + 1, sum + A[n1 + i], mask | (1u << i));
}

// 왼쪽 부분의 부호 조합 생성 및 정답 탐색
bool dfsLeft(int i, ll sum, unsigned int mask) {
    if (i == n1) {
        ll need = K - sum;

        auto it = lower_bound(
            right.begin(),
            right.end(),
            need,
            [](const Node& node, ll value) {
                return node.sum < value;
            }
        );

        if (it != right.end() && it->sum == need) {
            answerLeft = mask;
            answerRight = it->mask;

            return true;
        }

        return false;
    }

    // - 부호 선택
    if (dfsLeft(i + 1, sum - A[i], mask)) {
        return true;
    }

    // + 부호 선택
    if (dfsLeft(i + 1, sum + A[i], mask | (1u << i))) {
        return true;
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        cin >> N;

        for (int i = 0; i < N; i++) {
            cin >> A[i];
        }

        cin >> K;

        n1 = N / 2;
        n2 = N - n1;

        right.clear();
        right.reserve(1u << n2);

        // 오른쪽 부호 조합 생성
        dfsRight(0, 0, 0);

        // 오른쪽 합을 기준으로 오름차순 정렬
        sort(right.begin(), right.end(),
            [](const Node& a, const Node& b) {
                return a.sum < b.sum;
            }
        );

        // 왼쪽 부호 조합 생성 및 정답 탐색
        bool found = dfsLeft(0, 0, 0);

        if (!found) {
            cout << "There is no solution.\n";
        }
        else {
            for (int i = 0; i < n1; i++) {
                if (answerLeft & (1u << i)) {
                    cout << "+(" << A[i] << ")";
                }
                else {
                    cout << "-(" << A[i] << ")";
                }
            }

            for (int i = 0; i < n2; i++) {
                if (answerRight & (1u << i)) {
                    cout << "+(" << A[n1 + i] << ")";
                }
                else {
                    cout << "-(" << A[n1 + i] << ")";
                }
            }

            cout << "=" << K << '\n';
        }
    }

    return 0;
}