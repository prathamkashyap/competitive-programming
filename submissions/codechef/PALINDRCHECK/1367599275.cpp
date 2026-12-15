string reverseWords(string s) {
    int n = s.size();

    reverse(s.begin(), s.end());

    int i = 0;
    for (int j = 0; j <= n; j++) {
        if (j == n || s[j] == ' ') {
            reverse(s.begin() + i, s.begin() + j);
            i = j + 1;
        }
    }

    int idx = 0;
    i = 0;
    while (i < n) {
        while (i < n && s[i] == ' ') i++;         
        if (i >= n) break;

        while (i < n && s[i] != ' ')
            s[idx++] = s[i++];                    

        s[idx++] = ' ';                           
    }

    if (idx > 0) idx--;                           
    s.resize(idx);

    return s;
}

