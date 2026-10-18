 #pragma once
#include "vulkan/vulkan_core.h"
#include <vulkan/vulkan.h>

extern VkPipeline pipeline;
extern VkPipelineLayout PipelineLayout;
extern VkDescriptorSetLayout DescriptorSetLayout;

void CreatePipeline();
void DestroyPipeline();
void CreateDescriptorSetLayout();