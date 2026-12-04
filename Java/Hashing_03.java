// Find Itinerary from Tickets

// "Chennai" -> "Bengaluru"
// "Mumbai" -> "Delhi"
// "Goa" -> "Chennai"
// "Delhi" -> "Goa"

// "Mumbai" -> "Delhi" -> "Goa" -> "Chennai" -> "Benagluru"

import java.util.*;

public class Hashing_03 {

    private static List<List<String>> findItinerary(List<List<String>> arr) {

        Map<String, String> dataSet = new HashMap<>();
        for (List<String> i : arr) {
            dataSet.put(i.get(0), i.get(1));
        }

        Map<String, String> reverseMap = new HashMap<>();
        for (List<String> i : arr) {
            reverseMap.put(i.get(1), i.get(0));
        }

        // Find the starting point of itinerary
        String start = "";

        for (int i = 0; i < arr.size(); i++) {
            if (!reverseMap.containsKey(arr.get(i).get(0))) {
                start = arr.get(i).get(0);
                break;
            }
        }

        List<List<String>> ans = new ArrayList<>();

        // Once we have starting point, we simple need to go next,
        // next of next using given hash map
        String current = start;
        while (dataSet.containsKey(current)) {
            List<String> temp = new ArrayList<>();
            temp.add(current);
            temp.add(dataSet.get(current));
            ans.add(temp);
            current = dataSet.get(current);
        }

        return ans;
    }

    public static void main(String[] args) {
        List<List<String>> arr = Arrays.asList(
                Arrays.asList("Chennai", "Bangalore"),
                Arrays.asList("Bombay", "Delhi"),
                Arrays.asList("Goa", "Chennai"),
                Arrays.asList("Delhi", "Goa")
        );

        List<List<String>> res = findItinerary(arr);
        for (List<String> i : res) {
            System.out.print(i.get(0) + " -> ");
        }
        System.out.println(res.get(res.size() - 1).get(1));
    }
}