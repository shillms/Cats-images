
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

int main() {
    FILE* in;
    FILE* out;

    char command[10];
    int x, y, W, H;

    unsigned char temp;
    unsigned char header[54];

    int32_t width, height;
    int absHeight;
    int oldRowSize;
    int rowSize, padding;
    int newHeight;
    int imageSize;
    int fileSize;

    long pixelOffset;
    long bmpStart;
    long startPosition;
    int startRow;

    unsigned char* row;

    in = fopen("input.bin", "rb");
    out = fopen("output.bmp", "wb");

    fscanf(in, "%9s %d %d %d %d", command, &x, &y, &W, &H);

    temp = fgetc(in);
    bmpStart = ftell(in);

    fread(header, 54, 1, in);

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

    pixelOffset = (long)(
        (uint32_t)header[10] |
        ((uint32_t)header[11] << 8) |
        ((uint32_t)header[12] << 16) |
        ((uint32_t)header[13] << 24)
        );

    absHeight = height < 0 ? -height : height;

    if (W > width - x) {
        W = width - x;
    }

    if (H > absHeight - y) {
        H = absHeight - y;
    }

    header[18] = W & 255;
    header[19] = (W >> 8) & 255;
    header[20] = (W >> 16) & 255;
    header[21] = (W >> 24) & 255;

    newHeight = height < 0 ? -H : H;

    header[22] = newHeight & 255;
    header[23] = (newHeight >> 8) & 255;
    header[24] = (newHeight >> 16) & 255;
    header[25] = (newHeight >> 24) & 255;

    oldRowSize = (width * 3 + 3) / 4 * 4;

    rowSize = (W * 3 + 3) / 4 * 4;
    padding = rowSize - W * 3;

    imageSize = rowSize * H;

    header[34] = imageSize & 255;
    header[35] = (imageSize >> 8) & 255;
    header[36] = (imageSize >> 16) & 255;
    header[37] = (imageSize >> 24) & 255;

    fileSize = pixelOffset + imageSize;

    header[2] = fileSize & 255;
    header[3] = (fileSize >> 8) & 255;
    header[4] = (fileSize >> 16) & 255;
    header[5] = (fileSize >> 24) & 255;

    fwrite(header, 54, 1, out);

    for (int i = 54; i < pixelOffset; i++) {
        fread(&temp, 1, 1, in);
        fwrite(&temp, 1, 1, out);
    }

    row = malloc(rowSize);

    startRow = height > 0 ? absHeight - y - H : y;

    startPosition = bmpStart + pixelOffset +
        (long)startRow * oldRowSize +
        x * 3;

    fseek(in, startPosition, SEEK_SET);

    for (int i = 0; i < H; i++) {

        fread(row, W * 3, 1, in);

        // Заполняем padding нулями
        for (int j = 0; j < padding; j++) {
            row[W * 3 + j] = 0;
        }

        fwrite(row, rowSize, 1, out);

        // Переходим к следующей строке
        if (i < H - 1) {
            fseek(in, oldRowSize - W * 3, SEEK_CUR);
        }
    }

    free(row);

    fclose(in);
    fclose(out);

    return 0;
}
