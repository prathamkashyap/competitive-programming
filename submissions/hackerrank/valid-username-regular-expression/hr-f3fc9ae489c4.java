// import java.io.*;
// import java.util.*;
import java.util.Scanner;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

public class Solution {
    
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        sc.nextLine();
        
        String regex = "^[A-Za-z][A-Za-z0-9_]{7,29}$";
        Pattern pattern = Pattern.compile(regex);
        
        while(n>0){
            String username = sc.nextLine();

            Matcher matcher = pattern.matcher(username);
            boolean matchFound = matcher.matches();
            if (matchFound){
                System.out.println("Valid");
            } else{
                System.out.println("Invalid");
            }
            n--;
    }
    }
}
