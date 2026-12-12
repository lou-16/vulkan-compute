#include "compute.h"
#include "device.h"
#include "instance.h"
#include "pipeline.h"
#include "memory.h"
#include <stdint.h>
#include <stdio.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"


uint32_t MainInputBuffer[1000];
uint32_t MainOutputBuffer[1000][1000];

void generate(){
    for (uint32_t row = 0; row < 1000; row++){
        for(uint32_t col = 0; col < 1000; col++){
            float r = (float)row / 500.0 - 1.0;
            float i = (float)col / 500 - 1.0;

            uint32_t cnt = 0;
            while((r*r + i*i < 4) && (cnt < 63)){
                float temp = r*r - i*i + 0.17;
                i = 2*r*i + 0.57;
                r = temp;
                cnt++;
            }
            MainOutputBuffer[row][col] = (cnt << 10) | 0xff000000;
        }
    }
}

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

    CopyToInputBuffer(MainInputBuffer, sizeof(MainInputBuffer));

    generate();
    FILE *f = fopen("fractal_cpu.raw","wb");
    fwrite(MainOutputBuffer, sizeof(MainOutputBuffer), 1, f);
    stbi_write_png("fractal_cpu.png", 1000, 1000, sizeof(uint32_t), MainOutputBuffer, sizeof(uint32_t) * 1000);
    fclose(f);

    compute();

    CopyFromOutputBuffer(MainOutputBuffer, sizeof(MainOutputBuffer));

    f = fopen("fractal_gpu.raw","wb");
    fwrite(MainOutputBuffer, sizeof(MainOutputBuffer), 1, f);
    stbi_write_png("fractal_gpu.png", 1000, 1000, 4, MainOutputBuffer, sizeof(uint32_t) * 1000);
    fclose(f);

    DestroyPipeline();
    DestroyCommandPoolAndLogicalDevice();
    return 0;
}
