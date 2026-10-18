#include "compute.h"
#include "device.h"
#include "instance.h"
#include "pipeline.h"
#include "memory.h"
#include <stdint.h>
#include <stdio.h>


uint32_t MainInputBuffer[1024];
float MainOutputBuffer[1024];


int main()
{
    CreateInstance();
    GetPhysicalDevice();
    CreateDeviceAndCommandQueue();
    CreateDescriptorSetLayout();
    CreateDescriptorSet();
    CreateBuffers(sizeof(MainInputBuffer), sizeof(MainOutputBuffer));
    CreatePipeline();
    CreateCommandPool();
    PrepareCommandBuffer();

    for(int i = 0; i < 1024; i++){
        MainInputBuffer[i] = i;
        MainOutputBuffer[i] = 0;
    }

    CopyToInputBuffer(MainInputBuffer, sizeof(MainInputBuffer));

    compute();

    CopyFromOutputBuffer(MainOutputBuffer, sizeof(MainOutputBuffer));

    for(int i = 0; i < 1024; i++){
        if(i % 64 == 0)
        {
            printf("%u -> %f\n", MainInputBuffer[i], MainOutputBuffer[i]);
        }
    }

    DestroyPipeline();
    DestroyCommandPoolAndLogicalDevice();
    return 0;
}
