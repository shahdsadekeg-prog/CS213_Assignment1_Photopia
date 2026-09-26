#include <iostream>
#include "Image_Class.h"
#include <string>
using namespace std;

void BlackAndWhiteFilter(Image& inout_image)
{

	for (int i = 0; i < inout_image.width; ++i)
	{
		for (int j = 0; j < inout_image.height; ++j)
		{
			for (int k = 0; k < 3; ++k)
			{
				int R = inout_image(i, j, 0);
				int G = inout_image(i, j, 1);
				int B = inout_image(i, j, 2);
				int AI = (R + G + B) / 3;

				if (AI >= 100) {
					inout_image(i, j, k) = 255;
				}
				else if (AI <= 128) {
					inout_image(i, j, k) = 0;
				}
			}
		}
	}
}
void ImageLiningFilter(Image& inout_image)
{
	Image new_image(inout_image.width, inout_image.height);

	for (int i = 0; i < inout_image.width; ++i) {

		for (int j = 0; j < inout_image.height; ++j) {
			unsigned  int avg = 0;

			for (int k = 0; k < 3; ++k) {

				int R = inout_image(i, j, 0);
				int G = inout_image(i, j, 1);
				int B = inout_image(i, j, 2);
				int AI = (R + G + B) / 3;

				inout_image(i, j, 0) = AI;
				inout_image(i, j, 1) = AI;
				inout_image(i, j, 2) = AI;


				new_image(i, j, k) = 255;
			}
		}
	}
	for (int i = 0; i < inout_image.width - 1; ++i) {

		for (int j = 0; j < inout_image.height - 1; ++j) {

			for (int k = 0; k < 3; ++k) {

				if (abs(inout_image(i, j, 0) - inout_image(i+1, j, 0)) > 50) {
					new_image(i, j, k) = 0;
				}
				
			}
		}
	}
}




int main()
{
	string filename1, filename2;
	int Filter;

	cout << "Input the image to be edited: ";
	getline(cin, filename1);

	Image inout_image(filename1);

	cout << "Choose from filters above: \n";
	cout << "2. Black & White \n";
	cout << "10. Image Lining \n";

	cin >> Filter;
	cin.ignore();

	if (Filter == 2) {
		BlackAndWhiteFilter(inout_image);
	}
	else if (Filter == 10) {
		ImageLiningFilter(inout_image);
	}
	


	cout << "Save your image by a new name with yor desired format: ";
	getline(cin, filename2);
	
	inout_image.saveImage(filename2);
	system(filename2.c_str());

	return 0;
}
