#pragma once

#include <stdio.h>
#include <stdlib.h>

static inline char* loadShaderSource(const char* filename) {
    FILE* file = NULL;
    errno_t err = fopen_s(&file, filename, "rb");
    if (err != 0 || !file) {
        fprintf(stderr, "Could not open shader file: %s (Error: %d)\n", filename, err);
        return NULL;
    }

    // Rest of the function remains the same...
    if (fseek(file, 0, SEEK_END) != 0) {
        fprintf(stderr, "Failed to seek in shader file: %s\n", filename);
        fclose(file);
        return NULL;
    }

    long length = ftell(file);
    if (length < 0) {
        fprintf(stderr, "Failed to get file size: %s\n", filename);
        fclose(file);
        return NULL;
    }

    rewind(file);

    char* buffer = (char*)malloc(length + 1);
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed for shader file: %s\n", filename);
        fclose(file);
        return NULL;
    }

    size_t bytesRead = fread(buffer, 1, length, file);
    if (bytesRead != (size_t)length) {
        fprintf(stderr, "Failed to read entire shader file: %s\n", filename);
        free(buffer);
        fclose(file);
        return NULL;
    }

    buffer[length] = '\0';
    fclose(file);

    return buffer;
}