import java.io.*;
import java.util.*;

public class Solution {

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int q = sc.nextInt();
        while(q-- != 0){
            int a = sc.nextInt();
            int b = sc.nextInt();
            int n = sc.nextInt();
            
            int start = a + b;
            for(int i=1; i<=n; i++){
                System.out.print(start + " ");
                start += Math.pow(2,i)*b;
            }
            System.out.println();
        }
    }
}
