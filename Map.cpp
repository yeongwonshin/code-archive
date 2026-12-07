/*
[문제] 실시간 구간 관리 시스템

수직선 위에 처음에는 아무 구간도 존재하지 않는다.

Q개의 명령이 순서대로 주어진다.

1 L R : 구간 [L, R)을 추가한다.
2 L R : 구간 [L, R)을 삭제한다.

이미 존재하는 구간에 추가하는 경우,
겹치거나 서로 인접한 구간은 하나로 병합한다.

구간을 삭제하는 경우,
삭제 범위와 겹치는 부분만 제거한다.
이 과정에서 하나의 구간이 두 개로 분리될 수 있다.

각 명령을 수행할 때마다 다음 두 값을 출력하라.

1. 현재 모든 구간의 길이의 합
2. 현재 가장 긴 연속 구간의 길이

구간이 존재하지 않으면 두 값 모두 0을 출력한다.

[제약 조건]
1 <= Q <= 200,000
0 <= L < R <= 10^18

[입력 예시]
7
1 1 5
1 7 10
1 5 7
2 3 8
1 2 9
2 0 2
2 2 10

[출력 예시]
4 4
7 4
9 9
4 2
9 9
8 8
0 0

[예시 설명]

명령          현재 존재하는 구간
1 1 5         [1, 5)
1 7 10        [1, 5), [7, 10)
1 5 7         [1, 10)
2 3 8         [1, 3), [8, 10)
1 2 9         [1, 10)
2 0 2         [2, 10)
2 2 10        없음

[알고리즘]

map<long long, long long> intervals

    key   : 구간의 시작점
    value : 구간의 끝점

map은 key를 오름차순으로 정렬하여 관리한다.

lower_bound()를 이용하여 새로운 구간과
겹칠 가능성이 있는 구간을 탐색한다.

구간 추가:
    1. 왼쪽 구간과 겹치는지 확인한다.
    2. 오른쪽 구간들을 순차적으로 검사한다.
    3. 겹치거나 인접한 구간들을 제거한다.
    4. 하나로 병합하여 삽입한다.

구간 삭제:
    1. 삭제 범위와 겹치는 구간을 찾는다.
    2. 기존 구간을 제거한다.
    3. 삭제되지 않은 왼쪽 및 오른쪽 부분을 삽입한다.

가장 긴 구간을 효율적으로 관리하기 위해
multiset에 현재 존재하는 구간의 길이를 저장한다.

[시간복잡도]

구간 하나의 삽입 및 삭제: O(log Q)

하나의 명령에서 여러 구간이 삭제될 수 있지만,
각 명령은 최대 2개의 새로운 구간만 생성한다.

따라서 Q개 명령에서 생성 및 제거되는
구간의 총개수는 O(Q)이다.

전체 시간복잡도: O(Q log Q)
명령당 분할상환 시간복잡도: O(log Q)

[공간복잡도]
O(Q)
*/

#include <iostream>
#include <map>
#include <set>
#include <algorithm>
#include <iterator>
using namespace std;

using ll = long long;

// key: 시작점, value: 끝점
map<ll, ll> intervals;
//key기준으로 자동 오름차순 정렬

// 현재 존재하는 각 구간의 길이
multiset<ll> lengths;
//set과 다르게 중복 허용이고, 자동으로 오름차순으로 정렬된다.

// 모든 구간의 길이의 합
ll total = 0;


// 구간 하나를 자료구조에 삽입
void insertInterval(ll l, ll r) {
    if (l >= r) return;

    intervals[l] = r;
    lengths.insert(r - l);

    total += r - l;
}


// 구간 하나를 자료구조에서 제거
map<ll, ll>::iterator eraseInterval(
    map<ll, ll>::iterator it
) {
    ll len = it->second - it->first;

    total -= len;

    // 같은 길이의 구간이 여러 개 있을 수 있으므로
    // 해당 길이를 가진 원소 하나만 제거한다.
    lengths.erase(lengths.find(len));

    // 제거된 원소의 다음 iterator 반환
    return intervals.erase(it);
}


// 구간 추가 및 병합
void add(ll l, ll r) {
//새롭게 추가할 구간의 왼쪽에 존재하는 구간도 병합 대상인지 확인하는 코드
    // 시작점이 l 이상인 첫 번째 구간
    auto it = intervals.lower_bound(l);

    // 바로 이전 구간과 겹치거나 인접하는지 확인
    if (it != intervals.begin()) {
 //만약 it가 첫 번째 원소를 가리킨다면 그보다 앞에 원소가 존재하지 않으므로 prev(it)를 호출하면 안 된다.
        auto p = prev(it);

        if (p->second >= l) {
            it = p;
        }
    }

    // 겹치거나 인접한 구간을 모두 병합
    while (it != intervals.end() && it->first <= r) {

        l = min(l, it->first);
        r = max(r, it->second);

        it = eraseInterval(it);
    }

    // 최종 병합 구간 삽입
    insertInterval(l, r);
}


// 구간 삭제 및 분리
void remove(ll l, ll r) {

    auto it = intervals.lower_bound(l);

    // 왼쪽 구간이 삭제 범위와 겹치는지 확인
    if (it != intervals.begin()) {
        auto p = prev(it);

        if (p->second > l) {
            it = p;
        }
    }

    // 삭제 범위와 겹치는 구간을 처리
    while (it != intervals.end() && it->first < r) {

        ll a = it->first;
        ll b = it->second;

        // 기존 구간 제거
        it = eraseInterval(it);

        // 왼쪽에 남는 구간
        if (a < l) {
            insertInterval(a, l);
        }

        // 오른쪽에 남는 구간
        if (b > r) {
            insertInterval(r, b);

            // 이후 구간은 삭제 범위와 겹칠 수 없음
            break;
        }
    }
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> Q;

    while (Q--) {
        int type;
        ll L, R;

        cin >> type >> L >> R;

        if (type == 1) {
            add(L, R);
        }
        else {
            remove(L, R);
        }

        // multiset은 정렬되어 있으므로
        // rbegin()이 가장 큰 값을 가리킨다.
        ll longest = lengths.empty() ? 0 : *lengths.rbegin();

        cout << total << ' ' << longest << '\n';
    }

    return 0;
}