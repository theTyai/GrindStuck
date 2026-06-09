class Solution {
public:
    string generateString(string str1, string str2) {
        int n = str1.size();
        int m = str2.size();
        int L = n + m - 1;

        string word(L, '?');
        vector<int> fixed(L, 0);

        // Apply all T constraints
        for (int i = 0; i < n; i++) {
            if (str1[i] == 'T') {
                for (int j = 0; j < m; j++) {
                    int pos = i + j;

                    if (word[pos] == '?') {
                        word[pos] = str2[j];
                    } else if (word[pos] != str2[j]) {
                        return "";
                    }

                    fixed[pos] = 1;
                }
            }
        }

        // Fill remaining with 'a'
        for (int i = 0; i < L; i++) {
            if (word[i] == '?') word[i] = 'a';
        }

        // Process F constraints
        for (int i = 0; i < n; i++) {
            if (str1[i] != 'F') continue;

            bool equal = true;

            for (int j = 0; j < m; j++) {
                if (word[i + j] != str2[j]) {
                    equal = false;
                    break;
                }
            }

            if (!equal) continue;

            int changePos = -1;

            // choose rightmost non-fixed position
            for (int j = m - 1; j >= 0; j--) {
                int pos = i + j;

                if (!fixed[pos]) {
                    changePos = pos;
                    break;
                }
            }

            if (changePos == -1) return "";

            word[changePos] = (word[changePos] == 'a') ? 'b' : 'a';
        }

        // Final verification
        for (int i = 0; i < n; i++) {
            bool equal = true;

            for (int j = 0; j < m; j++) {
                if (word[i + j] != str2[j]) {
                    equal = false;
                    break;
                }
            }

            if (str1[i] == 'T' && !equal) return "";
            if (str1[i] == 'F' && equal) return "";
        }

        return word;
    }
};
