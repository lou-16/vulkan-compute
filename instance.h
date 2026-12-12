#pragma once
#include "vulkan/vulkan_core.h"
#include <vulkan/vulkan.h>
#include <stdint.h>
#include <stdio.h>

extern VkPhysicalDevice PhysicalDevice;
extern VkInstance Instance;

void GetPhysicalDevice(void);
void CreateInstance(void);
