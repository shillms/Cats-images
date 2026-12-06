#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

int main() {

    FILE *in;
    FILE *out;

    char command[20];

    unsigned char header[54];
    unsigned char temp;

    int32_t width;
    int32_t height;
    uint32_t pixelOffset;

    int rowSize;
    int padding;
    
    long absPOZ;
    long bmpStart;
    long absEnd;

    unsigned char *row;

    in = fopen("input.bin", "rb");
    out = fopen("output.bmp", "wb");

    fscanf(in, "%19s", command);
    fgetc(in);

    bmpStart = ftell(in);

    fread(header, 54, 1, in);
    fwrite(header, 54, 1, out);

    width = (int32_t)(
        (uint32_t)header[18] |
        ((uint32_t)header[19] << 8) |
        ((uint32_t)header[20] << 16) |
        ((uint32_t)header[21] << 24)
        );

    height = (int32_t)(
        (uint32_t)header[22] |
        ((uint32_t)header[23] << 8) |
        ((uint32_t)header[24] << 16) |
        ((uint32_t)header[25] << 24)
        );

    pixelOffset = (uint32_t)header[10] |
        ((uint32_t)header[11] << 8) |
        ((uint32_t)header[12] << 16) |
        ((uint32_t)header[13] << 24);

    for (int i = 54; i < pixelOffset; i++) {
        fread(&temp, 1, 1, in);
        fwrite(&temp, 1, 1, out);
    }

    int absHeight = height < 0 ? -height : height;

    rowSize = (width * 3 + 3) / 4 * 4;
    padding = rowSize - width * 3;
    absPOZ = bmpStart + pixelOffset;
    absEnd = absPOZ + rowSize * (absHeight - 1);
    row = malloc(rowSize);

    for (int i = 0; i < absHeight; i++) {
        long currentPos;
        currentPos = absEnd - (i * rowSize);
        fseek(in, currentPos, SEEK_SET);
        fread(row, rowSize, 1, in);
        fwrite(row, rowSize, 1, out);
    }
    free(row);
    fclose(in);
    fclose(out);

    return 0;
}