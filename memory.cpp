#include "memory.h"
#include "compute.h"
#include "device.h"
#include "vulkan/vk_platform.h"
#include "vulkan/vulkan_core.h"
#include "instance.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

VkBuffer InputBuffer = VK_NULL_HANDLE;
VkBuffer OutputBuffer = VK_NULL_HANDLE;

VkDeviceMemory InputBufferMemory = VK_NULL_HANDLE;
VkDeviceMemory OutputBufferMemory = VK_NULL_HANDLE;

uint32_t FindMemoryIndexByType(uint32_t allowedTypesMask, VkMemoryPropertyFlags flags){
    VkPhysicalDeviceMemoryProperties properties;
    vkGetPhysicalDeviceMemoryProperties(
        PhysicalDevice, 
        &properties
    );
    uint32_t typeMask = 1;
    for (uint32_t i = 0; i < properties.memoryTypeCount; i++, typeMask <<= 1){
        if((allowedTypesMask & typeMask) != 0){
            if(properties.memoryTypes[i].propertyFlags & flags){
                return i;
            }
            else {
                continue;
            }
        }
    }
    printf("failed to find memory type index");
    return 0;
}


VkBuffer CreateBufferAndMemory( uint32_t size, VkDeviceMemory* deviceMemory) 
{
    VkBuffer buffer;
    VkDeviceMemory memory;

    VkBufferCreateInfo createInfo;
    memset(&createInfo, 0, sizeof(createInfo));
    createInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    createInfo.size = size;
    createInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    createInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;


    if(vkCreateBuffer(LogicalDevice, &createInfo, NULL, &buffer) != VK_SUCCESS){
        printf("failed to create buffer.\n");
        return VK_NULL_HANDLE;
    }

    VkMemoryRequirements reqs; 
    vkGetBufferMemoryRequirements(LogicalDevice, buffer, &reqs);

    VkMemoryAllocateInfo allocateInfo;
    memset(&allocateInfo, 0, sizeof(allocateInfo));

    allocateInfo.allocationSize = reqs.size;
    allocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocateInfo.memoryTypeIndex = FindMemoryIndexByType(reqs.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT);
    
    if(vkAllocateMemory(
        LogicalDevice, 
        &allocateInfo, 
        NULL, 
        &memory) != VK_SUCCESS)
    {
        printf("failed to allocate memory.\n");
        vkDestroyBuffer(
            LogicalDevice,
            buffer,
            NULL
        );
        return VK_NULL_HANDLE;
    }

    if( vkBindBufferMemory(
        LogicalDevice,
        buffer,
        memory,
        0
    ) != VK_SUCCESS ){
        printf("failed to bind buffer memory");
        vkDestroyBuffer(
            LogicalDevice,
            buffer,
            NULL
        );
        return VK_NULL_HANDLE;
    }
    *deviceMemory = memory;
    return buffer;
}

void CreateBuffers(uint32_t inputSize, uint32_t outputSize)
{
    InputBuffer = CreateBufferAndMemory(inputSize, &InputBufferMemory);
    OutputBuffer = CreateBufferAndMemory(outputSize, &OutputBufferMemory);

    VkDescriptorBufferInfo DescriptorBuffers[2] = {
        {
            .buffer = InputBuffer,
            .offset = 0,
            .range = inputSize
        },
        {
            .buffer = OutputBuffer,
            .offset = 0,
            .range = outputSize
        }
    };
     

    VkWriteDescriptorSet writeDescriptorSet;
    memset(&writeDescriptorSet, 0, sizeof(writeDescriptorSet));
    writeDescriptorSet.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    writeDescriptorSet.descriptorCount = 2;
    writeDescriptorSet.dstSet = DescriptorSet;
    writeDescriptorSet.dstBinding = 0;
    writeDescriptorSet.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
    writeDescriptorSet.pBufferInfo = DescriptorBuffers;


    vkUpdateDescriptorSets(
        LogicalDevice,
        1, 
        &writeDescriptorSet,
        0,
        NULL
    );

}

void DestroyBuffers()
{
    vkDestroyBuffer(LogicalDevice, InputBuffer, NULL);
    vkDestroyBuffer(LogicalDevice, OutputBuffer, NULL);
    vkFreeMemory(LogicalDevice, InputBufferMemory, NULL);
    vkFreeMemory(LogicalDevice, OutputBufferMemory, NULL);
}