#include <iostream>
#include <string>
#include <cmath>
#include "Image_Class.h"

            using namespace std;

           
            void applyGrayscale(Image& im) {
                for (int i = 0; i < im.width; ++i) {
                    for (int j = 0; j < im.height; ++j) {
                        unsigned int avg = 0;
                        for (int k = 0; k < 3; ++k) {
                            avg += im(i, j, k);
                        }
                        avg /= 3;

                        im(i, j, 0) = avg;
                        im(i, j, 1) = avg;
                        im(i, j, 2) = avg;
                    }
                }
            } 

            
            void applyHFlip(Image& image) {
                for (int i = 0; i < image.width / 2; ++i) {
                    for (int j = 0; j < image.height; ++j) {
                        for (int k = 0; k < 3; ++k) {
                            swap(image(i, j, k), image(image.width - 1 - i, j, k));
                        }
                    }
                }
            }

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

				if (AI >= 127) {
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

			if (abs(inout_image(i, j, 0) - inout_image(i + 1, j, 0)) > 50 || abs(inout_image(i, j, 0) - inout_image(i, j + 1, 0)) > 50) {
				
				for (int k = 0; k < 3; ++k) {
					new_image(i, j, k) = 0;
				}
			}
		}
	}
	inout_image = new_image;
}


void invertFilter(Image& img) {
	
	for (int i = 0; i < img.width; i++) {
		
		for (int j = 0; j < img.height; j++) {
			
			for (int k = 0; k < 3; k++) {
				img(i, j, k) = 255 - img(i, j, k);

			}

		}

	}
}
void brightness(Image& img, bool lighten) {
	for (int i = 0; i < img.width; i++) {
		for (int j = 0; j < img.height; j++) {
			for (int k = 0; k < 3; k++) {
				if (lighten)
				{
					img(i, j, k) = img(i, j, k) + (255 - img(i, j, k)) / 2;
				}
				else
				{
					img(i, j, k) = img(i, j, k) / 2;
				}
			}
		}

	}
}

void addframe4(Image& filename1, int borderthickness, unsigned char red, unsigned char green, unsigned char blue) {
	int newwidth = filename1.width + 2 * borderthickness;
	int newheight = filename1.height + 2 * borderthickness;
	int channel = filename1.channels;

	Image framedimage(newwidth, newheight);
	unsigned char framecolor[3] = { red, green, blue };

	for (int i = 0; i < newwidth; i++) {
		
		for (int j = 0; j < newheight; j++) {
			bool isborder = (i < borderthickness || i >= newwidth - borderthickness || j < borderthickness || j >= newheight - borderthickness);
			
			for (int k = 0; k < channel; k++) {
				if (isborder) {
					framedimage(i, j, k) = framecolor[min(k, 2)];
				}
				else {
					int ogi = i - borderthickness;
					int ogj = j - borderthickness;
					framedimage(i, j, k) = filename1(ogi, ogj, k);
				}
			}
		}
	}
	filename1 = framedimage;
}

int main()
{
	string filename1, filename2;
	int Filter;

	cout << "Input the image to be edited: ";
	getline(cin, filename1);

	Image inout_image(filename1);

	cout << "Choose from filters above: \n";
	cout << "1. Grayscale \n";
	cout << "2. Black & White \n";
	cout << "3. invert image \n";
	cout << "4. Border \n";
	cout << "5. Flip \n";
	cout << "7. brightness \n";
	cout << "10. Lining \n";
	cout << "Enter your choice: ";

	cin >> Filter;
	cin.ignore();

	if (Filter == 2) {
		BlackAndWhiteFilter(inout_image);
	}
	else if (Filter == 10) {
		ImageLiningFilter(inout_image);
	}

	else if (Filter == 3) {
		invertFilter(inout_image);
	}
	else if (Filter == 5) {
		applyHFlip(inout_image);
	}
	else if (Filter == 1) {
		applyGrayscale(inout_image);
	}
	else if (Filter == 7) {
		int subchoice;
		cout << "1.lighten\n2.darken\nchoose (1 or 2): ";
		cin >> subchoice;
		cin.ignore();

		if (subchoice == 1)
		{
			brightness(inout_image, true);
		}
		else if (subchoice == 2)
		{
			brightness(inout_image, false);
		}
	}
	else if (Filter == 4) {
		int borderThickness;
		int red = 0, green = 0, blue = 0;
		int colorChoice;

		cout << "\n=== Fram Settings ===\n";

		cout << "Enter border thickness (in pixels 10, 20, ...): ";
		cin >> borderThickness;

		cout << "Choose border color: ";
		cout << "Enter Red value (0-255): ";
		cin >> red;
		cout << "Enter Green value (0-255): ";
		cin >> green;
		cout << "Enter Blue value (0-255): ";
		cin >> blue;
		
		cin.ignore();
		addframe4(inout_image, borderThickness, red, green, blue);

	}

	cout << "Save your image by a new name with yor desired format: ";
	getline(cin, filename2);
	
	inout_image.saveImage(filename2);
	system(("start " + filename2).c_str());

	return 0;
    }
