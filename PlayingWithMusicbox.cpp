#include <bits/stdc++.h>
using namespace std;

int N, K;
string S;
vector<int> pi;

bool check(int limit) {
    int cnt = 1;
    int start = 0;
    int len = 1;

    pi[0] = 0;

    for (int i = 1; i < N; i++) {
//전체 문자열 S의 두 번째 문자부터 마지막 문자까지 하나씩 현재 구간에 추가하기 위한 반복문
//첫 번째 문자 A는 이미 현재 구간에 포함되어 있다. 따라서 B부터 추가하면 된다.
       int j = pi[len - 1];
//현재까지 만들어진 구간의 가장 긴 공통 접두사·접미사의 길이를 j에 저장하는 코드다.
    
 // KMP 실패 함수 계산
        while (j > 0 && S[i] != S[start + j]) {
            j = pi[j - 1];
        }//S[i]:새롭게 추가할 문자, S[start+j]:기존 공통 접두사의 바로 다음 문자
//새롭게 추가할 문자 S[i]가 기존 공통 접두사의 바로 다음 문자와 일치하지 않는지 검사한다
/*전체 문자열의 앞부분과 뒷부분이 이미 AABAA로 동일하다는 사실을 알고 있다. 
따라서 길이 5보다 짧은 공통 접두사·접미사를 찾기 위해 전체 문자열을 다시 조사할 필요가 없다.
*/
        if (S[i] == S[start + j]) {
            j++;
        }

        pi[len] = j;
        len++;

        // 현재 구간의 최소 반복 패턴 길이
        int period = len - j;

        // 허용된 패턴 길이를 초과하면 구간 분할
        if (period > limit) {
            cnt++;

            start = i;
            len = 1;
            pi[0] = 0;

            if (cnt > K)
                return false;
        }
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> K;
    cin >> S;

    pi.resize(N);

    int l = 1;
    int r = N;
//가능한 주기 길이를 나타내야하므로 1, N을 할당해야함.

    while (l < r) {
        int mid = l + (r - l) / 2;

        if (check(mid)) {
            r = mid;
        }
        else {
            l = mid + 1;
        }
    }

    cout << l << '\n';//cout<<r로 써도 정답

    return 0;
}