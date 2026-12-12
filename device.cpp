#include "device.h"
#include "instance.h"
#include "log.h"
#include "memory.h"
#include "vulkan/vk_platform.h"
#include "vulkan/vulkan_beta.h"
#include "vulkan/vulkan_core.h"
#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

VkDevice LogicalDevice = VK_NULL_HANDLE;
VkQueue ComputingQueue = VK_NULL_HANDLE;

VkCommandPool CommandPool = VK_NULL_HANDLE;

uint32_t computeQueueFamilyIndex = 0;

void CreateDeviceAndCommandQueue() {
  uint32_t count;

  vkGetPhysicalDeviceQueueFamilyProperties(PhysicalDevice, &count, NULL);
  Log("info", "found %d queue families\n", count);

  VkQueueFamilyProperties *families = (VkQueueFamilyProperties *)malloc(
      sizeof(VkQueueFamilyProperties) * count);

  vkGetPhysicalDeviceQueueFamilyProperties(PhysicalDevice, &count, families);
  computeQueueFamilyIndex = 0;

  while ((computeQueueFamilyIndex < count) &&
         (families[computeQueueFamilyIndex].queueFlags &
          VK_QUEUE_COMPUTE_BIT) == 0) {
    computeQueueFamilyIndex++;
  }

  if (computeQueueFamilyIndex == count) {
    Log("info", "compute queue not found");
  }

  float priority = 1.0f;

  VkDeviceQueueCreateInfo queueCreateInfo;
  memset(&queueCreateInfo, 0, sizeof(queueCreateInfo));
  queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
  queueCreateInfo.queueFamilyIndex = computeQueueFamilyIndex;
  queueCreateInfo.queueCount = 1;
  queueCreateInfo.pQueuePriorities = &priority;

  VkDeviceCreateInfo deviceCreateInfo;
  memset(&deviceCreateInfo, 0, sizeof(deviceCreateInfo));

  deviceCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
  deviceCreateInfo.pQueueCreateInfos = &queueCreateInfo;
  deviceCreateInfo.queueCreateInfoCount = 1;

  const char *deviceExtensions[] = {VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME};

  deviceCreateInfo.enabledExtensionCount = 1;
  deviceCreateInfo.ppEnabledExtensionNames = deviceExtensions;

  deviceCreateInfo.enabledExtensionCount = 1;
  deviceCreateInfo.ppEnabledExtensionNames = deviceExtensions;
  deviceCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
  deviceCreateInfo.pQueueCreateInfos = &queueCreateInfo;
  deviceCreateInfo.queueCreateInfoCount = 1;

  if (vkCreateDevice(PhysicalDevice, &deviceCreateInfo, NULL, &LogicalDevice) !=
      VK_SUCCESS) {
    Log("info", "failed to create logical device");
    return;
  }

  vkGetDeviceQueue(LogicalDevice, computeQueueFamilyIndex, 0, &ComputingQueue);
  //free(families);
}

void CreateDescriptorPool() {

  VkDescriptorPoolSize DescriptorPoolSize;
  memset(&DescriptorPoolSize, 0, sizeof(DescriptorPoolSize));
  DescriptorPoolSize.type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
  DescriptorPoolSize.descriptorCount = 2;

  VkDescriptorPoolCreateInfo createInfo;
  createInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
  createInfo.poolSizeCount = 1;
  createInfo.pPoolSizes = &DescriptorPoolSize;
  createInfo.maxSets = 1;
  createInfo.flags = 0;

  printf("nullcheck asserts");
  assert(LogicalDevice != VK_NULL_HANDLE);
  

  VkResult res = vkCreateDescriptorPool(LogicalDevice, &createInfo, NULL, &descriptorPool);
  if (res != VK_SUCCESS) {
    printf("failed to create descriptor pool");
    return;
  }
}

void CreateCommandPool() {
  VkCommandPoolCreateInfo poolCreateInfo;
  memset(&poolCreateInfo, 0, sizeof(poolCreateInfo));
  poolCreateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
  poolCreateInfo.queueFamilyIndex = computeQueueFamilyIndex;

  if (vkCreateCommandPool(LogicalDevice, &poolCreateInfo, NULL, &CommandPool) !=
      VK_SUCCESS) {
    Log("info", "failed to create command pool");
    return;
  };
}

void DestroyCommandPoolAndLogicalDevice() {
  if (CommandPool != VK_NULL_HANDLE) {
    vkDestroyCommandPool(LogicalDevice, CommandPool, NULL);
  }

  if (descriptorPool != VK_NULL_HANDLE)
    vkDestroyDescriptorPool(LogicalDevice, descriptorPool, NULL);

  DestroyBuffers();

  if (LogicalDevice != VK_NULL_HANDLE) {
    vkDestroyDevice(LogicalDevice, NULL);
  }
}

void CopyToInputBuffer(void *data, uint32_t size) {
  void *address;
  if (vkMapMemory(LogicalDevice, InputBufferMemory, 0, size, 0, &address) !=
      VK_SUCCESS) {
    printf("failed to map input buffer to memeory");
    return;
  }
  printf("copied from: %p to: %p\n", address, data);
  memcpy(address, data, size);
  vkUnmapMemory(LogicalDevice, InputBufferMemory);
}

void CopyFromOutputBuffer(void *data, uint32_t size) {
  void *address;
  if (vkMapMemory(LogicalDevice, OutputBufferMemory, 0, size, 0, &address) !=
      VK_SUCCESS) {
    printf("failed to map output buffer to memeory");
    return;
  }
  printf("copied from: %p to: %p\n", data, address);
  memcpy(data, address, size);
  vkUnmapMemory(LogicalDevice, OutputBufferMemory);
}