/*
Photopia/ an Image processing Assignment

repo link :https://github.com/shahdsadekeg-prog/CS213_Assignment1_Photopia.git

Team Details:

SECTION: S11, S12

Name/ Yasmin Mohamed,  ID/20250733

filter 4 Add Frame
filter 8 Resize Image


Name/ Salma Mohamed,  ID/20250291

filter 1 Grayscale
filter 5 Horizontal & Vertical flip


Name/ Fatma Wael,  ID/20250465

filter 3 Invert Image
filter 7 Darken & Lighten Image brightness


Name/ Shahd Ahmed,  ID/20250323

filter 2 Black & White
filter 10 Detect Image Edges

*/





#include <iostream>
#include <string>
#include <cmath>
#include <algorithm>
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


void applyFlipVH(Image& image, bool horizontal) {
	if (horizontal) {
		for (int i = 0; i < image.width / 2; ++i) {
			for (int j = 0; j < image.height; ++j) {
				for (int k = 0; k < 3; ++k) {
					swap(image(i, j, k), image(image.width - 1 - i, j, k));
				}
			}
		}
	}
	else {
		for (int i = 0; i < image.width; ++i) {
			for (int j = 0; j < image.height / 2; ++j) {
				for (int k = 0; k < 3; ++k) {
					swap(image(i, j, k), image(i, image.height - 1 - j, k));
				}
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
void brightness(Image& img, bool lighten, float pre) {
	float num = pre / 100.0f;
	int B;
	for (int i = 0; i < img.width; i++) {
		for (int j = 0; j < img.height; j++) {
			for (int k = 0; k < 3; k++) {
				if (lighten)
				{
					B = img(i, j, k) + (255 - img(i, j, k)) * num;

					if (B > 255) B = 255;

				}
				else
				{
					B = img(i, j, k) * (1.0F - num);
					if (B < 0) B = 0;


				}
				img(i, j, k) = B;
			}
		}

	}
}


void addframe4(Image& filename1, int borderthickness, unsigned char red, unsigned char green, unsigned char blue, char borderstyle, unsigned char red2 = 0, unsigned char green2 = 0, unsigned char blue2 = 0) {
	int newwidth = filename1.width + 2 * borderthickness;
	int newheight = filename1.height + 2 * borderthickness;
	int channel = filename1.channels;

	Image framedimage(newwidth, newheight);
	unsigned char framecolor[3] = { red, green, blue };
	unsigned char framecolor2[3] = { red2, green2, blue2 };

	int innerthickness = borderthickness / 3;
	if (innerthickness < 3) innerthickness = 3;

	for (int i = 0; i < newwidth; i++) {
		for (int j = 0; j < newheight; j++) {

			bool isborder = (i < borderthickness || i >= newwidth - borderthickness ||
				j < borderthickness || j >= newheight - borderthickness);

			for (int k = 0; k < channel; k++) {
				if (isborder) {
					if (borderstyle == 'b') {
						bool isinner = (i >= borderthickness - innerthickness && i < newwidth - borderthickness + innerthickness) &&
							(j >= borderthickness - innerthickness && j < newheight - borderthickness + innerthickness);

						if (isinner) {
							framedimage(i, j, k) = framecolor2[k % 3];
						}
						else {
							framedimage(i, j, k) = framecolor[k % 3];
						}
					}
					else {
						framedimage(i, j, k) = framecolor[k % 3];
					}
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

void resize(Image& input, int newwidth, int newheight) {

	int channels = input.channels;
	Image resizedimg(newwidth, newheight);
	resizedimg.channels = channels;

	int ynew, xnew;
	for (ynew = 0; ynew < newheight; ynew++) {
		for (xnew = 0; xnew < newwidth; xnew++) {
			float origy = (ynew + 0.5f) * input.height / newheight - 0.5f;
			float origx = (xnew + 0.5f) * input.width / newwidth - 0.5f;

			int x0 = static_cast<int>(round(origx));
			int y0 = static_cast<int>(round(origy));

			x0 = max(0, min(x0, input.width - 1));
			y0 = max(0, min(y0, input.height - 1));

			for (int c = 0; c < channels; c++) {
				resizedimg(xnew, ynew, c) = input(x0, y0, c);
			}
		}
	}
	input = resizedimg;
}
void crop(Image& inout_image, int x, int y, int w, int h) {
	if (x + w > inout_image.width) {
		w = inout_image.width - x;
	}
	if (y + h > inout_image.height) {
		h = inout_image.height - y;
	}
	Image croppedImg(w, h);
	for (int i = 0; i < w; i++) {
		for (int j = 0; j < h; j++) {
			for (int k = 0; k < inout_image.channels; k++) {
				croppedImg(i, j, k) = inout_image(i + x, j + y, k);

			}
		}
	}
		inout_image = croppedImg;
}





string currentName;

Image upload() {

	Image upa;
	string filename1;
	int Filter;

	cout << "Enter the ImageName.extension (.png , .bmp , .jpg , .jpeg , .tga ): ";
	while (true)
	{
		getline(cin, filename1);
		try
		{
			if (upa.loadNewImage(filename1))
			{
				cout << "Your Image had been uploaded successfully!" << endl;
				currentName = filename1;
				break;
			}
		}
		catch (const invalid_argument&)
		{
			cout << "Please check the filename or extension and try again." << '\n';
		}
	}
	return upa;
}

void save(Image& inout_image) {
	char choice;

	while (true) {
		cout << "\na. Overwrite the existing image?\nb. Save as a new image?: ";
		cin >> choice;
		cin.ignore();

		try {

			if (choice != 'a' && choice != 'b') {
				throw invalid_argument("Invalid choice! Please choose 'a' or 'b'.");
			}

			if (choice == 'a') {
				inout_image.saveImage(currentName);
				cout << "\nYour Image has Replaced the Original Successfully!\n";
				system(("start " + currentName).c_str());
				break;
			}
			else if (choice == 'b') {
				cout << "Enter the NewImageName.extension (.png, .bmp, .jpg, .jpeg, .tga): ";
				string newName;

				while (true) {
					getline(cin, newName);
					try
					{
						if (inout_image.saveImage(newName)) {
							currentName = newName;
							cout << "\nYour Image has been Saved Successfully!\n";
							system(("start " + currentName).c_str());
							break;
						}
					}
					catch (const invalid_argument&)
					{
						cout << "Failed to Save Your Image...\nPlease enter the filename correctly: ";
					}
				}
				break;
			}
		}
		catch (const invalid_argument&) {
			cout << "Invalid choice. Please enter 'a' or 'b' only.\n";
		}
	}
}
void purpleFilter(Image& inout_image) {
	for (int i = 0; i < inout_image.width; i++){
		for (int j = 0; j < inout_image.height; j++){
			int R = inout_image(i, j, 0);
			int G = inout_image(i, j, 1);
			int B = inout_image(i, j, 2);

			int newR = std::clamp(static_cast<int>(R * 1.2), 0, 255);
			int newG = std::clamp(static_cast<int>(G * 0.8), 0, 255);
			int newB = std::clamp(static_cast<int>(B * 1.25), 0, 255);

			inout_image(i, j, 0) = newR;
			inout_image(i, j, 1) = newG;
			inout_image(i, j, 2) = newB;



		}

	}
}

void Menu() {
	Image inout_image;
	string Filter;
	inout_image = upload();
	Image Original = inout_image;
	bool image_uploaded;
	bool Exit = false;
	bool Save = false;
	bool filter_applied = false;

	do
	{
		cout << "\n=====================================\n";
		cout << "         PHOTOPIA MAIN MENU          \n";
		cout << "=====================================\n";
		cout << "Choose from filters below: \n";
		cout << "1. Grayscale \n";
		cout << "2. Black & White \n";
		cout << "3. Invert \n";
		cout << "4. Frame \n";
		cout << "5. Flip \n";
		cout << "7. Brightness \n";
		cout << "8. Resize \n";
		cout << "10. Lining \n";
		cout << "11. crop \n";
		cout << "15. purpleFilter \n";


		if (filter_applied) {
			cout << "-------------------------------------\n";
			cout << " Type '+' to Upload a new file...\n";

		}
		cout << "=====================================\n";

		while (true)
		{
			cout << "Enter your choice: ";
			cin >> Filter;
			cin.ignore();


			try
			{

				if (!filter_applied && Filter == "+") {
					throw invalid_argument("Invalid option! You are already on a new image.");
				}

				if (Filter != "0" && Filter != "0.1" && Filter != "0.2" &&
					Filter != "1" && Filter != "2" && Filter != "3" &&
					Filter != "4" && Filter != "5" && Filter != "7" &&
					Filter != "8" && Filter != "10"&& Filter != "11" && Filter != "15" && Filter != "+")
				{

					throw invalid_argument("Invalid option! The input does not exist.");
				}
				if (Filter == "+") {

					cout << "\n--- Uploading New Image ---\n";
					inout_image = upload();
					filter_applied = false;
					break;
				}

				if (Filter == "0")
				{
					save(inout_image);
				}
				else if (Filter == "0.1") {
					save(inout_image);
					cout << "\nExiting Photopia... Goodbye!\n";
					Exit = true;
				}
				else if (Filter == "0.2") {
					cout << "\nExiting without saving changes... Goodbye!\n";
					Exit = true;
				}
				else if (Filter == "2")
				{
					BlackAndWhiteFilter(inout_image);
					cout << "\n-> Black & White filter has been applied successfully!\n";
					filter_applied = true;
				}
				else if (Filter == "10")
				{
					ImageLiningFilter(inout_image);
					cout << "\n-> Image Lining filter has been applied successfully!\n";
					filter_applied = true;
				}

				else if (Filter == "3")
				{
					invertFilter(inout_image);
					cout << "\n-> Image Invert filter has been applied successfully!\n";
					filter_applied = true;
				}
				else if (Filter == "5")
				{
					char subchoice;

					cout << "\n=== Flip Settings ===\n";
					while (true) {
						cout << "a. Horizontal?\nOr\nb. Vertical? : ";
						cin >> subchoice;
						cin.ignore();

						try {
							if (subchoice != 'a' && subchoice != 'b') {
								throw invalid_argument("Invalid choice! Please choose 'a' or 'b'.");
							}

							if (subchoice == 'a')
							{
								applyFlipVH(inout_image, true);
								cout << "\n-> Horizontal Flip has been applied successfully!\n";
								filter_applied = true;
							}
							else if (subchoice == 'b')
							{
								applyFlipVH(inout_image, false);
								cout << "\n-> Vertical Flip has been applied successfully!\n";
								filter_applied = true;
							}
							break;
						}
						catch (const invalid_argument&) {
							cout << "Choice not found. Please try again:\n\n";
						}
					}
				}
				else if (Filter == "1")
				{
					applyGrayscale(inout_image);
					cout << "\n-> Grayscale filter has been applied successfully!\n";
					filter_applied = true;
				}

				else if (Filter == "7")
				{

					char subchoice;
					float pre;

					cout << "\n=== Brightness Settings ===\n";

					while (true) {
						cout << "a. Lighten?\nOr\nb. Darken? : ";
						cin >> subchoice;
						cin.ignore();

						try {
							if (subchoice != 'a' && subchoice != 'b') {
								throw invalid_argument("Invalid choice! Please choose 'a' or 'b'.");
							}
							cout << "Enter brightness percentage (0-100): ";
							cin >> pre;
							cin.ignore();

							if (pre < 0 || pre > 100) {
								throw invalid_argument("Precentage must be between 0 & 100.");
							}

							if (subchoice == 'a')
							{
								brightness(inout_image, true, pre);
								cout << "\n-> Your Image has been Lightened successfully!\n";
								filter_applied = true;
							}
							else if (subchoice == 'b')
							{
								brightness(inout_image, false, pre);
								cout << "\n-> Your Image has been Darkened successfully!\n";
								filter_applied = true;
							}
							break;
						}
						catch (const invalid_argument&) {
							cout << "Choice not found. Please try again:\n\n";
						}
					}
				}
				else if (Filter == "4")
				{
					int borderThickness;
					char borderStyle;
					int red = 0, green = 0, blue = 0;
					int red2 = 0, green2 = 0, blue2 = 0;


					cout << "\n=== Frame Settings ===\n";
					while (true) {
						cout << "a. Simple?\nOr\nb. Double? : ";
						cin >> borderStyle;

						try {
							if (borderStyle != 'a' && borderStyle != 'b') {
								throw invalid_argument("Invalid choice! Please choose 'a' or 'b'.");
							}
							break;
						}
						catch (const invalid_argument&) {
							cout << "Choice not found. Please try again:\n\n";
						}
					}

					cout << "Enter border thickness (in pixels 10, 20, ...): ";
					cin >> borderThickness;

					cout << "\nChoose border color:\n";
					cout << "Enter Red value (0-255): ";
					cin >> red;
					cout << "Enter Green value (0-255): ";
					cin >> green;
					cout << "Enter Blue value (0-255): ";
					cin >> blue;

					if (borderStyle == 'b') {
						cout << "\nChoose inner border color:\n";
						cout << "Enter Red value (0-255): ";
						cin >> red2;
						cout << "Enter Green value (0-255): ";
						cin >> green2;
						cout << "Enter Blue value (0-255): ";
						cin >> blue2;
					}

					cin.ignore();
					addframe4(inout_image, borderThickness, red, green, blue, borderStyle, red2, green2, blue2);
					cout << "\n-> Frame added successfully!\n";
					filter_applied = true;
				}
				else if (Filter == "8")
				{

					int newwidth, newheight;

					cout << "\n=== Resize Settings ===\n";

					cout << "Original Image Size: " << inout_image.width << " x " << inout_image.height << "\n";
					cout << "Enter the new width: ";
					cin >> newwidth;

					cout << "Enter the new height: ";
					cin >> newheight;

					cin.ignore();

					resize(inout_image, newwidth, newheight);
					cout << "\n-> Your Image has been Resized successfully!\n";
					filter_applied = true;
				}
				break;

			}
			catch (const invalid_argument&)
			{
				cout << "Choice not found.Please try again: " << '\n';
			}
		}
		 if (Filter == "11") {
			int x, y, w, h;
			cout << "Enter starting point x and y:";
			cin >> x >> y;
			cout << "Enter crop dimensions w and h:";
			cin >> w >> h;
			try{
				if (x < 0 || y < 0 || x >= inout_image.width || y >= inout_image.height || w <= 0 || h <= 0) {
					throw invalid_argument( "Invalid starting point or dimensions ");
				}
			crop(inout_image, x, y, w, h);
			cout << "\n-> crop filter has been applied successfully!\n";
			filter_applied = true;
			}
			catch (const invalid_argument& ) 
			{
				cout << " Choice not found. please try again: " << '\n';
			}
		}
		 if (Filter == "15")
		 {
			 purpleFilter(inout_image);
				 cout << "\n-> purpleFilter has been applied successfully!\n";
				 filter_applied = true;
		 }

		if (Filter == "+") continue;

		string saveChoice;
		cout << "\n=====================================\n";
		cout << "          SAVE & EXIT MENU           \n";
		cout << "=====================================\n";
		cout << "0.   ** Save current changes & Continue editing **\n";
		cout << "0.1. ** Save Changes & Exit **\n";
		cout << "0.2. ** Exit WITHOUT saving **\n";
		cout << "0.3.  ** Continue without saving **\n";
		cout << "=====================================\n";

		while (true)
		{
			cout << "Enter your choice: ";
			cin >> saveChoice;
			cin.ignore();

			try
			{
				if (saveChoice != "0" && saveChoice != "0.1" && saveChoice != "0.2" && saveChoice != "0.3") {
					throw invalid_argument("Invalid option!");
				}

				if (saveChoice == "0")
				{
					save(inout_image);
					cout << "\n-> Your progress has been verified & saved successfully!\n";
					cout << "-> Returning to main filter menu...\n";
					break;
				}
				else if (saveChoice == "0.1")
				{
					save(inout_image);
					cout << "\nExiting Photopia... Goodbye!\n";
					Exit = true;
					break;
				}
				else if (saveChoice == "0.2")
				{
					cout << "\nExiting without saving changes... Goodbye!\n";
					Exit = true;
					break;
				}
				else if (saveChoice == "0.3") {
					inout_image = Original;
					cout << "\n-> The changes has been discard successfully!\n ";
					cout << "-> Returning to main filter menu...\n";
					break;

				}
			}
			catch (const invalid_argument&)
			{
				cout << "Choice not found. Please try again: \n";
			}
		}
	} while (Exit == false);

}

int main()
{
	Menu();
	return 0;

}