/************************************************************************
**
** NAME:        steganography.c
**
** DESCRIPTION: CS61C Fall 2020 Project 1
**
** AUTHOR:      Dan Garcia  -  University of California at Berkeley
**              Copyright (C) Dan Garcia, 2020. All rights reserved.
**				Justin Yokota - Starter Code
**				YOUR NAME HERE
**
** DATE:        2020-08-23
**
**************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include "imageloader.h"

//Determines what color the cell at the given row/col should be. This should not affect Image, and should allocate space for a new Color.
Color *evaluateOnePixel(Image *image, int row, int col) {
	Color *color = malloc(sizeof(Color));
	int px = image->image[row][col].B;
	if (px % 2 == 0) {
		color->R = 0;
		color->G = 0;
		color->B = 0;
	} else {
		color->R = 255;
		color->G = 255;
		color->B = 255;

	}
	return color;
}

//Given an image, creates a new image extracting the LSB of the B channel.
Image *steganography(Image *image)
{
	Image *img = malloc(sizeof(Image));
	img->cols = image->cols;
	img->rows = image->rows;

	img->image = malloc(img->rows * sizeof(Color *));
	for (int i = 0; i < img->rows; i++) {
		img->image[i] = malloc(img->cols * sizeof(Color));
	}

	for (int i = 0; i < img->rows; i++) {
		for (int j = 0; j < img->cols; j++) {
			Color *c = evaluateOnePixel(image, i, j);

			img->image[i][j] = *c;

			free(c);

		}
	}
	return img;


}

/*
Loads a file of ppm P3 format from a file, and prints to stdout (e.g. with printf) a new image, 
where each pixel is black if the LSB of the B channel is 0, 
and white if the LSB of the B channel is 1.

argc stores the number of arguments.
argv stores a list of arguments. Here is the expected input:
argv[0] will store the name of the program (this happens automatically).
argv[1] should contain a filename, containing a file of ppm P3 format (not necessarily with .ppm file extension).
If the input is not correct, a malloc fails, or any other error occurs, you should exit with code -1.
Otherwise, you should return from main with code 0.
Make sure to free all memory before returning!
*/
void processCLI(int argc, char **argv, char **filename)
{
	if (argc != 2) {
		printf("usage: %s filename\n",argv[0]);
		printf("filename is an ASCII PPM file (type P3) with maximum value 255.\n");
		exit(-1);
	}
	*filename = argv[1];
}

int main(int argc, char **argv)
{

	char *filename;
	processCLI(argc,argv,&filename);
	Image *image = readData(filename);
	Image *h = steganography(image);
	writeData(h);

	freeImage(image);
	freeImage(h);
}
