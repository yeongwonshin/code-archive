/*
문제: 조말어대사전 2 — 다중 분할

준규는 기존의 조말어대사전을 확장하여 새로운 사전을
만들려고 한다.

준규에게는 N개의 기초 어휘가 주어진다.
기초 어휘 목록에는 중복된 단어가 존재할 수 있다.

문자열 W를 두 개의 비어 있지 않은 문자열 P, S로
분할했을 때, 다음 조건을 모두 만족하면 이를
유효한 분할(Valid Split)이라고 한다.

1. W = P + S이다.
2. P는 적어도 하나의 기초 어휘의 Prefix 또는 전체 문자열이다.
3. S는 적어도 하나의 기초 어휘의 Suffix 또는 전체 문자열이다.

동일한 문자열이라도 분할 위치가 다르면 서로 다른
유효한 분할로 인정한다.

단, 동일한 분할 위치에서 여러 기초 어휘를 사용할 수
있더라도 하나의 분할로만 인정한다.

준규는 유효한 분할이 K개 이상 존재하는 서로 다른
단어의 개수를 구하려고 한다.

기초 어휘 자체라도 유효한 분할이 K개 미만이면
정답에 포함하지 않는다.


[입력]

첫째 줄에 기초 어휘의 개수 N과 최소 유효 분할 개수 K가 주어진다.

이후 N개의 줄에 각각 기초 어휘가 주어진다.

1 <= N <= 10000
1 <= K <= 40

기초 어휘의 길이는 1 이상 40 이하이다.
모든 기초 어휘는 소문자 알파벳으로 이루어진다.
중복된 기초 어휘가 주어질 수 있다.


[출력]

유효한 분할이 K개 이상 존재하는 서로 다른 단어의
개수를 출력한다.


[예제 입력 1]

3 2
abc
def
abef

[예제 출력 1]

3

[예제 설명]

abc  : a + bc, ab + c
def  : d + ef, de + f
abef : a + bef, ab + ef, abe + f

위 세 단어는 유효한 분할이 2개 이상 존재한다.


[예제 입력 2]

3 3
aaaa
a
aaaa

[예제 출력 2]

3

[예제 설명]

aa       : 1가지 분할
aaa      : 2가지 분할
aaaa     : 3가지 분할
aaaaa    : 4가지 분할
aaaaaa   : 3가지 분할
aaaaaaa  : 2가지 분할
aaaaaaaa : 1가지 분할


[예제 입력 3]

3 4
abc
def
abef

[예제 출력 3]

0
*/

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Trie {
    vector<array<int, 26>> node;

    Trie(int capacity) {
        node.reserve(capacity);
        node.push_back({});
    }

    // 다음 노드로 이동하고 신규 노드인지 반환
    bool extend(int& cur, char ch) {
        int c = ch - 'a';

        bool created = (node[cur][c] == 0);

        if (created) {
            node[cur][c] = node.size();
            node.push_back({});
        }

        cur = node[cur][c];//cur을 다음 노드로 이동

        return created;//새로운 노드가 생성되었는지 체크
    }//바로 위의 cur갱신을 반영하기 전의 created값이다

    void clear() {
        node.clear();
        node.push_back({});
    }
};

// 공통 문자열의 길이가 d인 분할 위치 쌍의 개수
ll countPairs(const vector<string>& words,
              int d, int totalLength) {

    Trie trie(totalLength + 1);

    unordered_map<string, int> freq;

    freq.reserve(totalLength);

    // 1. Prefix Trie 생성
    for (const string& s : words) {

        int cur = 0;

        for (int i = 0; i < (int)s.size(); i++) {

            // 새로운 Prefix이며 길이가 d보다 큰 경우
            if (trie.extend(cur, s[i]) && i + 1 > d) {
//extend()를 사용하는 이유는 Trie에 새로운 Prefix를 삽입하는 동시에, 이미 집계한 Prefix인지 확인하기 위해서
//i+1: prefix길이. 중복 문자열 제하더라도 prefix에 최소 한 글자는 남아야하니까 i+1>d 
                // Prefix의 마지막 d개 문자
                string t = s.substr(i + 1 - d, d);
//substr(시작 인덱스, 추출 문자 개수)
                freq[t]++;
            }
        }
    }

    // 2. Trie 초기화
    trie.clear();

    ll result = 0;

    // 3. Suffix Trie 생성
    for (const string& s : words) {

        int cur = 0;
        int len = s.size();

        // 문자열을 뒤에서부터 탐색
        for (int i = len - 1; i >= 0; i--) {

            // 새로운 Suffix이며 길이가 d보다 큰 경우
            if (trie.extend(cur, s[i]) && len - i > d) {

                // Suffix의 첫 d개 문자
                string t = s.substr(i, d);

                auto it = freq.find(t);

                if (it != freq.end())
    //find()는 해당 키를 찾지 못하면 freq.end()를 반환한다. 
    //따라서 키가 존재할 때만 it->second에 접근해야 한다.     
                    result += it->second;
            }
        }
    }

    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<string> words(n);

    int totalLength = 0;

    for (string& s : words) {
        cin >> s;
        totalLength += s.size();
    }

    ll ans = countPairs(words, k - 1, totalLength)
           - countPairs(words, k, totalLength);
/*왜 int d자리에 k-1를 넣나?: 유효 분할이 K개 이상 존재하려면 K-1칸 떨어진 
 유효한 분할 위치 쌍이 존재해야하니까.
 k-1을 전달하면 유효한 분할이 K개 이상 존재하는 단어를 찾을 수 있지만, 유효한 분할이 K개보다 많은 단어는 여러 번 집계된다.
따라서 k도 전달하여 이렇게 초과 집계된 횟수를 구한 뒤 차감하는 것이다.
*/
    cout << ans << '\n';

    return 0;
}