package com.example.myapplication;

import android.os.Bundle;
import androidx.appcompat.app.AppCompatActivity;
import com.example.myapplication.databinding.ActivityMainBinding;

public class MainActivity extends AppCompatActivity
{

    private ActivityMainBinding binding;

    @Override
    protected void onCreate(Bundle savedInstanceState)
    {
        super.onCreate(savedInstanceState);
        binding = ActivityMainBinding.inflate(getLayoutInflater());
        setContentView(binding.getRoot());
        // Example of a call to a native method
        binding.sampleText.setText(stringFromJNI());

        long did;
        long pid;

        byte[] myData = new byte[] {'r', 'g', 'b', 'a'};
        initVulkan();
        did = retrieveDevice();
        pid = retrievePhysicalDevice();
        uploadTexture(myData, 1, 1, did, pid);
    }

    /**
     * A native method that is implemented by the 'myapplication' native library,
     * which is packaged with this application.
     */
    public native String stringFromJNI();

    public native void uploadTexture(byte[] data, int width, int height, long did, long pid);
    public native void initVulkan();
    public native long retrieveDevice();
    public native long retrievePhysicalDevice();
    static
    {
        // Used to load the 'myapplication' library on application startup.
        System.loadLibrary("app");
    }
}
