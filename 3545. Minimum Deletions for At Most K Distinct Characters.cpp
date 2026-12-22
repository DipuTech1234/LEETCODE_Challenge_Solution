class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26, 0);

        for (char c : s) {
            freq[c - 'a']++;
        }

        sort(freq.begin(), freq.end(), greater<int>());

        int deletions = 0;

        for (int i = k; i < 26; i++) {
            deletions += freq[i];
        }

        return deletions;
    }
};
