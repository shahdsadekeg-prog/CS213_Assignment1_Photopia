
#include <iostream>
#include "Image_Class.h"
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