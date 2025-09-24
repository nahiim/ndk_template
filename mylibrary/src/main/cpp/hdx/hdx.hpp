♣
#pragma once

#include <vector>
#include <iostream>

#include <vulkan/vulkan.h>

namespace hdx
{
	struct DeviceDesc
	{
		VkPhysicalDevice physical_device;
		std::vector<VkQueueFamilyProperties> queue_families;
		VkPhysicalDeviceMemoryProperties memory_properties;
		VkPhysicalDeviceProperties properties;
		VkPhysicalDeviceFeatures features;
		VkFormatProperties format_properties;
	};
	struct BufferDesc
	{
		VkBuffer buffer;
		VkDeviceMemory memory;
		uint64_t size;
	};
	struct ImageDesc
	{
		VkImage image;
		VkImageView imageview;
		VkDeviceMemory memory;
	};



	
	bool checkValidationLayerSupport(const std::vector<const char*> validation_layers);
	bool createInstance(VkInstance& instance, const char* app_name, bool enable_validation_layers, const std::vector<const char*> validation_layers);
    void getPhysicalDevices(VkInstance instance, std::vector<DeviceDesc> &device_descs, uint32_t& count);
    void findQueueFamilies(DeviceDesc& device_desc);
    bool createLogicalDevice(DeviceDesc device_desc, VkDevice& logical_device);


    void beginSingleTimeCommands(VkDevice device, VkCommandBuffer& command_buffer);
	void endSingleTimeCommands(VkDevice device, VkCommandBuffer& command_buffer, VkCommandPool cmd_pool, VkQueue queue);
	void copyBufferToImage(VkBuffer buffer_desc, VkImage image_desc, uint32_t width, uint32_t height, uint32_t layer_count, VkCommandBuffer command_buffer);
    VkImage createImage(VkDevice device, uint32_t width, uint32_t height, uint32_t mip_levels, VkSampleCountFlagBits num_samples, VkFormat format, VkImageUsageFlags usage, VkImageType image_type, uint32_t array_layers, VkImageCreateFlags flags);
    VkImageView createImageView(VkDevice device, VkImage image, VkFormat format, VkImageAspectFlags aspect, uint32_t mip_levels, uint32_t layer_count, VkImageViewType view_type);
    uint32_t findMemoryType(VkPhysicalDeviceMemoryProperties& mem_properties, uint32_t type_filter, VkMemoryPropertyFlags properties);
    void allocateImageMemory(VkDevice device, VkPhysicalDeviceMemoryProperties mem_properties, VkImage image, VkDeviceMemory& image_memory, VkMemoryPropertyFlags properties);
	void createImageDesc(VkDevice device, ImageDesc& image, DeviceDesc device_desc, VkFormat format, uint32_t width, uint32_t height, VkSampleCountFlagBits msaa_samples, VkImageUsageFlags usage, VkImageAspectFlags aspect, VkImageType image_type, VkImageViewType view_type, uint32_t array_layers, VkImageCreateFlags flags, uint32_t mip_levels);
	void cleanupImage(VkDevice device, ImageDesc image_desc);
	void transitionImageLayout(VkDevice device, ImageDesc image_desc, VkImageLayout oldLayout, VkImageLayout newLayout, VkFormat format, VkCommandBuffer command_buffer, uint32_t mip_levels, uint32_t layer_count);

    // BUFFER FUNCTIONS
    BufferDesc createBuffer(VkDevice device, VkBufferUsageFlags usage, uint64_t size);
    void allocateBufferMemory(const VkDevice& device, VkPhysicalDeviceMemoryProperties mem_properties, BufferDesc& buffer_desc, VkMemoryPropertyFlags properties);
    void copyBuffer(VkDevice device, VkCommandBuffer command_buffer, BufferDesc src_buffer, BufferDesc dst_buffer, uint64_t size);
	void copyToDevice(VkDevice device, BufferDesc dst_buffer, void* source, uint64_t size);
    void cleanupBuffer(VkDevice& device, BufferDesc buffer_desc);
	void CopyImageToBuffer(VkImage srcImage, VkBuffer dstBuffer, uint32_t width, uint32_t height, uint32_t layer_count, VkCommandBuffer command_buffer);
    void ReadBufferFromDevice(VkDevice device, VkDeviceMemory bufferMemory, VkDeviceSize size, void* dstData);

	bool createCommandPool(const VkDevice &device, VkCommandPool& pool, const uint32_t &queueFamilyIndex);
	bool allocateCommandBuffer(const VkDevice& device, VkCommandBuffer& buff, const VkCommandPool command_pool);
}