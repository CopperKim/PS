package Baekjoon.java.BOJ_14572;

import java.lang.reflect.Array;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Scanner;

public class Main {
    
    public static void main(String[] args) {

        Scanner scanner = new Scanner(System.in);
        int N, K, D;
        N = scanner.nextInt();
        K = scanner.nextInt();
        D = scanner.nextInt();

        record Pair(int d, boolean[] algorithm) {}

        List<Pair> algs = new ArrayList<Pair>(N);

        for(int i=0; i<N; i++) {
            int M = scanner.nextInt(), d = scanner.nextInt();
            boolean[] newAlgorithm = new boolean[31];

            for(int j=0; j<M; j++) {
                newAlgorithm[scanner.nextInt()] = true;
            }
            algs.add(new Pair(d, newAlgorithm));
        }

        algs.sort((a, b) -> Integer.compare(a.d, b.d));

        int i=0, j=-1;
        int[] group = new int[31];
        int maxEff = 0;

        while(true) {
            if (i == N) break;

            if (j == -1 || j < N-1 && algs.get(j+1).d - algs.get(i).d <= D) {
                j ++;
                for(int idx = 1; idx <= K; idx++) {
                    if (algs.get(j).algorithm[idx]) group[idx] ++;
                }
            } else {
                for (int idx = 1; idx <= K; idx++) {
                    if (algs.get(i).algorithm[idx]) group[idx]--;
                }
                i++;
            }

            int allKnow = 0, // everyone knows this algorithm
                someKnow = 0; // someone knows this algorithm

            for(int idx = 1; idx <=K; idx++) {
                if (group[idx] != 0) someKnow++;
                if (group[idx] == D) allKnow++;
            }

            maxEff = Math.max(maxEff, (someKnow - allKnow) * (j - i + 1));
        }

        System.out.println(maxEff);
    }

}
