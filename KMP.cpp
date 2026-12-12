/*
[문제]
문자열 S와 패턴 P, 정수 K가 주어진다.
P가 정확히 K번 등장하는 S의 연속 부분 문자열의 개수를 구하라.
패턴의 등장 위치가 서로 겹치는 경우도 허용한다.
내용이 같더라도 시작 또는 끝 위치가 다르면 별도로 센다.

입력: S, P, K
출력: 조건을 만족하는 부분 문자열의 개수

1 <= |S|, |P| <= 1,000,000
1 <= K <= 1,000,000

시간복잡도: O(|S| + |P|)
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

//j는 현재까지 일치하는 접두사와 접미사의 길이이자, 다음에 비교할 접두사 문자의 인덱스
vector<int> getPi(const string& p) {
    int m = p.size();
    vector<int> pi(m, 0);

    for (int i = 1, j = 0; i < m; i++) {
        while (j > 0 && p[i] != p[j])
            j = pi[j - 1];

        if (p[i] == p[j])
            pi[i] = ++j;
    }

    return pi;

}
/*실제 문자 비교는 본문 문자열 s와 패턴 문자열 p 사이에서 이루어지고, 
패턴의 pi 배열은 비교에 실패했을 때만 비교 위치를 조정하는 데 사용된다.
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, p;
    int k;
    cin >> s >> p >> k;

    int n = s.size();
    int m = p.size();

    vector<int> pi = getPi(p);
    vector<int> pos;

    // KMP 문자열 탐색(j: 현재까지 일치한 문자의 개수이자 담 비교에 사용할 패턴 문자)
    for (int i = 0, j = 0; i < n; i++) {
        while (j > 0 && s[i] != p[j])
            j = pi[j - 1];

        if (s[i] == p[j]) {
            if (j == m - 1) {
                pos.push_back(i - m + 1);//패턴이 시작한 문자의 인덱스를 push
                j = pi[j];
            }
            else {
                j++;
            }
        }
    }

    int cnt = pos.size();
    long long ans = 0;

    for (int i = 0; i + k <= cnt; i++) {
        int last = i + k - 1;

        int prev = (i == 0 ? -1 : pos[i - 1]);
//포함하려는 첫 번째 패턴보다 앞에 있는 패턴의 시작 위치를 구함.
        int next = (last == cnt - 1
                    ? n - m + 1
                    : pos[last + 1]);

        long long left = pos[i] - prev;
        long long right = next - pos[last];

        ans += left * right;
    }

    cout << ans << '\n';

    return 0;
}