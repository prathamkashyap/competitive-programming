import java.io.*;
import java.util.*;

public class Main {

    static void solve(FastScanner fs) {
        int n = fs.nextInt();

        long sum = 0;

        for (int i = 0; i < n; i++) {
            long x = fs.nextLong();

            if (x > 0)
                sum += x;
        }

        if (sum > 0 && (sum & (sum - 1)) == 0)
            System.out.println("Yes");
        else
            System.out.println("No");
    }

    public static void main(String[] args) {
        FastScanner fs = new FastScanner(System.in);

        int t = fs.nextInt();

        while (t-- > 0)
            solve(fs);
    }

    static class FastScanner {
        private final InputStream in;
        private final byte[] buffer = new byte[1 << 16];
        private int ptr = 0, len = 0;

        FastScanner(InputStream in) {
            this.in = in;
        }

        private int read() throws IOException {
            if (ptr >= len) {
                len = in.read(buffer);
                ptr = 0;

                if (len <= 0)
                    return -1;
            }

            return buffer[ptr++];
        }

        long nextLong() {
            try {
                int c;

                do {
                    c = read();
                } while (c <= ' ');

                boolean neg = false;

                if (c == '-') {
                    neg = true;
                    c = read();
                }

                long x = 0;

                while (c > ' ') {
                    x = x * 10 + (c - '0');
                    c = read();
                }

                return neg ? -x : x;
            } catch (IOException e) {
                throw new RuntimeException(e);
            }
        }

        int nextInt() {
            return (int) nextLong();
        }
    }
}