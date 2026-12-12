#pragma once

#include <vulkan/vulkan.h>
#include "vulkan/vulkan_core.h"

#include <stdio.h>
#include <string.h>

#include "device.h"
#include "log.h"


extern VkCommandBuffer CommandBuf;
extern VkDescriptorSet DescriptorSet;
extern VkDescriptorPool descriptorPool;


void compute(void);
void PrepareCommandBuffer(void);
void CreateDescriptorSet();