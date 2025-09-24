
#include "hdx.hpp"


namespace hdx
{	
	bool createInstance(VkInstance& instance, const char* app_name, bool enable_validation_layers, const std::vector<const char*> validation_layers)
	{
	    // Application info
	    VkApplicationInfo app_info = {};
	    app_info.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	    app_info.pApplicationName = app_name;
	    app_info.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
	    app_info.pEngineName = "HDX Engine";
	    app_info.engineVersion = VK_MAKE_VERSION(1, 0, 0);
	    app_info.apiVersion = VK_API_VERSION_1_0;

	    // Instance Create Info
	    VkInstanceCreateInfo create_info = {};
	    create_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	    create_info.pApplicationInfo = &app_info;
	    create_info.enabledLayerCount = 0;

	    // Now we can create the Vulkan instance
	    VkResult result = vkCreateInstance(&create_info, nullptr, &instance);
	    if (result != VK_SUCCESS)
	    {
	        std::cerr << "Failed to create Vulkan Instance: " << result << std::endl;
	        return false;  // Return false if instance creation fails
	    }

	    return true;  // Return true if the instance was created successfully
	}

	bool checkValidationLayerSupport(const std::vector<const char*>& validation_layers)
	{
	    uint32_t layer_count;
	    vkEnumerateInstanceLayerProperties(&layer_count, nullptr);

	    std::vector<VkLayerProperties> available_layers(layer_count);
	    vkEnumerateInstanceLayerProperties(&layer_count, available_layers.data());

	    for (const char* layer_name : validation_layers)
	    {
	        bool layer_found = false;
	        for (const VkLayerProperties& layer_properties : available_layers)
	        {
	            if (strcmp(layer_name, layer_properties.layerName) == 0)
	            {
	                layer_found = true;
	                break;
	            }
	        }
	        if (!layer_found)
	        {
	            return false;
	        }
	    }
	    return true;
	}


    void getPhysicalDevices(VkInstance instance, std::vector<DeviceDesc>& device_descs, uint32_t& count)
    {
        uint32_t device_count = 0;

        VkResult result = vkEnumeratePhysicalDevices(instance, &device_count, nullptr);
        if (result != VK_SUCCESS || device_count == 0)
        {
            throw std::runtime_error("Failed to find GPUs with Vulkan support!");
        }

        std::vector<VkPhysicalDevice> devices(device_count);
        device_descs.resize(device_count);

		count = device_count;

        result = vkEnumeratePhysicalDevices(instance, &device_count, devices.data());
        if (result != VK_SUCCESS)
        {
            throw std::runtime_error("Failed to enumerate physical devices!");
        }

        for (uint32_t i = 0; i < device_count; ++i)
        {
            VkPhysicalDeviceProperties properties{};
            vkGetPhysicalDeviceProperties(devices[i], &properties);
            std::cout << "Device Name: " << properties.deviceName << "\n";

            device_descs[i].physical_device = devices[i];
        }
    }

    void findQueueFamilies(DeviceDesc& device_desc)
    {
		uint32_t queue_family_count = 0;
		vkGetPhysicalDeviceQueueFamilyProperties(device_desc.physical_device, &queue_family_count, nullptr);

		std::vector<VkQueueFamilyProperties> queue_families(queue_family_count);
		vkGetPhysicalDeviceQueueFamilyProperties(device_desc.physical_device, &queue_family_count, queue_families.data());

//        std::cout << "\n\nYour device has " << queue_family_count << " Queue families" << "\n\n";
        device_desc.queue_families.resize(queue_family_count);
        device_desc.queue_families = queue_families;
    }

    bool createLogicalDevice(DeviceDesc device_desc, VkDevice& logical_device) // Pass logical device by reference
    {
        logical_device = VK_NULL_HANDLE;

        std::vector<VkDeviceQueueCreateInfo> queue_create_infos;
        float queue_priority = 1.0f;

        for (uint32_t i = 0; i < device_desc.queue_families.size(); i++)
        {
            VkDeviceQueueCreateInfo queue_create_info{};
            queue_create_info.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            queue_create_info.queueFamilyIndex = i;
            queue_create_info.queueCount = 1;
            queue_create_info.pQueuePriorities = &queue_priority;
            queue_create_infos.push_back(queue_create_info);
        }

        VkPhysicalDeviceFeatures device_features{};

        VkDeviceCreateInfo create_info{};
        create_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        create_info.pQueueCreateInfos = queue_create_infos.data();
        create_info.queueCreateInfoCount = static_cast<uint32_t>(queue_create_infos.size());
        create_info.pEnabledFeatures = &device_features;

        VkResult result = vkCreateDevice(device_desc.physical_device, &create_info, nullptr, &logical_device);
        if (result != VK_SUCCESS)
        {
            std::cout << "Failed to create Logical Device! VkResult = " << result << std::endl;
            return false;
        }

        return true;
    }


    void beginSingleTimeCommands(VkDevice device, VkCommandBuffer& command_buffer)
	{
	    VkCommandBufferBeginInfo beginInfo = {};
	    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

	    vkBeginCommandBuffer(command_buffer, &beginInfo);
	}

	void endSingleTimeCommands(VkDevice device, VkCommandBuffer& command_buffer, VkCommandPool cmd_pool, VkQueue queue)
	{
	    vkEndCommandBuffer(command_buffer);

	    VkSubmitInfo submitInfo = {};
	    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	    submitInfo.commandBufferCount = 1;
	    submitInfo.pCommandBuffers = &command_buffer;

	    vkQueueSubmit(queue, 1, &submitInfo, VK_NULL_HANDLE);
	    vkQueueWaitIdle(queue);
	}

    // BUFFER FUNCTIONS

    BufferDesc createBuffer(VkDevice device, VkBufferUsageFlags usage, uint64_t size)
    {
        BufferDesc buffer_desc;

        // Set up buffer creation info
        VkBufferCreateInfo bufferInfo = {};
        bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bufferInfo.size = size;
        bufferInfo.usage = usage;
        bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;


        // Create buffer
        VkResult result = vkCreateBuffer(device, &bufferInfo, nullptr, &buffer_desc.buffer);
        if (result != VK_SUCCESS) {
            // Handle error (e.g., throw exception or return an error code)
            printf("FAILED TO CREATE BUFFER");  // Return invalid buffer handle in case of error
        }

        return buffer_desc;
    }

    void allocateBufferMemory(const VkDevice& device, VkPhysicalDeviceMemoryProperties mem_properties, BufferDesc& buffer_desc, VkMemoryPropertyFlags properties)
    {
        // Get memory requirements for the buffer
        VkMemoryRequirements mem_requirements;
        vkGetBufferMemoryRequirements(device, buffer_desc.buffer, &mem_requirements);

        // Set up memory allocation info
        VkMemoryAllocateInfo allocInfo = {};
        allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocInfo.allocationSize = mem_requirements.size;
        allocInfo.memoryTypeIndex = findMemoryType(mem_properties, mem_requirements.memoryTypeBits, properties);

        // Allocate memory
        VkResult result = vkAllocateMemory(device, &allocInfo, nullptr, &buffer_desc.memory);
        if (result != VK_SUCCESS) {
            // Handle error (e.g., throw exception or return error code)
            return;
        }

        // Bind memory to the buffer
        vkBindBufferMemory(device, buffer_desc.buffer, buffer_desc.memory, 0);
    }

    void copyBuffer(VkDevice device, VkCommandBuffer command_buffer, BufferDesc src_buffer, BufferDesc dst_buffer, uint64_t size)
    {
        // Create a buffer copy region
        VkBufferCopy copyRegion = {};
        copyRegion.size = size;

        // Perform the buffer copy operation
        vkCmdCopyBuffer(command_buffer, src_buffer.buffer, dst_buffer.buffer, 1, &copyRegion);
    }

    void copyToDevice(VkDevice device, BufferDesc dst_buffer, void* source, uint64_t size)
    {
        void* destination;

        // Map memory to be able to write to it
        VkResult result = vkMapMemory(device, dst_buffer.memory, 0, size, 0, &destination);
        if (result != VK_SUCCESS) {
            throw std::runtime_error("Failed to map memory.");
        }

        // Copy data from source to mapped memory
        memcpy(destination, source, (size_t)size);

        // Unmap memory after writing
        vkUnmapMemory(device, dst_buffer.memory);
    }

    void ReadBufferFromDevice(VkDevice device, VkDeviceMemory bufferMemory, VkDeviceSize size, void* dstData)
    {
        void* mappedData;
        vkMapMemory(device, bufferMemory, 0, size, 0, &mappedData);

        memcpy(dstData, mappedData, static_cast<size_t>(size));

        vkUnmapMemory(device, bufferMemory);
    }


    void cleanupBuffer(VkDevice device, BufferDesc buffer_desc)
    {
        vkDestroyBuffer(device, buffer_desc.buffer, nullptr);
        vkFreeMemory(device, buffer_desc.memory, nullptr);
    }


    void CopyImageToBuffer(VkImage srcImage, VkBuffer dstBuffer, uint32_t width, uint32_t height, uint32_t layer_count, VkCommandBuffer command_buffer)
    {
        // Define the region to copy
        VkBufferImageCopy region{};
        region.bufferOffset = 0;
        region.bufferRowLength = 0;      // Tightly packed
        region.bufferImageHeight = 0;     // Tightly packed
        region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        region.imageSubresource.mipLevel = 0;
        region.imageSubresource.baseArrayLayer = 0;
        region.imageSubresource.layerCount = layer_count;
        region.imageOffset = {0, 0, 0};
        region.imageExtent = {width, height, 1};

        // Issue copy command
        vkCmdCopyImageToBuffer(
                command_buffer,
                srcImage,
                VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, // Assumes image is in correct layout!
                dstBuffer,
                1,
                &region
        );
    }



    void copyBufferToImage(VkBuffer buffer_desc, VkImage image_desc, uint32_t width, uint32_t height, uint32_t layer_count, VkCommandBuffer command_buffer)
	{
	    VkBufferImageCopy region = {};
	    region.bufferOffset = 0;
	    region.bufferRowLength = 0;
	    region.bufferImageHeight = 0;

	    region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	    region.imageSubresource.mipLevel = 0;
	    region.imageSubresource.baseArrayLayer = 0;
	    region.imageSubresource.layerCount = layer_count;

	    region.imageOffset = { 0, 0, 0 };
	    region.imageExtent = { width, height, 1 };

	    vkCmdCopyBufferToImage(
	        command_buffer,
	        buffer_desc,
	        image_desc,
	        VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
	        1,
	        &region
	    );
	}


    VkImage createImage(VkDevice device, uint32_t width, uint32_t height, uint32_t mip_levels, VkSampleCountFlagBits num_samples, VkFormat format, VkImageUsageFlags usage, VkImageType image_type, uint32_t array_layers, VkImageCreateFlags flags)
    {
        VkImage image;

        VkImageCreateInfo image_info = {};
        image_info.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        image_info.imageType = image_type;
        image_info.format = format;
        image_info.extent = { width, height, 1 };
        image_info.mipLevels = mip_levels;
        image_info.arrayLayers = array_layers;
        image_info.samples = num_samples;
        image_info.tiling = VK_IMAGE_TILING_OPTIMAL;
        image_info.usage = usage;
        image_info.flags = flags;
        image_info.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

        vkCreateImage(device, &image_info, nullptr, &image);

        return image;
    }


    VkImageView createImageView(VkDevice device, VkImage image, VkFormat format, VkImageAspectFlags aspect, uint32_t mip_levels, uint32_t layer_count, VkImageViewType view_type)
    {
        VkImageView imageView;

        // Specify image view creation info
        VkImageViewCreateInfo createInfo = {};
        createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        createInfo.image = image;
        createInfo.viewType = view_type;
        createInfo.format = format;
        createInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.subresourceRange.aspectMask = aspect;
        createInfo.subresourceRange.baseMipLevel = 0;
        createInfo.subresourceRange.levelCount = VK_REMAINING_MIP_LEVELS;
        createInfo.subresourceRange.baseArrayLayer = 0;
        createInfo.subresourceRange.layerCount = layer_count;

        // Create image view
        VkResult result = vkCreateImageView(device, &createInfo, nullptr, &imageView);
        if (result != VK_SUCCESS)
        {
            std::cerr << "failed to create image view!" << std::endl;
        }

        return imageView;
    }

    uint32_t findMemoryType(VkPhysicalDeviceMemoryProperties& mem_properties, uint32_t type_filter, VkMemoryPropertyFlags properties)
    {
        for (uint32_t i = 0; i < mem_properties.memoryTypeCount; i++)
        {
            if (type_filter & (1 << i) && (mem_properties.memoryTypes[i].propertyFlags & properties) == properties)
            {
                return i;
            }
        }

        throw std::runtime_error("failed to find suitable memory type!");
    }


    void allocateImageMemory(VkDevice device, VkPhysicalDeviceMemoryProperties mem_properties, VkImage image, VkDeviceMemory& image_memory, VkMemoryPropertyFlags properties)
    {
        VkMemoryRequirements mem_requirements;
        vkGetImageMemoryRequirements(device, image, &mem_requirements);

        VkMemoryAllocateInfo allocInfo = {};
        allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocInfo.allocationSize = mem_requirements.size;
        allocInfo.memoryTypeIndex = findMemoryType(mem_properties, mem_requirements.memoryTypeBits, properties);

        vkAllocateMemory(device, &allocInfo, nullptr, &image_memory);
        vkBindImageMemory(device, image, image_memory, 0);
    }

	void createImageDesc(VkDevice device, ImageDesc& image, DeviceDesc device_desc, VkFormat format, uint32_t width, uint32_t height, VkSampleCountFlagBits msaa_samples, VkImageUsageFlags usage, VkImageAspectFlags aspect, VkImageType image_type, VkImageViewType view_type, uint32_t array_layers, VkImageCreateFlags flags, uint32_t mip_levels)
	{
	    image.image = createImage(device, width, height, mip_levels, msaa_samples, format, usage, image_type, array_layers, flags);
	    allocateImageMemory(device, device_desc.memory_properties, image.image, image.memory, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
	    image.imageview = createImageView(device, image.image, format, aspect, mip_levels, array_layers, view_type);
	}

	void cleanupImage(VkDevice device, ImageDesc image_desc)
	{
	    vkDestroyImage(device, image_desc.image, nullptr);
	    vkFreeMemory(device, image_desc.memory, nullptr);
	    vkDestroyImageView(device, image_desc.imageview, nullptr);
	}



	void transitionImageLayout(VkDevice device, ImageDesc image_desc, VkImageLayout oldLayout, VkImageLayout newLayout, VkFormat format, VkCommandBuffer command_buffer, uint32_t mip_levels, uint32_t layer_count)
	{
	    VkImageMemoryBarrier barrier = {};
	    barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
	    barrier.oldLayout = oldLayout;
	    barrier.newLayout = newLayout;
	    barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	    barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	    barrier.image = image_desc.image;
	    barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	    barrier.subresourceRange.baseMipLevel = 0;
	    barrier.subresourceRange.levelCount = mip_levels;
	    barrier.subresourceRange.baseArrayLayer = 0;
	    barrier.subresourceRange.layerCount = layer_count;

	    VkPipelineStageFlags sourceStage;
	    VkPipelineStageFlags destinationStage;

	    if (oldLayout == VK_IMAGE_LAYOUT_UNDEFINED && newLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL)
	    {
	        barrier.srcAccessMask = 0;
	        barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;

	        sourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
	        destinationStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
	    }
	    else if (oldLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL && newLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL)
	    {
	        barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
	        barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

	        sourceStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
	        destinationStage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
	    }
	    else if (oldLayout == VK_IMAGE_LAYOUT_UNDEFINED && newLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL)
	    {
	        barrier.srcAccessMask = 0;
	        barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

	        sourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
	        destinationStage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
	    }
	    else if (oldLayout == VK_IMAGE_LAYOUT_GENERAL && newLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL)
	    {
	        barrier.srcAccessMask = 0;
	        barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

	        sourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
	        destinationStage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
	    }
	    else if (oldLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL && newLayout == VK_IMAGE_LAYOUT_GENERAL)
	    {
	        barrier.srcAccessMask = VK_ACCESS_SHADER_READ_BIT;
	        barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

	        sourceStage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
	        destinationStage = VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT;
	    }
	    else if (oldLayout == VK_IMAGE_LAYOUT_UNDEFINED && newLayout == VK_IMAGE_LAYOUT_GENERAL)
	    {
	        barrier.srcAccessMask = 0;
	        barrier.dstAccessMask = VK_ACCESS_SHADER_WRITE_BIT;

	        sourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
	        destinationStage = VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT;
	    }

	    vkCmdPipelineBarrier(
	        command_buffer,
	        sourceStage, destinationStage,
	        0,
	        0, nullptr,
	        0, nullptr,
	        1, &barrier
	    );
	}



	bool createCommandPool(const VkDevice &device, VkCommandPool& pool, const uint32_t &queueFamilyIndex)
    {
        VkCommandPoolCreateInfo pool_info = {};
        pool_info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        pool_info.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        pool_info.queueFamilyIndex = queueFamilyIndex;

        VkResult result = vkCreateCommandPool(device, &pool_info, nullptr, &pool);

        if (result != VK_SUCCESS)
        {
            std::cout << "Failed to create command pool!" << std::endl;
            return false;
        }

        return true;
    }

	bool allocateCommandBuffer(const VkDevice& device, VkCommandBuffer& buff, const VkCommandPool command_pool)
    {
        VkCommandBufferAllocateInfo alloc_info = {};
        alloc_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        alloc_info.commandPool = command_pool;
        alloc_info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        alloc_info.commandBufferCount = 1;

        VkResult result = vkAllocateCommandBuffers(device, &alloc_info, &buff);

        if (result != VK_SUCCESS)
        {
            std::cout << "Failed to allocate command buffer!" << std::endl;
            return false;
        }

        return true;
    }
}