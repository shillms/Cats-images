#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

int main( int argc, char *argv[]){
    FILE *in = NULL;
    FILE *out = NULL;
    int n = 0;
    if (argc == 5){
        in = fopen(argv[3], "rb");
        out = fopen(argv[4], "wb");
        n = atoi(argv[2]);
    } else {
        in = fopen("input.bin", "rb");
        out = fopen("output.bmp", "wb");
        fscanf(in, "%*s %d", &n);
        while (fgetc(in) != '\n'){
        }
    }
    uint8_t header[54];
    fread(header,1,54,in);
    fwrite(header,1,54,out);
        int32_t width = *(int32_t *)(header + 18);
        int32_t height = *(int32_t *)(header + 22);
            if (height < 0) {
            height = -height;
        }
        int width_bytes = width *3;
        int padding = (4-(width_bytes%4))%4;  //считаем сколько у нам не хватает байтов с в строке чтобы делилось на 4
        for (int y = 0;y<height;y++){
            for (int x = 0; x < width_bytes; x++){
                uint8_t byte;
                fread(&byte,1,1,in);
                if ((n+byte)>255){
                    byte = 255;
                    fwrite(&byte,1,1,out);

                }
                else if ((n+byte)<0){
                    byte = 0;
                    fwrite(&byte,1,1,out);

                }
                else{
                byte = n+byte;
                fwrite(&byte,1,1,out);
                }
            }
                for (int p = 0;p<padding;p++){
                    uint8_t pad;
                    fread(&pad,1,1,in);
                    fwrite(&pad,1,1,out);
                }
        }

    fclose(in);
    fclose(out);
    return 0;
}