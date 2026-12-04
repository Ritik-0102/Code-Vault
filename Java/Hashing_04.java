// Subarray sum equal to K

// arr = {1, 2, 3}  K=3 return number of such subarrays
// ans = 2 (1, 2) (3)

import java.util.*;

public class Hashing_04 {

    public static int helper1(int[] arr, int k) {
        int count = 0;

        for (int i = 0; i < arr.length; i++) {
            int sum = 0;
            for (int j = i; j < arr.length; j++) {
                sum += arr[j];
                if (sum == k) {
                    count++;
                }
            }
        }

        return count;
    }

    public static int helper2(int[] arr, int k) {
        HashMap<Integer,Integer> m = new HashMap<>();

        int count = 0;
        int currSum = 0;

        for (int i = 0; i < arr.length; i++) {
            if(currSum == k){
                count++;
            }
            if(m.containsKey(currSum - k)){
                count += m.get(currSum - k);
            }

            m.put(currSum, m.getOrDefault(currSum, 0) + 1);
        }

        return count;
    }

    public static void main(String[] args) {
        int[] arr = {1, 2, 3};
        int k = 3;

        System.out.println(helper1(arr, k));
        System.out.println(helper2(arr, k));
    }
}
