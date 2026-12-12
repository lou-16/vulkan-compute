
SOURCES = main.cpp log.cpp compute.cpp device.cpp instance.cpp pipeline.cpp memory.cpp
HEADERS = compute.h device.h instance.h pipeline.h memory.h
TARGET = vulkan_compute
LDFLAGS = -Wl,-rpath,/usr/local/lib -lvulkan -I/usr/local/include/ -Wall -Wextra -Wuninitialized -fsanitize=address -fno-omit-frame-pointer

SHADER_SRC = shader.comp 
SHADER_BIN = comp.spv
#-fsanitize=address -fno-omit-frame-pointer
$(TARGET): $(SOURCES) ${HEADERS} ${SHADER_BIN}
	g++ -g -O0  ${SOURCES} ${LDFLAGS} -o $(TARGET)

${SHADER_BIN} : ${SHADER_SRC}
	glslangValidator -V ${SHADER_SRC} -o ${SHADER_BIN}
