class Solution {
public:
    int flipLights(int n, int presses) {
        n = min(n, 6);

        unordered_set<int> states;
        states.insert((1 << n) - 1);

        for (int p = 0; p < presses; p++) {
            unordered_set<int> nextStates;

            for (int mask : states) {
                nextStates.insert(mask ^ ((1 << n) - 1));

                int even = 0, odd = 0, three = 0;

                for (int i = 0; i < n; i++) {
                    if ((i + 1) % 2 == 0)
                        even |= (1 << i);
                    else
                        odd |= (1 << i);

                    if (i % 3 == 0)
                        three |= (1 << i);
                }

                nextStates.insert(mask ^ even);
                nextStates.insert(mask ^ odd);
                nextStates.insert(mask ^ three);
            }

            states = nextStates;
        }

        return states.size();
    }
};
