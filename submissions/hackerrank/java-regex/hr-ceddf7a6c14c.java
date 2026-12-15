import java.util.Scanner;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

public class Solution {
    
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        String regex = "\\b(?:(?:2(?:[0-4][0-9]|5[0-5])|[0-1]?[0-9]?[0-9])\\.){3}(?:(?:2([0-4][0-9]|5[0-5])|[0-1]?[0-9]?[0-9]))\\b";
        
        Pattern pattern = Pattern.compile(regex);
        while (sc.hasNextLine()){
            String IPv4 = sc.nextLine();
                
            Matcher matcher = pattern.matcher(IPv4);
            boolean matchFound = matcher.matches();
            System.out.println(matchFound);
        }
    }
}
