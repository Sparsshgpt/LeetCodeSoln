class Solution {
    int cache[41][41][2001];

    bool transition(int idxA, int idxB, int gap, string& strA, string& strB) {
        // 1. Expand up to 3 consecutive digits in strA
        if (idxA < strA.size() && isdigit(strA[idxA])) {
            int val = 0;
            for (int k = idxA; k < strA.size() && k < idxA + 3 && isdigit(strA[k]); ++k) {
                val = val * 10 + (strA[k] - '0');
                if (dfs(k + 1, idxB, gap + val, strA, strB)) return true;
            }
            return false;
        }

        // 2. Expand up to 3 consecutive digits in strB
        if (idxB < strB.size() && isdigit(strB[idxB])) {
            int val = 0;
            for (int k = idxB; k < strB.size() && k < idxB + 3 && isdigit(strB[k]); ++k) {
                val = val * 10 + (strB[k] - '0');
                if (dfs(idxA, k + 1, gap - val, strA, strB)) return true;
            }
            return false;
        }

        // 3. Consume pending wildcard characters
        if (gap > 0 && idxB < strB.size()) {
            return dfs(idxA, idxB + 1, gap - 1, strA, strB);
        }
        if (gap < 0 && idxA < strA.size()) {
            return dfs(idxA + 1, idxB, gap + 1, strA, strB);
        }

        // 4. Exact letter match when gap == 0
        if (gap == 0 && idxA < strA.size() && idxB < strB.size() && strA[idxA] == strB[idxB]) {
            return dfs(idxA + 1, idxB + 1, 0, strA, strB);
        }

        return false;
    }

public:
    bool dfs(int idxA, int idxB, int gap, string& strA, string& strB) {
        if (idxA == strA.size() && idxB == strB.size()) return gap == 0;
        if (cache[idxA][idxB][gap + 1000] != -1) return cache[idxA][idxB][gap + 1000];
        
        return cache[idxA][idxB][gap + 1000] = transition(idxA, idxB, gap, strA, strB);
    }

    bool possiblyEquals(string s1, string s2) {
        memset(cache, -1, sizeof(cache));
        return dfs(0, 0, 0, s1, s2);
    }
};