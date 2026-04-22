package com.example.jnidemo;

import androidx.appcompat.app.AppCompatActivity;

import android.os.Bundle;
import android.widget.TextView;
import java.util.Arrays;

public class MainActivity extends AppCompatActivity {

    public native String helloFromJNI();
    public native int factorial(int n);
    public native String reverseString(String s);
    public native int sumArray(int[] values);
    public native long benchmarkNative(int iterations);
    public native int[] multiplyMatrices(int[] a, int[] b);
    public native boolean hasForbiddenChars(String s);

    static {
        System.loadLibrary("native-lib");
    }

    private long drk_benchmarkJava(int drk_iterations) {
        long drk_count = 0;
        for (int drk_i = 0; drk_i < drk_iterations; drk_i++) {
            drk_count += drk_i;
        }
        return drk_count;
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        TextView drk_tvHello = findViewById(R.id.drk_tvHello);
        TextView drk_tvFact = findViewById(R.id.drk_tvFact);
        TextView drk_tvReverse = findViewById(R.id.drk_tvReverse);
        TextView drk_tvArray = findViewById(R.id.drk_tvArray);
        TextView drk_tvBenchmark = findViewById(R.id.drk_tvBenchmark);
        TextView drk_tvExtension = findViewById(R.id.drk_tvExtension);

        drk_tvHello.setText(helloFromJNI());

        int drk_fact10 = factorial(10);
        drk_tvFact.setText(drk_fact10 >= 0 ? "Factoriel de 10 = " + drk_fact10 : "Erreur fact");

        drk_tvReverse.setText("Inverse (ex: darkaoui): " + reverseString("darkaoui"));

        int[] drk_numbers = {10, 20, 30, 40, 50};
        drk_tvArray.setText("Somme tableau = " + sumArray(drk_numbers));

        int drk_iterations = 100_000_000;
        long drk_startJava = System.nanoTime();
        drk_benchmarkJava(drk_iterations);
        long drk_timeJava = System.nanoTime() - drk_startJava;
        long drk_startNative = System.nanoTime();
        benchmarkNative(drk_iterations);
        long drk_timeNative = System.nanoTime() - drk_startNative;
        drk_tvBenchmark.setText("Java: " + (drk_timeJava/1000000) + "ms | Natif: " + (drk_timeNative/1000000) + "ms");

        int[] drk_m1 = {1, 2, 3, 4};
        int[] drk_m2 = {5, 6, 7, 8};
        int[] drk_res = multiplyMatrices(drk_m1, drk_m2);
        
        boolean drk_forbidden = hasForbiddenChars("test");
        
        drk_tvExtension.setText("Matrix [1,2;3,4]*[5,6;7,8] = " + Arrays.toString(drk_res) + 
                          "\nForbidden chars in 'test': " + drk_forbidden);
    }
}