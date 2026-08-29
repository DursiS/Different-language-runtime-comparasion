package java_timing;

import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;
import java.util.ArrayList;
import java.util.List;

public class Timing {
    public Timing() {
    }

    static void mean(int points, List<Double> midPrices) {
        Double sum = (double)0.0F;

        for(Double mid : midPrices) {
            sum = sum + mid;
        }

        Double mean = sum / (double)points;
        System.out.println("Mean: " + mean);
    }

    static void run(int points, String path) {
        String line = "";
        List<Double> midPrices = new ArrayList();

        try (BufferedReader br = new BufferedReader(new FileReader(path))) {
            line = br.readLine();
            int i = 0;

            while(((line = br.readLine()) != null) && (i < points)) {
                String[] data = line.split(",");
                Double midPrice = (Double.parseDouble(data[1]) + Double.parseDouble(data[2])) / (double)2.0F;
                midPrices.add(midPrice);
                i++;
            }
        } catch (IOException e) {
            System.out.println("Error: " + e.getMessage());
        }

        Timing.mean(points, midPrices);
    }

    public static void get_runtime(int points, String path) {
        long start = System.nanoTime();
        System.out.println("== " + points + " DATA POINTS ==");
        run(points, path);

        long end = System.nanoTime();
        double elapsed = (double) (end - start) / 1_000_000_000.0;
        System.out.println("Time: " + elapsed + "\n");
    }
}