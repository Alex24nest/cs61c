/************************************************************************
**
** NAME:        imageloader.c
**
** DESCRIPTION: CS61C Fall 2020 Project 1
**
** AUTHOR:      Dan Garcia  -  University of California at Berkeley
**              Copyright (C) Dan Garcia, 2020. All rights reserved.
**              Justin Yokota - Starter Code
**				YOUR NAME HERE
**
**
** DATE:        2020-08-15
**
**************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <string.h>
#include "imageloader.h"

//Opens a .ppm P3 image file, and constructs an Image object. 
//You may find the function fscanf useful.
//Make sure that you close the file with fclose before returning.
Image *readData(char *filename) {
	FILE *fp = fopen(filename, "r");

	char format[3];
	fscanf(fp, "%s", format);

	int rows, cols;
	fscanf(fp, "%u %u\n", &cols, &rows);

	Image *image = malloc(sizeof(Image));
	image->rows = rows;
	image->cols = cols;

	int maxVal;
	fscanf(fp, "%d", &maxVal);

	image->image = malloc(rows * sizeof(Color *));

	for (int i = 0; i < rows; i++) {
		image->image[i] = malloc(cols * sizeof(Color));
	}

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			int r, g, b;
			fscanf(fp, "%d %d %d\n", &r, &g, &b);

			image->image[i][j].R = r;
			image->image[i][j].G = g;
			image->image[i][j].B = b;
		}
	}

	fclose(fp);

	return image;


}

//Given an image, prints to stdout (e.g. with printf) a .ppm P3 file with the image's data.
void writeData(Image *image)
{
	printf("P3\n");
	printf("%u %u\n", image->cols, image->rows);
	printf("255\n");

	for (int i = 0; i < image->rows; i++) {
		for (int j = 0; j < image->cols; j++) {
			printf("%3d %3d %3d", image->image[i][j].R, image->image[i][j].G, image->image[i][j].B);

			if (j < image->cols - 1) {
				printf("   ");
			}
		}
		printf("\n");
	}
}

//Frees an image
void freeImage(Image *image)
{
	for (int i = 0; i < image->rows; i++) {
		free(image->image[i]);
	}
	free(image->image);

	free(image);
}