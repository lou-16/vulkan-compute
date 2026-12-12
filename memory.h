#pragma  once
#include <stdint.h>
#include <vulkan/vulkan_core.h>

extern VkBuffer InputBuffer;
extern VkBuffer OutputBuffer;


extern VkDeviceMemory InputBufferMemory;
extern VkDeviceMemory OutputBufferMemory;

void CreateBuffers(uint32_t inputSize, uint32_t outputSize);
void DestroyBuffers();