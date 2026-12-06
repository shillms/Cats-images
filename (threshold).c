#include <stdio.h>
#include <stdint.h>

int main() {

	FILE *in;
	FILE *out;

	char command[20];
	int threshold;

	unsigned char header[54];
	unsigned char c[3];
	unsigned char Y;
	unsigned char temp;

	int32_t width;
	int32_t height;
	uint32_t pixelOffset;

	int rowSize;
	int padding;

	in = fopen("input.bin", "rb");
	out = fopen("output.bmp", "wb");

	fscanf(in, "%19s %d", command, &threshold);
	fgetc(in);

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


	for (int i = 0; i < absHeight; i++) {

		for (int j = 0; j < width; j++) {

			fread(c, 3, 1, in);

			Y = (unsigned char)(0.299 * c[2] +
				0.587 * c[1] +
				0.114 * c[0] + 0.5);

			if (threshold <= Y) {
				c[2] = 255;
				c[1] = 255;
				c[0] = 255;
			}
			else {
				c[2] = 0;
				c[1] = 0;
				c[0] = 0;
			}
			fwrite(c, 3, 1, out);
		}

		for (int k = 0; k < padding; k++) {
			fread(&temp, 1, 1, in);
			fwrite(&temp, 1, 1, out);
		}
	}


	fclose(in);
	fclose(out); 

	return 0;

}
