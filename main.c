#include <stdio.h>
#include <stdint.h>
#define METADATA 54
typedef struct rgb{
    uint8_t r;
    uint8_t g;
    uint8_t b;
};
int main(int argc, char *argv[])
{
    if(argc == 3){
        FILE * img = fopen(argv[1], "rb");
        char * str = argv[2];
        if(sizeof(str) > 50){
            printf("String must be <= 50\n");
            return -1;
        }
        FILE * imgOutput = fopen("HideIMG.bmp", "wb");
        int i = sizeof(str) - 1;
        int j = 0;
        struct rgb pixel;
        uint8_t header[METADATA];
        fread(header, sizeof(uint8_t), METADATA, img);
        fwrite(header, sizeof(uint8_t), METADATA, imgOutput);
        int x = 0;
        while(
            fread(&pixel.r, sizeof(uint8_t), 1, img) &&
            fread(&pixel.g, sizeof(uint8_t), 1, img) &&
            fread(&pixel.b, sizeof(uint8_t), 1, img)
        ){
            if(x == 0){
                pixel.g = (uint8_t)i;
            }
            if(x != 1) x++;
            if(i > 1){
                pixel.r = (uint8_t)str[j];
                i--; j++;
            }
            fwrite(&pixel.r, sizeof(uint8_t), 1, imgOutput);
            fwrite(&pixel.g, sizeof(uint8_t), 1, imgOutput);
            fwrite(&pixel.b, sizeof(uint8_t), 1, imgOutput);
        } printf("Data hidden in image!");
    } else if(argc == 2) {
        FILE * img = fopen(argv[1], "rb");
        uint8_t header[METADATA];
        struct rgb pixel;
        fread(header, sizeof(uint8_t), METADATA, img);
        int i = 0;
        int x = 0;
        printf("DATA : ");
        while(
            fread(&pixel.r, sizeof(uint8_t), 1, img) &&
            fread(&pixel.g, sizeof(uint8_t), 1, img) &&
            fread(&pixel.b, sizeof(uint8_t), 1, img)
        ){
             if(x == 0){
                i = (int)pixel.g - 1;
            }
            if(x != 1) x++;
            if(i > 1){
                printf("%c", pixel.r);
                i--; 
            }
        }
    } else {
        printf("Usage : hideImg [Image path (PNG)] [Text you want to hide]\n");
    }
    return 0;
}
