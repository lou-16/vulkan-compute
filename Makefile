
SOURCES = main.c log.c compute.c device.c instance.c pipeline.c memory.c
HEADERS = compute.h device.h instance.h pipeline.h memory.h
TARGET = vulkan_compute
LDFLAGS = -Wl,-rpath,/usr/local/lib -lvulkan -I/usr/local/include/ -Wall -Wextra -Wuninitialized

SHADER_SRC = shader.comp 
SHADER_BIN = comp.spv
#-fsanitize=address -fno-omit-frame-pointer
$(TARGET): $(SOURCES) ${HEADERS} ${SHADER_BIN}
	gcc -g -O0  ${SOURCES} ${LDFLAGS} -o $(TARGET)

${SHADER_BIN} : ${SHADER_SRC}
	glslangValidator -V ${SHADER_SRC} -o ${SHADER_BIN}
