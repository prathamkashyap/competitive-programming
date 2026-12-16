import java.io.*;
import java.util.*;

class TestClass {

    static class FastScanner {
        BufferedReader br = new BufferedReader(
            new InputStreamReader(System.in)
        );
        StringTokenizer st;

        String next() throws IOException {
            while (st == null || !st.hasMoreTokens()) {
                String s = br.readLine();
                if (s == null)
                    return null;
                st = new StringTokenizer(s);
            }
            return st.nextToken();
        }
    }

    static void solve(int[] arr) throws Exception {
        int ans = 0;

        for (int i = 0; i < 10; i++) {
            for (int j = i + 1; j < 10; j++) {
                ans += arr[i] / arr[j];
            }
        }

        throw new MyException(ans);
    }

    public static void main(String[] args) {
        FastScanner in = new FastScanner();

        try {
            int n = Integer.parseInt(in.next());
            int[] arr = new int[Math.min(n, 10)];

            for (int i = 0; i < 10; i++) {
                arr[i] = Integer.parseInt(in.next());
            }

            String s = in.next();
            System.out.println(s.charAt(10));

            solve(arr);

        } catch (ArrayIndexOutOfBoundsException e) {
            System.out.println("Array index is invalid");

        } catch (NumberFormatException e) {
            System.out.println("Format mismatch");

        } catch (StringIndexOutOfBoundsException e) {
            System.out.println("Index is invalid");

        } catch (ArithmeticException e) {
            System.out.println("Invalid division");

        } catch (MyException e) {
            System.out.println(e);

        } catch (Exception e) {
            System.out.println("Exception encountered");

        } finally {
            System.out.println("Exception Handling Completed");
        }
    }
}

class MyException extends Exception {
    private final int detail;

    MyException(int a) {
        detail = a;
    }

    @Override
    public String toString() {
        return "MyException[" + detail + "]";
    }
}