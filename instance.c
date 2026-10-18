#include "instance.h"
#include "vulkan/vk_platform.h"
#include "log.h"
#include "vulkan/vulkan_core.h"
#include <stdio.h>
#include <string.h>

VkPhysicalDevice PhysicalDevice = VK_NULL_HANDLE;
VkInstance Instance = VK_NULL_HANDLE;


// void printUsefulInfoRegardingDevices(VkPhysicalDevice* devices, size_t len){    
//     for(int i = 0; i < len; i++){
//         printf("Device Index: %d\n", i);
//         VkPhysicalDeviceProperties properties;
//         memset(&properties, 0, sizeof(properties));
//         vkGetPhysicalDeviceProperties(devices[i], &properties);
//         printf("Device Name: %s\n", properties.deviceName);
//         printf("Device ID: %s\n", properties.deviceID);
//         printf("Device Type: %s\n", properties.deviceType);
//     }
// }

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