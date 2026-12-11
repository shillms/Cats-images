#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    FILE *in = NULL;
    FILE *out = NULL;
    if (argc == 4) {
        in = fopen(argv[2], "rb");
        out = fopen(argv[3], "wb");
    } else {
        in = fopen("input.bin", "rb");
        out = fopen("output.bmp", "wb");
        while (fgetc(in) != '\n') {
        }
    }

    uint8_t header[54];
    fread(header, 1, 54, in);

    int32_t width = *(int32_t *)(header + 18);
    int32_t height = *(int32_t *)(header + 22);
    if (height < 0) {
        height = -height;
    }
    int32_t new_width = height;
    int32_t new_height = width;
    *(int32_t *)(header + 18) = new_width;
    *(int32_t *)(header + 22) = new_height;
    fwrite(header, 1, 54, out);
    int in_padding = (4 - ((width * 3) % 4)) % 4;
    int out_padding = (4 - ((new_width * 3) % 4)) % 4;
    uint8_t *img = malloc(width * height * 3);
    for (int y = 0; y < height; y++) {
        fread(img + y * width * 3, 1, width * 3, in);
        fseek(in, in_padding, SEEK_CUR);
    }
    uint8_t zero = 0;
    for (int ny = 0; ny < new_height; ny++) {
        for (int nx = 0; nx < new_width; nx++) {
            int old_x = width - 1 - ny;

            int old_y = nx;

            fwrite(img + (old_y * width + old_x) * 3, 1, 3, out);
        }
        for (int p = 0; p < out_padding; p++) {
            fwrite(&zero, 1, 1, out);
        }
    }
    free(img);
    fclose(in);
    fclose(out);
    return 0;
}

