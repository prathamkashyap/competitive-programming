import java.io.*;
import java.util.*;

// class myException extends Exception{
//     @Override
//     public String toString(){
//         System.out.println("java.lang.Exception: Breadth and height must be positive");
//         return super.toString();
//     }
// }
public class Solution {

    public static void main(String[] args) throws Exception{
        /* Enter your code here. Read input from STDIN. Print output to STDOUT. Your class should be named Solution. */
        try{
            Scanner sc = new Scanner(System.in);
            int a = sc.nextInt();
            int b = sc.nextInt();
            
            if(a>0 && b>0){
                System.out.println(a*b);
            }
            else{
                System.out.println("java.lang.Exception: Breadth and height must be positive");
                // throw myException;
            }
        }
        catch(Exception e){
            System.out.println(e.toString());
        }
    }
}
