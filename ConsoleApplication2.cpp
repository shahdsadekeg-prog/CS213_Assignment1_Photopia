
#include <iostream>
#include "Image_Class.h"
<<<<<<< HEAD
#include <algorithm>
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

            int main() {
                string filename;
                cout << "Pls enter image name: ";
                cin >> filename;
                Image image(filename); 

                
       
                image.saveImage(filename);
                system(filename.c_str());
                cout << "Choose from filters above: \n";
                cout << "2. Black & White \n";
                cout << "10. Image Lining \n";

                int Filter;
                cin >> Filter;
                cin.ignore();

                if (Filter == 2) {
                    applyHFlip(image);
                }
                return 0;
            }
=======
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

<<<<<<< HEAD


=======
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
>>>>>>> 7a79e7a96b4bf8264b0f9c2975c56a7b68befa37

int main()
{
	string filename1, filename2;
	int Filter;

	cout << "Input the image to be edited: ";
	getline(cin, filename1);

	Image inout_image(filename1);

	cout << "Choose from filters above: \n";
	cout << "2. Black & White \n";
	cout << "3. invert image \n";
	cout << "7. brightness image \n";
	cout << "10. Image Lining \n";
	cout << "Enter your choice: ";

	cin >> Filter;
	cin.ignore();

	if (Filter == 2) {
		BlackAndWhiteFilter(inout_image);
	}
<<<<<<< HEAD
	else if (Filter == 10) {
		ImageLiningFilter(inout_image);
	}
	

=======
	else if (Filter == 3) {
		invertFilter(inout_image);
	}
	else if (Filter == 7) {
		int subchoice;
		cout << "1.lighten\n2.darken\nchoose (1 or 2): ";
		cin >> subchoice;
>>>>>>> 7a79e7a96b4bf8264b0f9c2975c56a7b68befa37

		if (subchoice == 1)
		{
			brightness(inout_image, true);
		}
		else if (subchoice == 2)
		{
			brightness(inout_image, false);
		}
	}
	cout << "Save your image by a new name with yor desired format: ";
	cin >> filename2;
	
	inout_image.saveImage(filename2);
	system(filename2.c_str());

	return 0;
    }
>>>>>>> d5e2540aff99c28beb77d1af72df8a9d57d0f55d
