
#include <android/log.h>
#include <jni.h>
#include <string>

#include <hdx/hdx.hpp>

#define LOG_TAG "MyNativeCode"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

VkInstance instance;
std::vector<hdx::DeviceDesc> device_descs;
hdx::DeviceDesc device_desc;
VkDevice device;
VkQueue queue;
uint32_t queue_family_index;

VkCommandPool command_pool;
VkCommandBuffer command_buffer;
uint32_t device_count;

hdx::ImageDesc texture;
uint32_t m_width, m_height, texture_size;
hdx::BufferDesc buffer;
uint8_t* cbytes = nullptr;

const bool enable_validation_layers = true;
const std::vector<const char*> validation_layers = { "VK_LAYER_KHRONOS_validation" };

extern "C" JNIEXPORT
jstring JNICALL Java_com_example_myapplication_MainActivity_stringFromJNI(JNIEnv* env, jobject)
{
    std::string hello = "Hello from C++===";
    return env->NewStringUTF(hello.c_str());
}

extern "C" JNIEXPORT
void JNICALL Java_com_example_myapplication_MainActivity_initVulkan(JNIEnv* env, jobject)
{
    if (hdx::createInstance(instance, "Texture Plugin", enable_validation_layers, validation_layers))
        LOGI("VULKAN INSTANCE CREATED!!!");
    hdx::getPhysicalDevices(instance, device_descs, device_count);
    std::string dc = "DEVICE COUNT - " + std::to_string(device_count);
    LOGI("%s", dc.c_str());

    device_desc = device_descs[0];
    hdx::findQueueFamilies(device_desc);
    if (hdx::createLogicalDevice(device_desc, device))
        LOGI("LOGICAL DEVICE CREATED!!!");

    for (uint32_t i = 0; i < device_desc.queue_families.size(); i++)
    {
        if (device_desc.queue_families[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
        {
            queue_family_index = i;
            vkGetDeviceQueue(device, queue_family_index, 0, &queue);
            break;  // Break the loop once a graphics queue is found
        }
    }
    vkGetPhysicalDeviceMemoryProperties(device_desc.physical_device, &device_desc.memory_properties);
    vkGetPhysicalDeviceProperties(device_desc.physical_device, &device_desc.properties);
    vkGetPhysicalDeviceFormatProperties(device_desc.physical_device, VK_FORMAT_R8G8B8A8_SRGB, &device_desc.format_properties);

    std::string device_name = "DEVICE NAME - " + std::string(device_desc.properties.deviceName);
    LOGI("%s", device_name.c_str());

    if (hdx::createCommandPool(device, command_pool, queue_family_index))
        LOGI("Command Pool created!!!");
    if(hdx::allocateCommandBuffer(device, command_buffer, command_pool))
        LOGI("Command buffer Allocated!!!");
}

extern "C" JNIEXPORT
void JNICALL Java_com_example_myapplication_MainActivity_uploadTexture(JNIEnv *env, jobject /* this */, jbyteArray data, jint width, jint height, jlong did, jlong pid)
{
    m_width = width;
    m_height = height;
    // Get length of the array
    texture_size = env->GetArrayLength(data);

    // Get pointer to array elements
    jbyte *bytes = env->GetByteArrayElements(data, NULL);

    // Now 'bytes' points to the array's content
    // Example: print bytes
    for (jsize i = 0; i < texture_size; ++i) {
        LOGI("Byte[%d] = %c", i, bytes[i]);
    }

    // If you want to make a copy:
    cbytes = new uint8_t[texture_size];
    memcpy(cbytes, bytes, texture_size);

    // After you're done:
    env->ReleaseByteArrayElements(data, bytes, JNI_ABORT);
    // JNI_ABORT = Don't copy back changes to Java array (safe if you just read it)





    VkDevice nd = reinterpret_cast<VkDevice>(did);
    vkGetPhysicalDeviceMemoryProperties(reinterpret_cast<VkPhysicalDevice>(pid), &device_desc.memory_properties);
    hdx::createImageDesc(nd, texture, device_desc, VK_FORMAT_R8G8B8A8_SRGB, m_width, m_height, VK_SAMPLE_COUNT_1_BIT,
                         VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
                         VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_TYPE_2D, VK_IMAGE_VIEW_TYPE_2D, 1, {}, 1);

    buffer = hdx::createBuffer(nd, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT, texture_size);
    hdx::allocateBufferMemory(nd, device_desc.memory_properties, buffer, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    hdx::copyToDevice(nd, buffer, cbytes, texture_size);

    for(int i = 0; i < 4; i++)
        cbytes[i] = 'c';

//    hdx::beginSingleTimeCommands(device, command_buffer);
//    hdx::transitionImageLayout(device, texture, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_FORMAT_R8G8B8A8_SRGB, command_buffer, 1, 1);
    hdx::copyBufferToImage(buffer.buffer, texture.image, m_width, m_height, 1, command_buffer);
//    hdx::transitionImageLayout(device, texture, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_FORMAT_R8G8B8A8_SRGB, command_buffer, 1, 1);
    hdx::CopyImageToBuffer(texture.image, buffer.buffer, m_width, m_height, 1, command_buffer);
//    hdx::endSingleTimeCommands(device, command_buffer, command_pool, queue);

    hdx::ReadBufferFromDevice(nd, buffer.memory, texture_size, cbytes);

    LOGI("Pixel: %c\n", cbytes[0]);
    LOGI("Pixel: %c\n", cbytes[1]);
    LOGI("Pixel: %c\n", cbytes[2]);
    LOGI("Pixel: %c\n", cbytes[3]);
}


extern "C" JNIEXPORT
jlong JNICALL Java_com_example_myapplication_MainActivity_retrieveDevice(JNIEnv *env, jobject /* this */)
{
    return reinterpret_cast<jlong>(device);
}

extern "C" JNIEXPORT
jlong JNICALL Java_com_example_myapplication_MainActivity_retrievePhysicalDevice(JNIEnv *env, jobject /* this */)
{
    return reinterpret_cast<jlong>(device_desc.physical_device);
}