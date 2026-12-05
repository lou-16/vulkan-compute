#include "instance.h"
#include "vulkan/vk_platform.h"
#include "log.h"
#include "vulkan/vulkan_core.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

VkPhysicalDevice PhysicalDevice = VK_NULL_HANDLE;
VkInstance Instance = VK_NULL_HANDLE;

struct s_PhysicalDevices {
    uint32_t count;
    VkPhysicalDevice devices[];
} s_PhysicalDevices;

struct s_PhysicalDevices* Devices;

void IntialiseDevicesStruct () {
    uint32_t count = 100;
    Devices = malloc(sizeof(uint32_t) + count * sizeof(VkPhysicalDevice));
}

VkPhysicalDevice GetDesiredPhysicalDevice(VkPhysicalDevice device[]){
    for(size_t i = 0; i < sizeof(device); i++) {
        VkPhysicalDevice tmpDevice = device[i];
        VkPhysicalDeviceProperties tmpDeviceProperties;
        memset(&tmpDeviceProperties, 0, sizeof(tmpDeviceProperties));
        vkGetPhysicalDeviceProperties(tmpDevice, &tmpDeviceProperties);
        printf("device [%zu]: %s", i, tmpDeviceProperties.deviceName);
        printf("checking if this device has compute capabilities...\n");
        vkGetPhysicalDeviceQueueFamilyProperties(tmpDevice, uint32_t *pQueueFamilyPropertyCount, VkQueueFamilyProperties *pQueueFamilyProperties)        
    }
}

void GetPhysicalDevice()
{
    VkPhysicalDevice devices[100];
    uint32_t count = 100;

    if(Instance == VK_NULL_HANDLE){
        Log("info","instance is VK_NULL_HANDLE\n");
        return;
    }

    VkResult result = vkEnumeratePhysicalDevices(Instance, &count, devices);

    if(result != VK_SUCCESS){
        Log("info","enumerating physical devices failed with error: %d\n", result);
    }

    // printUsefulInfoRegardingDevices(devices, sizeof(devices) / sizeof(VkPhysicalDevice));

    PhysicalDevice = GetDesiredPhysicalDevice(devices);

    PhysicalDevice = devices[0];

    VkPhysicalDeviceProperties physicalDeviceProperties;
    VkPhysicalDeviceFeatures physicalDeviceFeatures;

    vkGetPhysicalDeviceProperties(PhysicalDevice, &physicalDeviceProperties);
    vkGetPhysicalDeviceFeatures(PhysicalDevice, &physicalDeviceFeatures);

    Log("info","device name: %s\n", physicalDeviceProperties.deviceName);

}


void CreateInstance(void)
{
    const char* vkExtensions[] = {
        VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME,
        "VK_KHR_get_physical_device_properties2"
    };

    const char* vkLayers[] = {
        "VK_LAYER_KHRONOS_validation"
    };

    VkInstanceCreateInfo createInfo = {0};

    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.flags = VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;

    createInfo.enabledExtensionCount = 2;
    createInfo.ppEnabledExtensionNames = vkExtensions;

    createInfo.enabledLayerCount = 1;
    createInfo.ppEnabledLayerNames = vkLayers;

    VkResult result = vkCreateInstance(
        &createInfo,
        NULL,
        &Instance
    );

    if (result != VK_SUCCESS) {
        Log("error", "Failed to create Vulkan instance: %d\n", result);
    }
}