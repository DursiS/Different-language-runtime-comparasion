package java_timing;

import java.util.ArrayList;
import java.util.List;

public class Main {


    static void main() {
        String path = "../spy.csv";
        List<Integer> points = new ArrayList<>();
        points.add(5_000);
        points.add(50_000);
        points.add(500_000);
        points.add(2_000_000);
        for (Integer p : points) { Timing.get_runtime(p, path); }
    }
}