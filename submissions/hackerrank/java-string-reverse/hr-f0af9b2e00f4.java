import java.io.*;
import java.util.*;

public class Solution {

    public static void main(String[] args) {
        /* Enter your code here. Read input from STDIN. Print output to STDOUT. Your class should be named Solution. */
        Scanner sc = new Scanner(System.in);
        String s1 = sc.nextLine();
        boolean palindrome = false;
        for(int i=0; i <= Math.floor(s1.length()/2); i++){
            if (s1.charAt(i) == s1.charAt(s1.length()-i-1)){
                palindrome = true;
            }
            else {
                palindrome = false;
                break;
            }   
        }
        if(!palindrome) System.out.println("No");
        else System.out.println("Yes");
    }
}
