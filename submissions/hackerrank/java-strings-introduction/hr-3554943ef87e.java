import java.io.*;
import java.util.*;

public class Solution {

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        String s1 = sc.nextLine();
        String s2 = sc.nextLine();
        
        System.out.println(s1.length() + s2.length());
        System.out.println(s1.compareTo(s2) > 0 ? "Yes" : "No");
        System.out.println(Character.toUpperCase(s1.charAt(0)) + s1.substring(1) + " " + Character.toUpperCase(s2.charAt(0)) + s2.substring(1));
    }
}
