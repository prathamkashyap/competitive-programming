import java.io.*;
import java.util.*;

public class Solution {

    public static void main(String[] args) {
        /* Enter your code here. Read input from STDIN. Print output to STDOUT. Your class should be named Solution. */
        System.out.println("================================");
        Scanner sc = new Scanner(System.in);
        String s1 = sc.next();
        
        int i1 = sc.nextInt();
        System.out.print(s1);
        
        for(int i=s1.length(); i<15; i++){
            System.out.print(" ");
        }
        if (i1 < 10){
            System.out.print("00");
        }
        else if (i1<100){
            System.out.print("0");
        }
        System.out.println(i1);
        
        String s2 = sc.next();
        int i2 = sc.nextInt();
        System.out.print(s2);
        
        for(int i=s2.length(); i<15; i++){
            System.out.print(" ");
        }
        
        if (i2 < 10){
            System.out.print("00");
        }
        else if (i2<100){
            System.out.print("0");
        }
        System.out.println(i2);
        
        String s3 = sc.next();
        
        int i3 = sc.nextInt();
        System.out.print(s3);
        
        for(int i=s3.length(); i<15; i++){
            System.out.print(" ");
        }
        
        if (i3 < 10){
            System.out.print("00");
        }
        else if (i3<100){
            System.out.print("0");
        }
        System.out.println(i3);
        System.out.println("================================");
    }
}
