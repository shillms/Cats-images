#include <stdio.h>

int main() {

	FILE* in;
	FILE* out;

	char command[10];
	char c;

	in = fopen("input.bin", "rb");
	out = fopen("output.bmp", "wb");

	fscanf(in, "%s", command);
	fgetc(in);

	while (fread(&c, 1, 1, in) == 1){
		fwrite(&c, 1, 1, out);
	}

	fclose(in);
	fclose(out);

return 0;

}
