class Solution {
  public:
    string profession(int level, int pos) {
        return __builtin_parity(pos - 1) ? "Doctor" : "Engineer";
    }
};