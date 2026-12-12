#pragma once

#include "vulkan/vulkan_core.h"
#include <string.h>
#include <stdint.h>
#include <stdio.h>

void CreateDeviceAndCommandQueue(void);
void CreateCommandPool(void);
void CreateDescriptorPool(void);
void DestroyCommandPoolAndLogicalDevice(void);
void CopyToInputBuffer(void* data, uint32_t size);
void CopyFromOutputBuffer(void* data, uint32_t size);

extern VkDevice LogicalDevice;
extern VkQueue ComputingQueue;
extern VkCommandPool CommandPool;
extern VkDescriptorPool descriptorPool;

extern uint32_t computeQueueFamilyIndex;
