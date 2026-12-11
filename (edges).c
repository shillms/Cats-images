#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int main(){
FILE *in;
FILE *out;

long bmpStart;

int32_t width;
int32_t height;

uint32_t pixelOffset;

int rowSize;
int padding;

int i, k;

int bottomLeft;
int bottom;
int bottomRight;

char command[20];

unsigned char header[54];
unsigned char temp;
unsigned char *gray;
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
   
row = malloc(rowSize);
gray = malloc((long)width * absHeight);

for (i=0; i<absHeight; i++){
    fread(row,rowSize,1,in);
    for(k=0; k < width;k++){
    unsigned char B = row[k*3];
    unsigned char G = row[k*3+1];
    unsigned char R = row[k*3+2];
    unsigned char Y = 0.299 * R + 0.587 * G + 0.114 * B + 0.5;
    gray[i * width + k] = Y;     
    }
}
fseek(out,pixelOffset,SEEK_SET);

for (i = 0; i < absHeight; i++) {
    memset(row, 0, rowSize);
    for (k = 0; k < width; k++) {
        /* ближайший пиксель за краем */
        int up = i > 0 ? i - 1 : 0;
        int down = i < absHeight - 1 ? i + 1 : absHeight - 1;
        int lft = k > 0 ? k - 1 : 0;
        int rgt = k < width - 1 ? k + 1 : width - 1;

        int topLeft = gray[up * width + lft];
        int top = gray[up * width + k];
        int topRight = gray[up * width + rgt];
        int left = gray[i * width + lft];
        int right = gray[i * width + rgt];
        int bottomLeft = gray[down * width + lft];
        int bottom = gray[down * width + k];
        int bottomRight = gray[down * width + rgt];

        int Gx = -topLeft + topRight - 2 * left + 2 * right - bottomLeft + bottomRight;
        int Gy = -topLeft - 2 * top - topRight + bottomLeft + 2 * bottom + bottomRight;
        int edge = abs(Gx) + abs(Gy);
        if (edge > 255) {
            edge = 255;
        }
        unsigned char value = (unsigned char)edge;
        row[k * 3] = value;
        row[k * 3 + 1] = value;
        row[k * 3 + 2] = value;
    }
    fwrite(row, rowSize, 1, out);
}

free(gray);
free(row);

fclose(in);
fclose(out);

return 0;
}