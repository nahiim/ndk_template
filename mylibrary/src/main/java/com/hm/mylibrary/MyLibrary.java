package com.hm.mylibrary;


import android.content.Context

public class ThePlugin
{
    public String greet(Context context)
    {
        return context.getString(R.string.greeting)
    }

    long did;
    long mpid;

    byte[] myData = new byte[] {'r', 'g', 'b', 'a'};
    uploadTexture(myData, 1, 1);
    initVulkan();
    did = retrieveDevice();
    mpid = retrieveMemProperties();

    public native void uploadTexture(byte[] data, int width, int height);
    public native void initVulkan();
    public native long retrieveDevice();
    public native long retrieveMemProperties();

    static
    {
        // Used to load the 'myapplication' library on application startup.
        System.loadLibrary("plugin");
    }
}
