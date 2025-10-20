// OpenCVApplication.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include "common.h"
#include <opencv2/core/utils/logger.hpp>
#include <queue>
#include <random>

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <opencv2/opencv.hpp>
using namespace std;


default_random_engine gen;
uniform_int_distribution<int> d(0, 255);

wchar_t* projectPath;

void testOpenImage()
{
	char fname[MAX_PATH];
	while (openFileDlg(fname))
	{
		Mat src;
		src = imread(fname);
		imshow("image", src);
		waitKey();
	}
}

void testOpenImagesFld()
{
	char folderName[MAX_PATH];
	if (openFolderDlg(folderName) == 0)
		return;
	char fname[MAX_PATH];
	FileGetter fg(folderName, "bmp");
	while (fg.getNextAbsFile(fname))
	{
		Mat src;
		src = imread(fname);
		imshow(fg.getFoundFileName(), src);
		if (waitKey() == 27) //ESC pressed
			break;
	}
}

void testImageOpenAndSave()
{
	_wchdir(projectPath);

	Mat src, dst;

	src = imread("Images/Lena_24bits.bmp", IMREAD_COLOR);	// Read the image

	if (!src.data)	// Check for invalid input
	{
		printf("Could not open or find the image\n");
		return;
	}

	// Get the image resolution
	Size src_size = Size(src.cols, src.rows);

	// Display window
	const char* WIN_SRC = "Src"; //window for the source image
	namedWindow(WIN_SRC, WINDOW_AUTOSIZE);
	moveWindow(WIN_SRC, 0, 0);

	const char* WIN_DST = "Dst"; //window for the destination (processed) image
	namedWindow(WIN_DST, WINDOW_AUTOSIZE);
	moveWindow(WIN_DST, src_size.width + 10, 0);

	cvtColor(src, dst, COLOR_BGR2GRAY); //converts the source image to a grayscale one

	imwrite("Images/Lena_24bits_gray.bmp", dst); //writes the destination to file

	imshow(WIN_SRC, src);
	imshow(WIN_DST, dst);

	waitKey(0);
}

void testNegativeImage()
{
	char fname[MAX_PATH];
	while (openFileDlg(fname))
	{
		double t = (double)getTickCount(); // Get the current time [s]

		Mat src = imread(fname, IMREAD_GRAYSCALE);
		int height = src.rows;
		int width = src.cols;
		Mat dst = Mat(height, width, CV_8UC1);
		// Accessing individual pixels in an 8 bits/pixel image
		// Inefficient way -> slow
		for (int i = 0; i < height; i++)
		{
			for (int j = 0; j < width; j++)
			{
				uchar val = src.at<uchar>(i, j);
				uchar neg = 255 - val;
				dst.at<uchar>(i, j) = neg;
			}
		}

		// Get the current time again and compute the time difference [s]
		t = ((double)getTickCount() - t) / getTickFrequency();
		// Print (in the console window) the processing time in [ms] 
		printf("Time = %.3f [ms]\n", t * 1000);

		imshow("input image", src);
		imshow("negative image", dst);
		waitKey();
	}
}

void testNegativeImageFast()
{
	char fname[MAX_PATH];
	while (openFileDlg(fname))
	{
		Mat src = imread(fname, IMREAD_GRAYSCALE);
		int height = src.rows;
		int width = src.cols;
		Mat dst = src.clone();

		double t = (double)getTickCount(); // Get the current time [s]

		// The fastest approach of accessing the pixels -> using pointers
		uchar* lpSrc = src.data;
		uchar* lpDst = dst.data;
		int w = (int)src.step; // no dword alignment is done !!!
		for (int i = 0; i < height; i++)
			for (int j = 0; j < width; j++) {
				uchar val = lpSrc[i * w + j];
				lpDst[i * w + j] = 255 - val;
			}

		// Get the current time again and compute the time difference [s]
		t = ((double)getTickCount() - t) / getTickFrequency();
		// Print (in the console window) the processing time in [ms] 
		printf("Time = %.3f [ms]\n", t * 1000);

		imshow("input image", src);
		imshow("negative image", dst);
		waitKey();
	}
}

void negative_image() {
	Mat img = imread("Images/cameraman.bmp",
		IMREAD_GRAYSCALE);

	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			img.at<uchar>(i, j) = 255 - img.at<uchar>(i, j);
		}
	}
	imshow("negative image", img);
	waitKey(0);
}

void nivelGriFactorAditiv() {
	Mat img = imread("Images/cameraman.bmp",
		IMREAD_GRAYSCALE);

	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			img.at<uchar>(i, j) += 221;
			if (img.at<uchar>(i, j) > 255) {
				img.at<uchar>(i, j) = 255;
			}
			else if (img.at<uchar>(i, j) < 0) {
				img.at<uchar>(i, j) = 0;
			}
		}
	}
	imshow("nivelGriFactorAditiv", img);
	waitKey(0);
}

void nivelGriFactorMultiplicativ() {
	Mat img = imread("Images/cameraman.bmp",
		IMREAD_GRAYSCALE);

	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			img.at<uchar>(i, j) *= 5;
			if (img.at<uchar>(i, j) > 255) {
				img.at<uchar>(i, j) = 255;
			}
			else if (img.at<uchar>(i, j) < 0) {
				img.at<uchar>(i, j) = 0;
			}
		}
	}
	imshow("nivelGriFactorMultiplicativ", img);
	waitKey(0);
	imwrite("Images/cameraman2.bmp", img);

}

void imagineColorARVG() {
	Mat img(256, 256, CV_8UC3);
	Vec3b red = Vec3b(0, 0, 255);
	Vec3b white = Vec3b(255, 255, 255);
	Vec3b green = Vec3b(0, 255, 0);
	Vec3b yellow = Vec3b(0, 255, 255);
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			if (i < 128 && j < 128) {
				img.at< Vec3b>(i, j) = white;
			}
			else if (i >= 128 && j < 128) {
				img.at< Vec3b>(i, j) = green;
			}
			else if (i < 128 && j >= 128) {
				img.at< Vec3b>(i, j) = red;
			}
			else {
				img.at< Vec3b>(i, j) = yellow;
			}
		}
	}

	imshow("imagineColor", img);
	waitKey(0);
}

void oglindireImagine() {

	Mat img2 = imread("Images/cameraman.bmp",
		IMREAD_GRAYSCALE);
	Mat img = Mat(img2.rows, img2.cols, CV_8UC1);
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			img.at<uchar>(i, j) = img2.at<uchar>(i, img2.cols - 1 - j);

		}
	}
	imshow("destinatie", img);
	imshow("sursa", img2);
	waitKey(0);
}

void oglindireImagineJos() {

	Mat img2 = imread("Images/cameraman.bmp", IMREAD_GRAYSCALE);
	Mat img = Mat(img2.rows, img2.cols, CV_8UC1);
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			img.at<uchar>(i, j) = img2.at<uchar>(img2.rows - 1 - i, j);

		}
	}
	imshow("destinatie", img);
	imshow("sursa", img2);
	waitKey(0);
}

void oglindireImagineColor() {
	Mat img2 = imread("Images/flowers_24bits.bmp", IMREAD_COLOR);
	Mat img = Mat(img2.rows, img2.cols, CV_8UC3);
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			img.at<Vec3b>(i, j) = img2.at<Vec3b>(img2.rows - 1 - i, j);

		}
	}
	imshow("destinatie", img);
	imshow("sursa", img2);
	waitKey(0);

}

void imagineDescompusa() {
	Mat img = imread("Images/flowers_24bits.bmp", IMREAD_COLOR);
	Mat imgBlue = Mat(img.rows, img.cols, CV_8UC1);
	Mat imgGreen = Mat(img.rows, img.cols, CV_8UC1);
	Mat imgRed = Mat(img.rows, img.cols, CV_8UC1);
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			imgBlue.at<uchar>(i, j) = img.at<Vec3b>(i, j)[0];
			imgGreen.at<uchar>(i, j) = img.at<Vec3b>(i, j)[1];
			imgRed.at<uchar>(i, j) = img.at<Vec3b>(i, j)[2];

		}
	}
	imshow("sursa", img);
	imshow("destinatieBlue", imgBlue);
	imshow("destinatieGreen", imgGreen);
	imshow("destinatieRed", imgRed);
	waitKey(0);

}

void imagineDescompusaMedia() {
	Mat img = imread("Images/flowers_24bits.bmp", IMREAD_COLOR);
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			uchar blue = img.at<Vec3b>(i, j)[0];
			uchar green = img.at<Vec3b>(i, j)[1];
			uchar red = img.at<Vec3b>(i, j)[2];
			imgDest.at<uchar>(i, j) = (blue + green + red) / 3;

		}
	}
	imshow("sursa", img);
	imshow("destinatie", imgDest);
	waitKey(0);

}

void imagineDescompusaPonderata() {
	Mat img = imread("Images/flowers_24bits.bmp", IMREAD_COLOR);
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			uchar blue = img.at<Vec3b>(i, j)[0];
			uchar green = img.at<Vec3b>(i, j)[1];
			uchar red = img.at<Vec3b>(i, j)[2];
			imgDest.at<uchar>(i, j) = blue * 0.12 + green * 0.58 + red * 0.29;

		}
	}
	imshow("sursa", img);
	imshow("destinatie", imgDest);
	waitKey(0);

}

Mat threshold(Mat src, uchar prag) {
	Mat dst = Mat(src.rows, src.cols, CV_8UC1);
	for (int i = 0; i < src.rows; i++) {
		for (int j = 0; j < src.cols; j++) {
			if (src.at<uchar>(i, j) <= prag) {
				dst.at<uchar>(i, j) = 0;
			}
			else {
				dst.at<uchar>(i, j) = 255;
			}

		}
	}
	return dst;
}

void imagineBinara() {
	Mat img = imread("Images/cameraman.bmp", IMREAD_GRAYSCALE);
	int prag = 125;
	Mat imgDest = threshold(img, prag);

	imshow("sursa", img);
	imshow("destinatie", imgDest);
	waitKey(0);

}


float maxim(float a, float b, float c) {
	float m = a;
	if (m < b) m = b;
	if (m < c)m = c;
	return m;
}

float minim(float a, float b, float c) {
	float m = a;
	if (m > b) m = b;
	if (m > c)m = c;
	return m;
}

void imagineHSV() {
	Mat img = imread("Images/flowers_24bits.bmp", IMREAD_COLOR);
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC3);
	Mat imgDestH = Mat(img.rows, img.cols, CV_8UC1);
	Mat imgDestS = Mat(img.rows, img.cols, CV_8UC1);
	Mat imgDestV = Mat(img.rows, img.cols, CV_8UC1);
	float H, S, V;
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			float blue = (float)img.at<Vec3b>(i, j)[0] / 255;
			float green = (float)img.at<Vec3b>(i, j)[1] / 255;
			float red = (float)img.at<Vec3b>(i, j)[2] / 255;

			float M = maxim(blue, green, red);
			float m = minim(blue, green, red);

			float C = M - m;
			V = M;
			if (V != 0) {
				S = C / V;
			}
			else S = 0;

			if (C != 0) {
				if (M == red) {
					H = 60 * (green - blue) / C;
				}
				if (M == green) {
					H = 120 + 60 * (blue - red) / C;
				}
				if (M == blue) {
					H = 240 + 60 * (red - green) / C;
				}
			}
			else {
				H = 0;
			}
			if (H < 0) {
				H = H + 360;
			}

			float H_norm = H * 255 / 360;
			float S_norm = S * 255;
			float V_norm = V * 255;

			imgDest.at<Vec3b>(i, j)[0] = H_norm;
			imgDest.at<Vec3b>(i, j)[1] = S_norm;
			imgDest.at<Vec3b>(i, j)[2] = V_norm;

			imgDestH.at<uchar>(i, j) = H_norm;
			imgDestS.at<uchar>(i, j) = S_norm;
			imgDestV.at<uchar>(i, j) = V_norm;

		}
	}
	imshow("sursa", img);
	imshow("destinatie", imgDest);
	imshow("destinatieH", imgDestH);
	imshow("destinatieS", imgDestS);
	imshow("destinatieV", imgDestV);
	waitKey(0);

}

void matriceInversata() {

	float f[9] = { 1.2,2.3,3.4,4.5,5.6,6.7,7.8,8.9,9.0 };
	Mat matrice(3, 3, CV_32FC1, f);
	matrice = matrice.inv();
	std::cout << matrice << std::endl;

}

void testColor2Gray()
{
	char fname[MAX_PATH];
	while (openFileDlg(fname))
	{
		Mat src = imread(fname);

		int height = src.rows;
		int width = src.cols;

		Mat dst = Mat(height, width, CV_8UC1);

		// Accessing individual pixels in a RGB 24 bits/pixel image
		// Inefficient way -> slow
		for (int i = 0; i < height; i++)
		{
			for (int j = 0; j < width; j++)
			{
				Vec3b v3 = src.at<Vec3b>(i, j);
				uchar b = v3[0];
				uchar g = v3[1];
				uchar r = v3[2];
				dst.at<uchar>(i, j) = (r + g + b) / 3;
			}
		}

		imshow("input image", src);
		imshow("gray image", dst);
		waitKey();
	}
}

void testBGR2HSV()
{
	char fname[MAX_PATH];
	while (openFileDlg(fname))
	{
		Mat src = imread(fname);
		int height = src.rows;
		int width = src.cols;

		// HSV components
		Mat H = Mat(height, width, CV_8UC1);
		Mat S = Mat(height, width, CV_8UC1);
		Mat V = Mat(height, width, CV_8UC1);

		// Defining pointers to each matrix (8 bits/pixels) of the individual components H, S, V 
		uchar* lpH = H.data;
		uchar* lpS = S.data;
		uchar* lpV = V.data;

		Mat hsvImg;
		cvtColor(src, hsvImg, COLOR_BGR2HSV);

		// Defining the pointer to the HSV image matrix (24 bits/pixel)
		uchar* hsvDataPtr = hsvImg.data;

		for (int i = 0; i < height; i++)
		{
			for (int j = 0; j < width; j++)
			{
				int hi = i * width * 3 + j * 3;
				int gi = i * width + j;

				lpH[gi] = hsvDataPtr[hi] * 510 / 360;	// lpH = 0 .. 255
				lpS[gi] = hsvDataPtr[hi + 1];			// lpS = 0 .. 255
				lpV[gi] = hsvDataPtr[hi + 2];			// lpV = 0 .. 255
			}
		}

		imshow("input image", src);
		imshow("H", H);
		imshow("S", S);
		imshow("V", V);

		waitKey();
	}
}

void testResize()
{
	char fname[MAX_PATH];
	while (openFileDlg(fname))
	{
		Mat src;
		src = imread(fname);
		Mat dst1, dst2;
		//without interpolation
		resizeImg(src, dst1, 320, false);
		//with interpolation
		resizeImg(src, dst2, 320, true);
		imshow("input image", src);
		imshow("resized image (without interpolation)", dst1);
		imshow("resized image (with interpolation)", dst2);
		waitKey();
	}
}

void testCanny()
{
	char fname[MAX_PATH];
	while (openFileDlg(fname))
	{
		Mat src, dst, gauss;
		src = imread(fname, IMREAD_GRAYSCALE);
		double k = 0.4;
		int pH = 50;
		int pL = (int)k * pH;
		GaussianBlur(src, gauss, Size(5, 5), 0.8, 0.8);
		Canny(gauss, dst, pL, pH, 3);
		imshow("input image", src);
		imshow("canny", dst);
		waitKey();
	}
}

void testVideoSequence()
{
	_wchdir(projectPath);

	VideoCapture cap("Videos/rubic.avi"); // off-line video from file
	//VideoCapture cap(0);	// live video from web cam
	if (!cap.isOpened()) {
		printf("Cannot open video capture device.\n");
		waitKey(0);
		return;
	}

	Mat edges;
	Mat frame;
	char c;

	while (cap.read(frame))
	{
		Mat grayFrame;
		cvtColor(frame, grayFrame, COLOR_BGR2GRAY);
		Canny(grayFrame, edges, 40, 100, 3);
		imshow("source", frame);
		imshow("gray", grayFrame);
		imshow("edges", edges);
		c = waitKey(100);  // waits 100ms and advances to the next frame
		if (c == 27) {
			// press ESC to exit
			printf("ESC pressed - capture finished\n");
			break;  //ESC pressed
		};
	}
}


void testSnap()
{
	_wchdir(projectPath);

	VideoCapture cap(0); // open the deafult camera (i.e. the built in web cam)
	if (!cap.isOpened()) // openenig the video device failed
	{
		printf("Cannot open video capture device.\n");
		return;
	}

	Mat frame;
	char numberStr[256];
	char fileName[256];

	// video resolution
	Size capS = Size((int)cap.get(CAP_PROP_FRAME_WIDTH),
		(int)cap.get(CAP_PROP_FRAME_HEIGHT));

	// Display window
	const char* WIN_SRC = "Src"; //window for the source frame
	namedWindow(WIN_SRC, WINDOW_AUTOSIZE);
	moveWindow(WIN_SRC, 0, 0);

	const char* WIN_DST = "Snapped"; //window for showing the snapped frame
	namedWindow(WIN_DST, WINDOW_AUTOSIZE);
	moveWindow(WIN_DST, capS.width + 10, 0);

	char c;
	int frameNum = -1;
	int frameCount = 0;

	for (;;)
	{
		cap >> frame; // get a new frame from camera
		if (frame.empty())
		{
			printf("End of the video file\n");
			break;
		}

		++frameNum;

		imshow(WIN_SRC, frame);

		c = waitKey(10);  // waits a key press to advance to the next frame
		if (c == 27) {
			// press ESC to exit
			printf("ESC pressed - capture finished");
			break;  //ESC pressed
		}
		if (c == 115) { //'s' pressed - snap the image to a file
			frameCount++;
			fileName[0] = NULL;
			sprintf(numberStr, "%d", frameCount);
			strcat(fileName, "Images/A");
			strcat(fileName, numberStr);
			strcat(fileName, ".bmp");
			bool bSuccess = imwrite(fileName, frame);
			if (!bSuccess)
			{
				printf("Error writing the snapped image\n");
			}
			else
				imshow(WIN_DST, frame);
		}
	}

}


void oglindireImagineCamera()
{
	_wchdir(projectPath);

	VideoCapture cap(0); // open the deafult camera (i.e. the built in web cam)
	if (!cap.isOpened()) // openenig the video device failed
	{
		printf("Cannot open video capture device.\n");
		return;
	}

	Mat frame;
	char numberStr[256];
	char fileName[256];

	// video resolution
	Size capS = Size((int)cap.get(CAP_PROP_FRAME_WIDTH),
		(int)cap.get(CAP_PROP_FRAME_HEIGHT));

	// Display window
	const char* WIN_SRC = "Src"; //window for the source frame
	namedWindow(WIN_SRC, WINDOW_AUTOSIZE);
	moveWindow(WIN_SRC, 0, 0);



	char c;
	int frameNum = -1;
	int frameCount = 0;

	for (;;)
	{
		cap >> frame; // get a new frame from camera
		if (frame.empty())
		{
			printf("End of the video file\n");
			break;
		}

		++frameNum;



		Mat img = Mat(frame.rows, frame.cols, CV_8UC3);
		for (int i = 0; i < frame.rows; i++) {
			for (int j = 0; j < frame.cols; j++) {

				img.at<Vec3b>(i, j) = frame.at<Vec3b>(frame.rows - 1 - i, j);
				img.at<Vec3b>(i, j)[1] += 50;


			}
		}
		imshow(WIN_SRC, frame);
		imshow("WIN_DST", img);
		int tasta = waitKey(1);
		if (tasta == 'q') {
			break;
		}

	}

}

void MyCallBackFunc(int event, int x, int y, int flags, void* param)
{
	//More examples: http://opencvexamples.blogspot.com/2014/01/detect-mouse-clicks-and-moves-on-image.html
	Mat* src = (Mat*)param;
	if (event == EVENT_LBUTTONDOWN)
	{
		printf("Pos(x,y): %d,%d  Color(RGB): %d,%d,%d\n",
			x, y,
			(int)(*src).at<Vec3b>(y, x)[2],
			(int)(*src).at<Vec3b>(y, x)[1],
			(int)(*src).at<Vec3b>(y, x)[0]);
	}
}

void testMouseClick()
{
	Mat src;
	// Read image from file 
	char fname[MAX_PATH];
	while (openFileDlg(fname))
	{
		src = imread(fname);
		//Create a window
		namedWindow("My Window", 1);

		//set the callback function for any mouse event
		setMouseCallback("My Window", MyCallBackFunc, &src);

		//show the image
		imshow("My Window", src);

		// Wait until user press some key
		waitKey(0);
	}
}

/* Histogram display function - display a histogram using bars (simlilar to L3 / Image Processing)
Input:
name - destination (output) window name
hist - pointer to the vector containing the histogram values
hist_cols - no. of bins (elements) in the histogram = histogram image width
hist_height - height of the histogram image
Call example:

("MyHist", hist_dir, 255, 200);
*/
void showHistogram(const std::string& name, int* hist, const int  hist_cols, const int hist_height)
{
	Mat imgHist(hist_height, hist_cols, CV_8UC3, CV_RGB(255, 255, 255)); // constructs a white image

	//computes histogram maximum
	int max_hist = 0;
	for (int i = 0; i < hist_cols; i++)
		if (hist[i] > max_hist)
			max_hist = hist[i];
	double scale = 1.0;
	scale = (double)hist_height / max_hist;
	int baseline = hist_height - 1;

	for (int x = 0; x < hist_cols; x++) {
		Point p1 = Point(x, baseline);
		Point p2 = Point(x, baseline - cvRound(hist[x] * scale));
		line(imgHist, p1, p2, CV_RGB(255, 0, 255)); // histogram bins colored in magenta
	}

	imshow(name, imgHist);
	//waitKey(0);
}


void histograma() {
	int* hist = (int*)(calloc(256, sizeof(int)));
	float* fdp = (float*)(calloc(256, sizeof(float)));
	Mat img = imread("Images/cameraman.bmp", IMREAD_GRAYSCALE);
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {

			hist[img.at<uchar>(i, j)]++;

		}
	}
	showHistogram("histograma", hist, 256, 500);
	for (int i = 0; i < 256; i++) {
		fdp[i] = (float)hist[i] / (img.rows * img.cols);
		//printf("%.20f ", fdp[i]);
		std::cout << fdp[i] << " ";
	}
	waitKey(0);
}

void imagineMultiLevelThreshold() {
	Mat img = imread("Images/cameraman.bmp", IMREAD_GRAYSCALE);
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	int* hist = (int*)(calloc(256, sizeof(int)));
	float* fdp = (float*)(calloc(256, sizeof(float)));
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			hist[img.at<uchar>(i, j)]++;
		}
	}
	for (int i = 0; i < 256; i++) {
		fdp[i] = (float)hist[i] / (img.rows * img.cols);
	}
	int w = 5;
	float th = 0.0003;
	int nrPraguri = 2;
	std::vector<int>praguri;
	praguri.push_back(0);
	for (int i = w; i < 255 - w; i++) {
		float v = 0;
		int ok = 1;
		for (int k = i - w; k <= i + w; k++) {
			if (fdp[i] < fdp[k]) {
				ok = 0;
			}
			v = v + fdp[k];
		}
		v = v / (2 * w + 1);
		if (ok == 1 && fdp[i] > v + th) {
			praguri.push_back(i);
			nrPraguri++;
		}
	}
	praguri.push_back(255);
	for (int i = 0; i < nrPraguri; i++) {
		std::cout << praguri[i] << " ";

	}
	int min = 0;
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			min = abs(img.at<uchar>(i, j) - praguri[0]);
			int prag = 0;
			for (int k = 1; k < nrPraguri; k++) {
				if (min > abs(img.at<uchar>(i, j) - praguri[k])) {
					min = abs(img.at<uchar>(i, j) - praguri[k]);
					prag = praguri[k];
				}
			}
			imgDest.at<uchar>(i, j) = prag;

		}
	}

	imshow("sursa", img);
	imshow("destinatie", imgDest);
	waitKey(0);

}

void Floyd_Steinberg() {
	Mat img = imread("Images/saturn.bmp", IMREAD_GRAYSCALE);
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	Mat imgDestTemp = Mat(img.rows, img.cols, CV_32FC1);
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			imgDestTemp.at<float>(i, j) = (float)img.at<uchar>(i, j);
		}
	}

	int* hist = (int*)(calloc(256, sizeof(int)));
	float* fdp = (float*)(calloc(256, sizeof(float)));
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			hist[img.at<uchar>(i, j)]++;
		}
	}
	for (int i = 0; i < 256; i++) {
		fdp[i] = (float)hist[i] / (img.rows * img.cols);
	}
	int w = 5;
	float th = 0.0003;
	int nrPraguri = 2;
	std::vector<int>praguri;
	praguri.push_back(0);
	for (int i = w; i < 255 - w; i++) {
		float v = 0;
		int ok = 1;
		for (int k = i - w; k <= i + w; k++) {
			if (fdp[i] < fdp[k]) {
				ok = 0;
			}
			v = v + fdp[k];
		}
		v = v / (2 * w + 1);
		if (ok == 1 && fdp[i] > v + th) {
			praguri.push_back(i);
			nrPraguri++;
		}
	}
	praguri.push_back(255);
	for (int i = 0; i < nrPraguri; i++) {
		std::cout << praguri[i] << " ";

	}
	int min = 0;
	for (int i = 1; i < img.rows - 1; i++) {
		for (int j = 1; j < img.cols - 1; j++) {
			min = abs(imgDestTemp.at<float>(i, j) - praguri[0]);
			int prag = 0;
			for (int k = 1; k < nrPraguri; k++) {
				if (min > abs(imgDestTemp.at<float>(i, j) - praguri[k])) {
					min = abs(imgDestTemp.at<float>(i, j) - praguri[k]);
					prag = praguri[k];
				}
			}

			imgDest.at<uchar>(i, j) = prag;
			float eroare = imgDestTemp.at<float>(i, j) - prag;
			imgDestTemp.at<float>(i, j) = prag;

			imgDestTemp.at<float>(i, j + 1) = imgDestTemp.at<float>(i, j + 1) + 7 * eroare / 16;

			imgDestTemp.at<float>(i + 1, j - 1) = imgDestTemp.at<float>(i + 1, j - 1) + 3 * eroare / 16;

			imgDestTemp.at<float>(i + 1, j) = imgDestTemp.at<float>(i + 1, j) + 5 * eroare / 16;

			imgDestTemp.at<float>(i + 1, j + 1) = imgDestTemp.at<float>(i + 1, j + 1) + eroare / 16;

		}
	}

	imshow("sursa", img);
	imshow("destinatie", imgDest);
	waitKey(0);
}

void trasaturiGeometrice() {
	Mat img = imread("Images/stea.bmp", IMREAD_GRAYSCALE);
	Mat imgDestH = Mat(img.rows, img.cols, CV_8UC1);
	Mat imgDestX = Mat(img.rows, img.cols, CV_8UC1);
	int Arie = 0, R = 0, C = 0, P = 0;
	int rmin = img.rows, rmax = 0, cmin = img.cols, cmax = 0;
	int* linie = (int*)(calloc(img.rows, sizeof(int)));
	int* coloana = (int*)(calloc(img.cols, sizeof(int)));
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			int Ik;
			if (img.at<uchar>(i, j) == 0) {
				linie[i]++;
				coloana[j]++;
				Ik = 1;
				if (i < rmin) {
					rmin = i;
				}
				if (i > rmax) {
					rmax = i;
				}
				if (j < cmin) {
					cmin = j;

				}
				if (j > cmax) {
					cmax = j;
				}
			}
			else Ik = 0;
			Arie = Arie + Ik;
			R = R + i * Ik;
			C = C + j * Ik;
			int ok = 1;
			if (Ik == 1) {
				if (i > 0 && img.at<uchar>(i - 1, j) != 0) {
					ok = 0;
				}
				if (i < img.rows - 1 && img.at<uchar>(i + 1, j) != 0) {
					ok = 0;
				}
				if (j > 0 && img.at<uchar>(i, j - 1) != 0) {
					ok = 0;
				}
				if (j < img.cols - 1 && img.at<uchar>(i, j + 1) != 0) {
					ok = 0;
				}
				if (ok == 0) {
					P = P + 1;
				}
			}
		}

	}
	R = R / Arie;
	C = C / Arie;
	float T = (float)(4 * PI * Arie) / (P * P);
	float elongatie = (float)(cmax - cmin + 1) / (rmax - rmin + 1);
	std::cout << "Arie = " << Arie << std::endl;
	std::cout << "Coord centrului de masa sunt: R=  " << R << " si C= " << C << std::endl;
	std::cout << "Perimetru = " << P << std::endl;
	std::cout << "Factorul de subtiere = " << T << std::endl;
	std::cout << "Factorul de aspect = " << elongatie << std::endl;

	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			if (j <= linie[i]) {
				imgDestH.at<uchar>(i, j) = 1;
			}
		}
	}

	for (int j = 0; j < img.cols; j++) {
		for (int i = 0; i < img.rows; i++) {
			if (i <= coloana[j]) {
				imgDestX.at<uchar>(i, j) = 1;
			}
		}
	}


	imshow("sursa", img);
	imshow("destH", imgDestH);
	imshow("destX", imgDestX);
	waitKey(0);

}

void traversareLatime() {
	Mat img = imread("Images/letters.bmp", IMREAD_GRAYSCALE);
	Mat labels = Mat(img.rows, img.cols, CV_32SC1);
	Mat imgDest = Mat::zeros(img.rows, img.cols, CV_8UC3);
	labels.setTo(0);
	int label = 0;
	int di[] = { -1,-1,-1,0,0,0,1,1,1 };
	int dj[] = { -1,0,1,-1,0,1,-1,0,1 };
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			if (img.at<uchar>(i, j) == 0 && labels.at<int>(i, j) == 0) {
				label++;
				labels.at<int>(i, j) = label;
				std::queue<Point2i> Q;
				Q.push({ i,j });
				while (!Q.empty()) {
					Point2i p = Q.front();
					Q.pop();
					for (int k = 0; k < 8; k++) {
						int ii = p.x + di[k];
						int jj = p.y + dj[k];
						if (img.at<uchar>(ii, jj) == 0 && labels.at<int>(ii, jj) == 0) {
							labels.at<int>(ii, jj) = label;
							Q.push({ ii,jj });
						}
					}
				}
			}
		}
	}


	std::vector<Vec3b> culori;
	for (int i = 0; i <= label; i++) {
		Vec3b cul;
		cul[0] = d(gen);
		cul[1] = d(gen);
		cul[2] = d(gen);
		culori.push_back(cul);
	}



	for (int i = 0; i < labels.rows; i++)
		for (int j = 0; j < labels.cols; j++) {
			int e = labels.at<int>(i, j);
			imgDest.at<Vec3b>(i, j) = culori[e];

		}

	printf("In imagine sunt %d obiecte\n", label);

	imshow("sursa", img);

	imshow("Rezultat Etichetare", imgDest);

	waitKey(0);
}

void urmarireContur() {
	Mat img = imread("Images/star.bmp", IMREAD_GRAYSCALE);
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	imgDest.setTo(255);
	std::vector<Point2i> contur;
	std::vector<int>dir;
	int k = 0;
	int di[] = { 0,-1,-1,-1,0,1,1,1 };
	int dj[] = { 1,1,0,-1,-1,-1,0,1 };
	bool found = false;

	for (int i = 0; i < img.rows && !found; i++) {
		for (int j = 0; j < img.cols && !found; j++) {
			if (img.at<uchar>(i, j) == 0) {
				contur.push_back(Point2i(i, j));
				dir.push_back(7);
				found = true;
			}
		}
	}

	while (contur.size() < 3 || (contur[0] != contur[contur.size() - 2] || contur[1] != contur[contur.size() - 1])) {
		int nextDir;
		k = contur.size();
		if (dir[k - 1] % 2 == 0) {
			nextDir = (dir[k - 1] + 7) % 8;
		}
		else {
			nextDir = (dir[k - 1] + 6) % 8;
		}

		int ii, ji;
		for (int i = 0; i < 8; i++) {
			ii = contur[k - 1].x + di[nextDir];
			ji = contur[k - 1].y + dj[nextDir];
			if (ii >= 0 && ii < img.rows && ji >= 0 && ji < img.cols) {
				if (img.at<uchar>(ii, ji) == 0) {
					contur.push_back(Point2i(ii, ji));
					dir.push_back(nextDir);
					break;
				}
				else {
					nextDir = (nextDir + 1) % 8;
				}
			}

		}
	}
	k = contur.size();
	for (int l = 0; l < k; l++) {
		int i = contur[l].x;
		int j = contur[l].y;
		imgDest.at<uchar>(i, j) = 0;
	}

	imshow("sursa", img);
	imshow("destinatie", imgDest);
	waitKey(0);
}

void dilatarea() {
	Mat img = imread("Images/wdg2ded1_bw.bmp", IMREAD_GRAYSCALE);
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	imgDest.setTo(255);
	int di[] = { -1,0,1,0 };
	int dj[] = { 0,-1,0,1 };

	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			if (img.at<uchar>(i, j) == 0) {
				for (int k = 0; k < 4; k++) {
					int x = i + di[k];
					int y = j + dj[k];
					if (x >= 0 && x < img.rows && y >= 0 && y < img.cols) {
						imgDest.at<uchar>(x, y) = 0;
					}
				}
			}
		}
	}
	imshow("sursa", img);
	imshow("dilatare", imgDest);
	waitKey(0);

}

void eroziunea() {
	Mat img = imread("Images/wdg2ded1_bw.bmp", IMREAD_GRAYSCALE);
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	imgDest.setTo(255);
	int di[] = { -1,0,1,0 };
	int dj[] = { 0,-1,0,1 };

	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			if (img.at<uchar>(i, j) == 0) {
				int ok = 0;
				for (int k = 0; k < 4; k++) {
					int x = i + di[k];
					int y = j + dj[k];
					if (x >= 0 && x < img.rows && y >= 0 && y < img.cols) {
						if (img.at<uchar>(x, y) == 255) {
							ok = 1;
						}
					}
				}
				if (ok == 0) {
					imgDest.at<uchar>(i, j) = 0;
				}
			}
		}
	}


	imshow("sursa", img);
	imshow("eroziune", imgDest);
	waitKey(0);

}

void deschidere() {
	Mat img = imread("Images/art3_bw.bmp", IMREAD_GRAYSCALE);
	Mat imgDestEroziune = Mat(img.rows, img.cols, CV_8UC1);
	Mat imgDestDeschidere = Mat(img.rows, img.cols, CV_8UC1);
	imgDestEroziune.setTo(255);
	imgDestDeschidere.setTo(255);
	int di[] = { -1,0,1,0 };
	int dj[] = { 0,-1,0,1 };

	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			if (img.at<uchar>(i, j) == 0) {
				int ok = 0;
				for (int k = 0; k < 4; k++) {
					int x = i + di[k];
					int y = j + dj[k];
					if (x >= 0 && x < img.rows && y >= 0 && y < img.cols) {
						if (img.at<uchar>(x, y) == 255) {
							ok = 1;
						}
					}
				}
				if (ok == 0) {
					imgDestEroziune.at<uchar>(i, j) = 0;
				}
			}
		}
	}
		for (int i = 0; i < imgDestEroziune.rows; i++) {
			for (int j = 0; j < imgDestEroziune.cols; j++) {
				if (imgDestEroziune.at<uchar>(i, j) == 0) {
					for (int k = 0; k < 4; k++) {
						int x = i + di[k];
						int y = j + dj[k];
						if (x >= 0 && x < imgDestEroziune.rows && y >= 0 && y < imgDestEroziune.cols) {
							imgDestDeschidere.at<uchar>(x, y) = 0;
						}
					}
				}
			}
		}

		imshow("sursa", img);
		imshow("destinatie Deschidere", imgDestDeschidere);
		waitKey(0);

}

void inchidere() {
	Mat img = imread("Images/wdg2ded1_bw.bmp", IMREAD_GRAYSCALE);
	Mat imgDestDilatare = Mat(img.rows, img.cols, CV_8UC1);
	Mat imgDestInchidere = Mat(img.rows, img.cols, CV_8UC1);
	imgDestDilatare.setTo(255);
	imgDestInchidere.setTo(255);
	int di[] = { -1,0,1,0 };
	int dj[] = { 0,-1,0,1 };

	
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			if (img.at<uchar>(i, j) == 0) {
				int ok = 0;
				for (int k = 0; k < 4; k++) {
					int x = i + di[k];
					int y = j + dj[k];
					if (x >= 0 && x < img.rows && y >= 0 && y < img.cols) {
						if (img.at<uchar>(x, y) == 255) {
							ok = 1;
						}
					}
				}
				if (ok == 0) {
					imgDestDilatare.at<uchar>(i, j) = 0;
				}
			}
		}
	}

	for (int i = 0; i < imgDestDilatare.rows; i++) {
		for (int j = 0; j < imgDestDilatare.cols; j++) {
			if (imgDestDilatare.at<uchar>(i, j) == 0) {
				int ok = 0;
				for (int k = 0; k < 4; k++) {
					int x = i + di[k];
					int y = j + dj[k];
					if (x >= 0 && x < imgDestDilatare.rows && y >= 0 && y < imgDestDilatare.cols) {
						if (imgDestDilatare.at<uchar>(x, y) == 255) {
							ok = 1;
						}
					}
				}
				if (ok == 0) {
					imgDestInchidere.at<uchar>(i, j) = 0;
				}
			}
		}
	}

	imshow("sursa", img);
	imshow("destinatie Inchidere", imgDestInchidere);
	waitKey(0);

}

void intensitateMedieDeviatieStandard() {
	Mat img = imread("Images/westconcordorthophoto.bmp", IMREAD_GRAYSCALE);
	
	int M = img.rows * img.cols;
	float medie = 0;
	float deviatie = 0;
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			medie += img.at<uchar>(i, j);
		}
	}
	medie = medie / M;

	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			deviatie += (img.at<uchar>(i, j) - medie) * (img.at<uchar>(i, j) - medie);
		}
	}
	deviatie = deviatie / M;
	deviatie = sqrt(deviatie);

	std::cout << "Valoarea emdiea a intensitatii = " << medie << std::endl;
	std::cout << "Deviatia standard a intensitatii = " << deviatie << std::endl;

	imshow("sursa", img);
	waitKey(0);

}

void binarizareAutomata() {
	Mat img = imread("Images/eight.bmp", IMREAD_GRAYSCALE);
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	int* hist = (int*)(calloc(256, sizeof(int)));
	int Imin = 255;
	int Imax = 0;
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			hist[img.at<uchar>(i, j)]++;
			if (Imin > img.at<uchar>(i, j)) {
				Imin = img.at<uchar>(i, j);
			}
			if (Imax < img.at<uchar>(i, j)) {
				Imax = img.at<uchar>(i, j);
			}
		}
	}
	int N1 = 0, N2 = 0;
	int T1 = (Imin + Imax) / 2;
	int T;
	
	int E = 10;
	do {
		int u1 = 0, u2 = 0, N1 = 0, N2 = 0;
		T = T1;
		for (int i = Imin; i <= T; i++) {
			N1 += hist[i];
		}
		for (int i = T + 1; i <= Imax; i++) {
			N2 += hist[i];
		}
		for (int i = Imin; i <= T; i++) {
			u1 = u1 + (i * hist[i]);
		}
		for (int i = T + 1; i <= Imax; i++) {
			u2 = u2 + (i * hist[i]);
		}
		u1 = u1 / N1;
		u2 = u2 / N2;
		T1 = (u1 + u2) / 2;
	} while ((T1 - T) > E);

	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			if (img.at<uchar>(i, j) < T) {
				imgDest.at<uchar>(i, j) = 0;
			}
			else {
				imgDest.at<uchar>(i, j) = 255;
			}
		}
	}

	std::cout << "Valoarea prag T = " << T << std::endl;
	imshow("sursa", img);
	imshow("destinatieBinarizata", imgDest);
	waitKey(0);

}

void contrast() {
	Mat img = imread("Images/wheel.bmp", IMREAD_GRAYSCALE);
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	int gInMin = img.rows * img.cols;
	int gInMax = 0;
	int gOutMin = 50;
	int gOutMax = 150;
	for (int i = 0; i <img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			if (gInMin > img.at<uchar>(i, j)) {
				gInMin = img.at<uchar>(i, j);
			}
			if (gInMax < img.at<uchar>(i, j)) {
				gInMax = img.at<uchar>(i, j);
			}
		}
	}
	int gOut;
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			gOut = gOutMin + ((img.at<uchar>(i, j) - gInMin) * (gOutMax - gOutMin) / (gInMax - gInMin));
			imgDest.at<uchar>(i, j) = gOut;
		}
	}
	
	imshow("sursa", img);
	imshow("destinatie", imgDest);
	waitKey(0);
}

void corectieGamma() {
	Mat img = imread("Images/wilderness.bmp", IMREAD_GRAYSCALE);
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	float gOut;
	int L = 255;
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			float gIn = img.at<uchar>(i, j);
			gOut = gIn / L;
			gOut = L * pow(gOut, 3);
			if (gOut < 0) gOut = 0;
			if (gOut >255) gOut = 255;
			imgDest.at<uchar>(i, j) = (uchar)gOut;
		}
	}

	imshow("sursa", img);
	imshow("destinatie", imgDest);
	waitKey(0);
}

void egalizareHistograma() {
	Mat img = imread("Images/wilderness.bmp", IMREAD_GRAYSCALE);
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	int* hist = (int*)(calloc(256, sizeof(int)));
	float* pc = (float*)(calloc(256, sizeof(float)));
	int M = img.rows * img.cols;
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			hist[img.at<uchar>(i, j)]++;
		}
	}
	for (int i = 0; i <=255; i++) {
		for (int k = 0; k <= i; k++) {
			pc[i] = pc[i] + hist[k];
		}
		pc[i] = pc[i] / M;
	}
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			imgDest.at<uchar>(i, j) = 255 * pc[img.at<uchar>(i, j)];
		}
	}


	imshow("sursa", img);
	imshow("destinatie", imgDest);
	waitKey(0);
}

void filtreTreceJos(int nucleu[3][3]) {
	Mat img = imread("Images/cameraman.bmp", IMREAD_GRAYSCALE);
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	imgDest.setTo(255);
	int sumaNucleu = 0;
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			sumaNucleu += nucleu[i][j];
		}
	}
	int dest = 0;

	for (int i = 1; i <= img.rows - 2; i++) {
		for (int j = 1; j <= img.cols - 2; j++) {

			dest = img.at<uchar>(i - 1, j - 1) * nucleu[0][0] + img.at<uchar>(i - 1, j) * nucleu[0][1] + img.at<uchar>(i - 1, j + 1) * nucleu[0][2] +
				img.at<uchar>(i, j - 1) * nucleu[1][0] + img.at<uchar>(i, j) * nucleu[1][1] + img.at<uchar>(i, j + 1) * nucleu[1][2] +
				img.at<uchar>(i + 1, j - 1) * nucleu[2][0] + img.at<uchar>(i + 1, j) * nucleu[2][1] + img.at<uchar>(i + 1, j + 1) * nucleu[2][2];
			
			dest = dest / sumaNucleu;
			                                                      
			imgDest.at<uchar>(i, j) = dest;
		}
	}

	imshow("sursa", img);
	imshow("destinatie", imgDest);
	waitKey(0);
}

void filtreTreceSus(int nucleu[3][3]) {
	Mat img = imread("Images/cameraman.bmp", IMREAD_GRAYSCALE);
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	Mat imgDestTemp = Mat(img.rows, img.cols, CV_32SC1);
	imgDest.setTo(255);
	imgDestTemp.setTo(255);
	int dest = 0;
	int GinMin = 255;
	int GinMax = 0;
	int GoutMin = 0;
	int GoutMax = 255;
	for (int i = 1; i <= img.rows - 2; i++) {
		for (int j = 1; j <= img.cols - 2; j++) {
			dest = img.at<uchar>(i - 1, j - 1) * nucleu[0][0] + img.at<uchar>(i - 1, j) * nucleu[0][1] + img.at<uchar>(i - 1, j + 1) * nucleu[0][2] +
				img.at<uchar>(i, j - 1) * nucleu[1][0] + img.at<uchar>(i, j) * nucleu[1][1] + img.at<uchar>(i, j + 1) * nucleu[1][2] +
				img.at<uchar>(i + 1, j - 1) * nucleu[2][0] + img.at<uchar>(i + 1, j) * nucleu[2][1] + img.at<uchar>(i + 1, j + 1) * nucleu[2][2];
			imgDestTemp.at<int>(i, j) = dest;
			if (GinMin > dest) {
				GinMin = dest;
			}
			if (GinMax < dest) {
				GinMax = dest;
			}
		}
	}
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			imgDest.at<uchar>(i, j) = GoutMin + ((float)((float)(imgDestTemp.at<int>(i, j) - GinMin) / (GinMax - GinMin)) * (GoutMax-GoutMin));
		}														
	}
	imshow("sursa", img);
	imshow("destinatie", imgDest);
	waitKey(0);
}

void filtreSpatiale() {
	Mat img = imread("Images/portrait_Salt&Pepper1.bmp", IMREAD_GRAYSCALE);
	Mat imgDestMin = Mat(img.rows, img.cols, CV_8UC1);
	Mat imgDestMax = Mat(img.rows, img.cols, CV_8UC1);
	Mat imgDestMedian = Mat(img.rows, img.cols, CV_8UC1);
	imgDestMin.setTo(255);
	imgDestMax.setTo(255);
	imgDestMax.setTo(255);
	int destMin = 0;
	int destMax = 0;
	int destMedian = 0;
	std::vector<int>valori;
	int di[] = { 0,-1,-1,-1,0,1,1,1 };
	int dj[] = { 1,1,0,-1,-1,-1,0,1 };
	for (int i = 1; i <= img.rows - 2; i++) {
		for (int j = 1; j <= img.cols - 2; j++) {
			valori.push_back(img.at<uchar>(i, j));
			for (int k = 0; k < 8; k++) {
				valori.push_back(img.at<uchar>(i+di[k], j+dj[k]));
			}
			sort(valori.begin(), valori.end());
			imgDestMin.at<uchar>(i, j) = valori[0];
			imgDestMax.at<uchar>(i, j) = valori[8];
			imgDestMedian.at<uchar>(i, j) = valori[4];
			valori.clear();
		}
	}
	
	imshow("sursa", img);
	imshow("destinatieMin", imgDestMin);
	imshow("destinatieMax", imgDestMax);
	imshow("destinatieMedian", imgDestMedian);
	waitKey(0);
}

void filtruGaussian() {
	Mat img = imread("Images/portrait_Gauss1.bmp", IMREAD_GRAYSCALE);
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	float Kernel[5][5];
	Mat imgDestTemp = Mat(img.rows, img.cols, CV_32SC1);
	imgDestTemp.setTo(255);
	imgDest.setTo(255);
	float sig = 5.0 / 6;
	for (int i = 0; i < 5; i++) {
		for (int j = 0; j < 5; j++) {
			Kernel[i][j] = (float)(exp(-((pow((i - 2), 2) + pow((j - 2), 2) )/( 2 * pow(sig, 2))))/ (2 * PI * sig));
		}
	}
	float dest = 0;
	int GinMin = 255;
	int GinMax = 0;
	int GoutMin = 0;
	int GoutMax = 255;
	for (int i = 2; i < img.rows - 2; i++) {
		for (int j = 2; j < img.cols - 2; j++) {
			dest = img.at<uchar>(i - 2, j - 2) * Kernel[0][0] + img.at<uchar>(i - 2, j - 1) * Kernel[0][1] + img.at<uchar>(i - 2, j) * Kernel[0][2] + img.at<uchar>(i - 2, j + 1) * Kernel[0][3] + img.at<uchar>(i - 2, j + 2) * Kernel[0][4] +
				img.at<uchar>(i - 1, j - 2) * Kernel[1][0] + img.at<uchar>(i - 1, j - 1) * Kernel[1][1] + img.at<uchar>(i - 1, j) * Kernel[1][2] + img.at<uchar>(i - 1, j + 1) * Kernel[1][3] + img.at<uchar>(i - 1, j + 2) * Kernel[1][4] +
				img.at<uchar>(i, j - 2) * Kernel[2][0] + img.at<uchar>(i, j - 1) * Kernel[2][1] + img.at<uchar>(i, j) * Kernel[2][2] + img.at<uchar>(i, j + 1) * Kernel[2][3] + img.at<uchar>(i, j + 2) * Kernel[2][4] +
				img.at<uchar>(i + 1, j - 2) * Kernel[3][0] + img.at<uchar>(i + 1, j - 1) * Kernel[3][1] + img.at<uchar>(i + 1, j) * Kernel[3][2] + img.at<uchar>(i + 1, j + 1) * Kernel[3][3] + img.at<uchar>(i + 1, j + 2) * Kernel[3][4] +
				img.at<uchar>(i + 2, j - 2) * Kernel[4][0] + img.at<uchar>(i + 2, j - 1) * Kernel[4][1] + img.at<uchar>(i + 2, j) * Kernel[4][2] + img.at<uchar>(i + 2, j + 1) * Kernel[4][3] + img.at<uchar>(i + 2, j + 2) * Kernel[4][4];

			imgDestTemp.at<float>(i, j) = dest;
			if (GinMin > dest) {
				GinMin = (int)dest;
			}
			if (GinMax < dest) {
				GinMax = (int)dest;
			}
		}
	}
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			imgDest.at<uchar>(i, j) = GoutMin + ((float)((float)(imgDestTemp.at<float>(i, j) - GinMin) / (GinMax - GinMin)) * (GoutMax - GoutMin));
		}
	}
	
	imshow("sursa", img);
	imshow("destinatie", imgDest);
	waitKey(0);
}

Mat filtruGaussianReturn(Mat img) {
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	float Kernel[5][5];
	Mat imgDestTemp = Mat(img.rows, img.cols, CV_32SC1);
	imgDestTemp.setTo(255);
	imgDest.setTo(255);
	float sig = 5.0 / 6;
	for (int i = 0; i < 5; i++) {
		for (int j = 0; j < 5; j++) {
			Kernel[i][j] = (float)(exp(-((pow((i - 2), 2) + pow((j - 2), 2)) / (2 * pow(sig, 2)))) / (2 * PI * sig));
		}
	}
	float dest = 0;
	int GinMin = 255;
	int GinMax = 0;
	int GoutMin = 0;
	int GoutMax = 255;
	for (int i = 2; i < img.rows - 2; i++) {
		for (int j = 2; j < img.cols - 2; j++) {
			dest = img.at<uchar>(i - 2, j - 2) * Kernel[0][0] + img.at<uchar>(i - 2, j - 1) * Kernel[0][1] + img.at<uchar>(i - 2, j) * Kernel[0][2] + img.at<uchar>(i - 2, j + 1) * Kernel[0][3] + img.at<uchar>(i - 2, j + 2) * Kernel[0][4] +
				img.at<uchar>(i - 1, j - 2) * Kernel[1][0] + img.at<uchar>(i - 1, j - 1) * Kernel[1][1] + img.at<uchar>(i - 1, j) * Kernel[1][2] + img.at<uchar>(i - 1, j + 1) * Kernel[1][3] + img.at<uchar>(i - 1, j + 2) * Kernel[1][4] +
				img.at<uchar>(i, j - 2) * Kernel[2][0] + img.at<uchar>(i, j - 1) * Kernel[2][1] + img.at<uchar>(i, j) * Kernel[2][2] + img.at<uchar>(i, j + 1) * Kernel[2][3] + img.at<uchar>(i, j + 2) * Kernel[2][4] +
				img.at<uchar>(i + 1, j - 2) * Kernel[3][0] + img.at<uchar>(i + 1, j - 1) * Kernel[3][1] + img.at<uchar>(i + 1, j) * Kernel[3][2] + img.at<uchar>(i + 1, j + 1) * Kernel[3][3] + img.at<uchar>(i + 1, j + 2) * Kernel[3][4] +
				img.at<uchar>(i + 2, j - 2) * Kernel[4][0] + img.at<uchar>(i + 2, j - 1) * Kernel[4][1] + img.at<uchar>(i + 2, j) * Kernel[4][2] + img.at<uchar>(i + 2, j + 1) * Kernel[4][3] + img.at<uchar>(i + 2, j + 2) * Kernel[4][4];

			imgDestTemp.at<float>(i, j) = dest;
			if (GinMin > dest) {
				GinMin = (int)dest;
			}
			if (GinMax < dest) {
				GinMax = (int)dest;
			}
		}
	}
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			imgDest.at<uchar>(i, j) = GoutMin + ((float)((float)(imgDestTemp.at<float>(i, j) - GinMin) / (GinMax - GinMin)) * (GoutMax - GoutMin));
		}
	}

	return imgDest;
}

Mat filtreTreceSusParametrizat(int nucleu[3][3], Mat img ) {
	Mat imgDestTemp = Mat(img.rows, img.cols, CV_32SC1);
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	imgDest.setTo(255);
	imgDestTemp.setTo(0);
	int dest = 0;
	
	for (int i = 1; i <= img.rows - 2; i++) {
		for (int j = 1; j <= img.cols - 2; j++) {
			dest = img.at<uchar>(i - 1, j - 1) * nucleu[0][0] + img.at<uchar>(i - 1, j) * nucleu[0][1] + img.at<uchar>(i - 1, j + 1) * nucleu[0][2] +
				img.at<uchar>(i, j - 1) * nucleu[1][0] + img.at<uchar>(i, j) * nucleu[1][1] + img.at<uchar>(i, j + 1) * nucleu[1][2] +
				img.at<uchar>(i + 1, j - 1) * nucleu[2][0] + img.at<uchar>(i + 1, j) * nucleu[2][1] + img.at<uchar>(i + 1, j + 1) * nucleu[2][2];
			imgDestTemp.at<int>(i, j) = dest;
		}
	}

	return imgDestTemp;
}

Mat normalizare(Mat img) {
	Mat imgDest = Mat(img.rows, img.cols, CV_8UC1);
	int GinMin = 255;
	int GinMax= 0;
	int GoutMin = 0;
	int GoutMax= 255;
	
	for (int i = 1; i < img.rows-1; i++) {
		for (int j = 1; j < img.cols-1; j++) {
			if (GinMin > img.at<int>(i, j)) {
				GinMin = img.at<int>(i, j);
			}
			if (GinMax < img.at<int>(i, j)) {
				GinMax = img.at<int>(i, j);
			}
		}
	}

	for (int i = 1; i < imgDest.rows-1; i++) {
		for (int j = 1; j < imgDest.cols-1; j++) {
			imgDest.at<uchar>(i, j) = GoutMin + ((float)((float)(img.at<int>(i, j) - GinMin) / (GinMax - GinMin)) * (GoutMax - GoutMin));
		}
	}
	return imgDest;
}

int Dx[3][3] = {
	{-1, 0, 1},
	{-2, 0, 2},
	{-1, 0, 1}
};

int Dy[3][3] = {
	{1, 2, 1},
	{0, 0, 0},
	{-1, -2, -1}
}; 

void gradient() {
	Mat img = imread("Images/cameraman.bmp", IMREAD_GRAYSCALE);
	Mat Ix = Mat(img.rows, img.cols, CV_32SC1);
	Mat Iy = Mat(img.rows, img.cols, CV_32SC1);
	Mat M = Mat(img.rows, img.cols, CV_32SC1);
	Mat Q = Mat(img.rows, img.cols, CV_32SC1);
	Mat imgDest1 = Mat(img.rows, img.cols, CV_8UC1);
	Mat imgDest2 = Mat(img.rows, img.cols, CV_8UC1);
	Mat IxNormalizat = Mat(img.rows, img.cols, CV_8UC1);
	Mat IyNormalizat = Mat(img.rows, img.cols, CV_8UC1);

	Ix = filtreTreceSusParametrizat(Dx, img);
	Iy = filtreTreceSusParametrizat(Dy, img);

	for (int i = 1; i < img.rows-1; i++) {
		for (int j = 1; j < img.cols-1; j++) {
			int ix = Ix.at<int>(i, j);
			int iy = Iy.at<int>(i, j);
			M.at<int>(i, j) = sqrt((ix * ix) + (iy * iy));
			Q.at<int>(i, j) = atan2(ix, iy);
		}
	}

	imgDest1 = normalizare(M);
	imgDest2 = normalizare(Q);
	IxNormalizat = normalizare(Ix);
	IyNormalizat = normalizare(Iy);

	imshow("destinatie M", imgDest1);
	imshow("destinatie Teta", imgDest2);
	imshow("destinatie Ix", IxNormalizat);
	imshow("destinatie Iy", IyNormalizat);
	waitKey(0);
}

int Medie[3][3] = {
	{1, 1, 1},
	{1, 1, 1},
	{1, 1, 1}
};

int Gauss[3][3] = {
	{1, 2, 1},
	{2, 4, 2},
	{1, 2, 1}
};

int treceSus1[3][3] = {
	{0, -1, 0},
	{-1, 4, -1},
	{0, -1, 0}
};

int treceSus2[3][3] = {
	{0, -1, 0},
	{-1, 5, -1},
	{0, -1, 0}
};

int treceSus3[3][3] = {
	{-1, -1, -1},
	{-1, 9, -1},
	{-1, -1, -1}
};

void Canny() {
	Mat img = imread("Images/cameraman.bmp", IMREAD_GRAYSCALE);
	Mat Ix = Mat(img.rows, img.cols, CV_32SC1);
	Mat Iy = Mat(img.rows, img.cols, CV_32SC1);
	Mat M = Mat(img.rows, img.cols, CV_32SC1);
	Mat Q = Mat(img.rows, img.cols, CV_32FC1);
	Mat Q_grade = Mat(img.rows, img.cols, CV_32FC1);
	Mat imgGauss = Mat(img.rows, img.cols, CV_8UC1);
	Mat nonMaxNormalizat = Mat(img.rows, img.cols, CV_8UC1);
	Mat mNorm = Mat(img.rows, img.cols, CV_8UC1);
	Mat nonMax = Mat(img.rows, img.cols, CV_32SC1);
	Mat muchii = Mat::zeros(img.size(), CV_8UC1);

	imgGauss = filtruGaussianReturn(img);
	Ix = filtreTreceSusParametrizat(Dx, imgGauss);
	Iy = filtreTreceSusParametrizat(Dy, imgGauss);

	for (int i = 1; i < imgGauss.rows-1; i++) {
		for (int j = 1; j < imgGauss.cols-1; j++) {
			int ix = Ix.at<int>(i, j);
			int iy = Iy.at<int>(i, j);
			M.at<int>(i, j) = sqrt((ix * ix) + (iy * iy));
			Q.at<float>(i, j) = atan2(iy, ix);
		}
	}
	

	for (int i = 1; i < imgGauss.rows-1; i++) {
		for (int j = 1; j < imgGauss.cols-1; j++) {
			float q = Q.at<float>(i, j);
			if (q < 0) {
				q += 2 * PI;
			}
			Q_grade.at<float>(i, j) = (q * 180) / PI;
		}
	}

	for (int i = 1; i < imgGauss.rows-1; i++) {
		for (int j = 1; j < imgGauss.cols-1; j++) {
			float q = Q_grade.at<float>(i, j);
			if ((q >= 0 && q <= 22.5) || q>337.5 || (q>157.5 && q<=202.5)) {
				int m = M.at<int>(i, j);
				int m1 = M.at<int>(i, j-1);
				int m2 = M.at<int>(i, j+1);
				if (m >= m1 && m >= m2) {
					nonMax.at<int>(i, j) = m;
				}
				else {
					nonMax.at<int>(i, j) = 0;
				}
			}
			if ((q > 22.5 && q <= 67.5) || (q > 202.5 && q <= 247.5)) {
				int m = M.at<int>(i, j);
				int m1 = M.at<int>(i - 1, j + 1);
				int m2 = M.at<int>(i + 1, j - 1);
				if (m >= m1 && m >= m2) {
					nonMax.at<int>(i, j) = m;
				}
				else {
					nonMax.at<int>(i, j) = 0;
				}
			}
			if ((q >67.5 && q <= 112.5)  || (q > 247.5 && q <= 292.5)) {
				int m = M.at<int>(i, j);
				int m1 = M.at<int>(i - 1, j);
				int m2 = M.at<int>(i + 1, j);
				if (m >= m1 && m >= m2) {
					nonMax.at<int>(i, j) = m;
				}
				else {
					nonMax.at<int>(i, j) = 0;
				}
			}
			if ((q > 112.5 && q <= 157.5) || (q > 292.5 && q <= 337.5)) {
				int m = M.at<int>(i, j);
				int m1 = M.at<int>(i - 1, j - 1);
				int m2 = M.at<int>(i + 1, j + 1);
				if (m >= m1 && m >= m2) {
					nonMax.at<int>(i, j) = m;
				}
				else {
					nonMax.at<int>(i, j) = 0;
				}
			}
			
		}
	}
	nonMaxNormalizat = normalizare(nonMax);

	int* hist = (int*)(calloc(256, sizeof(int)));
	for (int i = 0; i < nonMax.rows; i++) {
		for (int j = 0; j < nonMax.cols; j++) {
			hist[nonMaxNormalizat.at<uchar>(i, j)]++;	
		}
	}

	double p = 0.1;
	int nrNonMuchie = (1 - p) * (img.rows * img.cols - hist[0]);
	int HighT;
	int sum = 0;

	for (int k = 1; k <= 255; k++) {
		sum += hist[k];
		if (sum > nrNonMuchie) {
			HighT = k;
			break;
		}
	}
	double k = 0.2;
	int LowT = k * HighT;

	std::cout << "HighT=" << HighT << "   " << "LowT=" << LowT;

	

	for (int i = 0; i < nonMaxNormalizat.rows; i++) {
		for (int j = 0; j < nonMaxNormalizat.cols; j++) {
			if (nonMaxNormalizat.at<uchar>(i, j) >= HighT) {
				muchii.at<uchar>(i, j) = 255; //muchie tare
			}
			else if (nonMaxNormalizat.at<uchar>(i, j) >= LowT) {
				muchii.at<uchar>(i, j) = 128; //muchie slaba
			}
		}
	}

	std::queue<Point> q;

	for (int i = 0; i < muchii.rows; i++) {
		for (int j = 0; j < muchii.cols; j++) {
			if (muchii.at<uchar>(i, j) == 255) {
				q.push(Point(j, i));
			}
		}
	}

	int dx[] = { -1, -1, 0, 1, 1, 1, 0, -1 };
	int dy[] = { 0, 1, 1, 1, 0, -1, -1, -1 };

	while (!q.empty()) {
		Point p = q.front();
		q.pop();

		for (int k = 0; k < 8; k++) {
			int nx = p.x + dx[k];
			int ny = p.y + dy[k];

			if (nx >= 0 && nx < muchii.cols && ny >= 0 && ny < muchii.rows) {
				if (muchii.at<uchar>(ny, nx) == 128) {
					muchii.at<uchar>(ny, nx) = 255;
					q.push(Point(nx, ny));
				}
			}
		}
	}

	for (int i = 0; i < muchii.rows; i++) {
		for (int j = 0; j < muchii.cols; j++) {
			if (muchii.at<uchar>(i, j) == 128) {
				muchii.at<uchar>(i, j) = 0;
			}
		}
	}

	imshow("destinatie", muchii);
	waitKey(0);
}

Mat binarizareAutomataParametrizata(const Mat img) {
	Mat binarizata = Mat(img.rows, img.cols, CV_8UC1);
	int* hist = (int*)(calloc(256, sizeof(int)));
	int Imin = 255;
	int Imax = 0;
	float error = 0.3;
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			hist[img.at<uchar>(i, j)]++;
		}
	}

	while (hist[Imin] == 0 && Imin < 255) {
		Imin++;
	}
		
	while (hist[Imax] == 0 && Imax > 0) {
		Imax--;
	}
	
	double t1, t2;
	t1 = (Imax + Imin) / 2.0;
	t2 = t1;

	while (true) {
		t1 = t2;
		double g1, g2;
		g1 = g2 = 0;
		double n1 = 0, n2 = 0, sum1 = 0, sum2 = 0;

		for (int i = Imin; i <= (int)t1; i++) {
			n1 += hist[i];
			sum1 += i * hist[i];
		}
			
		for (int i = (int)t1 + 1; i <= Imax; i++) {
			n2 += hist[i];
			sum2 += i * hist[i];
		}
			
		if (n1 == 0 || n2 == 0) break;

		g1 = sum1 / n1;
		g2 = sum2 / n2;
		t2 = (g1 + g2) / 2.0;

		if (fabs(t2 - t1) < error)
			break;
	}

	
	for (int i = 0; i < img.rows; i++)
		for (int j = 0; j < img.cols; j++)
			if (img.at<uchar>(i, j) < t2)
				binarizata.at<uchar>(i, j) = 0;
			else
				binarizata.at<uchar>(i, j) = 255;

	return binarizata;
}

Mat CannyReturn(Mat img) {
	Mat Ix = Mat(img.rows, img.cols, CV_32SC1);
	Mat Iy = Mat(img.rows, img.cols, CV_32SC1);
	Mat M = Mat(img.rows, img.cols, CV_32SC1);
	Mat Q = Mat(img.rows, img.cols, CV_32FC1);
	Mat Q_grade = Mat(img.rows, img.cols, CV_32FC1);
	Mat imgGauss = Mat(img.rows, img.cols, CV_8UC1);
	Mat nonMaxNormalizat = Mat(img.rows, img.cols, CV_8UC1);
	Mat mNorm = Mat(img.rows, img.cols, CV_8UC1);
	Mat nonMax = Mat(img.rows, img.cols, CV_32SC1);
	Mat muchii = Mat::zeros(img.size(), CV_8UC1);

	imgGauss = filtruGaussianReturn(img);
	Ix = filtreTreceSusParametrizat(Dx, imgGauss);
	Iy = filtreTreceSusParametrizat(Dy, imgGauss);

	for (int i = 1; i < imgGauss.rows - 1; i++) {
		for (int j = 1; j < imgGauss.cols - 1; j++) {
			int ix = Ix.at<int>(i, j);
			int iy = Iy.at<int>(i, j);
			M.at<int>(i, j) = sqrt((ix * ix) + (iy * iy));
			Q.at<float>(i, j) = atan2(iy, ix);
		}
	}


	for (int i = 1; i < imgGauss.rows - 1; i++) {
		for (int j = 1; j < imgGauss.cols - 1; j++) {
			float q = Q.at<float>(i, j);
			if (q < 0) {
				q += 2 * PI;
			}
			Q_grade.at<float>(i, j) = (q * 180) / PI;
		}
	}

	for (int i = 1; i < imgGauss.rows - 1; i++) {
		for (int j = 1; j < imgGauss.cols - 1; j++) {
			float q = Q_grade.at<float>(i, j);
			if ((q >= 0 && q <= 22.5) || q > 337.5 || (q > 157.5 && q <= 202.5)) {
				int m = M.at<int>(i, j);
				int m1 = M.at<int>(i, j - 1);
				int m2 = M.at<int>(i, j + 1);
				if (m >= m1 && m >= m2) {
					nonMax.at<int>(i, j) = m;
				}
				else {
					nonMax.at<int>(i, j) = 0;
				}
			}
			if ((q > 22.5 && q <= 67.5) || (q > 202.5 && q <= 247.5)) {
				int m = M.at<int>(i, j);
				int m1 = M.at<int>(i - 1, j + 1);
				int m2 = M.at<int>(i + 1, j - 1);
				if (m >= m1 && m >= m2) {
					nonMax.at<int>(i, j) = m;
				}
				else {
					nonMax.at<int>(i, j) = 0;
				}
			}
			if ((q > 67.5 && q <= 112.5) || (q > 247.5 && q <= 292.5)) {
				int m = M.at<int>(i, j);
				int m1 = M.at<int>(i - 1, j);
				int m2 = M.at<int>(i + 1, j);
				if (m >= m1 && m >= m2) {
					nonMax.at<int>(i, j) = m;
				}
				else {
					nonMax.at<int>(i, j) = 0;
				}
			}
			if ((q > 112.5 && q <= 157.5) || (q > 292.5 && q <= 337.5)) {
				int m = M.at<int>(i, j);
				int m1 = M.at<int>(i - 1, j - 1);
				int m2 = M.at<int>(i + 1, j + 1);
				if (m >= m1 && m >= m2) {
					nonMax.at<int>(i, j) = m;
				}
				else {
					nonMax.at<int>(i, j) = 0;
				}
			}

		}
	}
	nonMaxNormalizat = normalizare(nonMax);

	int* hist = (int*)(calloc(256, sizeof(int)));
	for (int i = 0; i < nonMax.rows; i++) {
		for (int j = 0; j < nonMax.cols; j++) {
			hist[nonMaxNormalizat.at<uchar>(i, j)]++;
		}
	}

	double p = 0.1;
	int nrNonMuchie = (1 - p) * (img.rows * img.cols - hist[0]);
	int HighT;
	int sum = 0;

	for (int k = 1; k <= 255; k++) {
		sum += hist[k];
		if (sum > nrNonMuchie) {
			HighT = k;
			break;
		}
	}
	double k = 0.2;
	int LowT = k * HighT;


	for (int i = 0; i < nonMaxNormalizat.rows; i++) {
		for (int j = 0; j < nonMaxNormalizat.cols; j++) {
			if (nonMaxNormalizat.at<uchar>(i, j) >= HighT) {
				muchii.at<uchar>(i, j) = 255; //muchie tare
			}
			else if (nonMaxNormalizat.at<uchar>(i, j) >= LowT) {
				muchii.at<uchar>(i, j) = 128; //muchie slaba
			}
		}
	}

	std::queue<Point> q;

	for (int i = 0; i < muchii.rows; i++) {
		for (int j = 0; j < muchii.cols; j++) {
			if (muchii.at<uchar>(i, j) == 255) {
				q.push(Point(j, i));
			}
		}
	}

	int dx[] = { -1, -1, 0, 1, 1, 1, 0, -1 };
	int dy[] = { 0, 1, 1, 1, 0, -1, -1, -1 };

	while (!q.empty()) {
		Point p = q.front();
		q.pop();

		for (int k = 0; k < 8; k++) {
			int nx = p.x + dx[k];
			int ny = p.y + dy[k];

			if (nx >= 0 && nx < muchii.cols && ny >= 0 && ny < muchii.rows) {
				if (muchii.at<uchar>(ny, nx) == 128) {
					muchii.at<uchar>(ny, nx) = 255;
					q.push(Point(nx, ny));
				}
			}
		}
	}

	for (int i = 0; i < muchii.rows; i++) {
		for (int j = 0; j < muchii.cols; j++) {
			if (muchii.at<uchar>(i, j) == 128) {
				muchii.at<uchar>(i, j) = 0;
			}
		}
	}

	return muchii;
}



std::map<std::string, std::vector<std::vector<cv::Point>>> loadParkingPolygons(const std::string& filename) {
	std::ifstream file(filename);
	std::map<std::string, std::vector<std::vector<cv::Point>>> data;
	std::string line;

	while (std::getline(file, line)) {
		std::stringstream ss(line);
		std::string imageName;
		if (std::getline(ss, imageName, ':')) {
			std::string coords;
			std::getline(ss, coords); 
			std::stringstream coordStream(coords);
			std::string pointStr;
			std::vector<cv::Point> polygon;

			while (std::getline(coordStream, pointStr, ';')) {
				int x, y;
				std::replace(pointStr.begin(), pointStr.end(), ',', ' ');
				std::stringstream pointStream(pointStr);
				pointStream >> x >> y;
				polygon.emplace_back(x, y);
			}

			data[imageName].push_back(polygon);
		}
	}

	return data;
}

void drawLine(cv::Mat& img, cv::Point p1, cv::Point p2, cv::Scalar culoare, int grosime = 3) {
	int x1 = p1.x;
	int y1 = p1.y;
	int x2 = p2.x;
	int y2 = p2.y;

	int dx = abs(x2 - x1);
	int dy = abs(y2 - y1);

	int sx = (x1 < x2) ? 1 : -1;
	int sy = (y1 < y2) ? 1 : -1;

	int err = dx - dy;

	int r = grosime / 2; 

	while (true) {
		for (int yy = -r; yy <= r; yy++) {
			for (int xx = -r; xx <= r; xx++) {
				int nx = x1 + xx;
				int ny = y1 + yy;
				if (nx >= 0 && nx < img.cols && ny >= 0 && ny < img.rows) {
					img.at<cv::Vec3b>(ny, nx)[0] = (uchar)culoare[0];
					img.at<cv::Vec3b>(ny, nx)[1] = (uchar)culoare[1];
					img.at<cv::Vec3b>(ny, nx)[2] = (uchar)culoare[2];
				}
			}
		}

		if (x1 == x2 && y1 == y2)
			break;

		int e2 = 2 * err;
		if (e2 > -dy) {
			err -= dy;
			x1 += sx;
		}
		if (e2 < dx) {
			err += dx;
			y1 += sy;
		}
	}
}


void verificaLocuriParcareCuProcente(const cv::Mat& imaginePreprocesata, const std::vector<std::vector<cv::Point>>& poligoane) {
	Mat rezultat;
	cvtColor(imaginePreprocesata, rezultat, cv::COLOR_GRAY2BGR);

	double prag = 22.0; 

	for (const auto& poli : poligoane) {
		Mat masca = cv::Mat::zeros(imaginePreprocesata.size(), CV_8UC1);
		fillPoly(masca, std::vector<std::vector<cv::Point>>{poli}, Scalar(255));

		int pixeliAlbi = 0;
		int totalPixeli = 0;

		for (int y = 0; y < masca.rows; y++) {
			for (int x = 0; x < masca.cols; x++) {
				if (masca.at<uchar>(y, x) == 255) {
					totalPixeli++;
					if (imaginePreprocesata.at<uchar>(y, x) > 0) {
						pixeliAlbi++;
					}
				}
			}
		}

		double procentAlb = 0.0;
		if (totalPixeli > 0) {
			procentAlb = (100.0 * pixeliAlbi) / totalPixeli;
		}

		Scalar culoare;
		if (procentAlb >= prag) {
			culoare = cv::Scalar(0, 0, 255);  
		}
		else {
			culoare = cv::Scalar(0, 255, 0);  
		}

		for (size_t i = 0; i < poli.size(); i++) {
			cv::Point p1 = poli[i];
			cv::Point p2 = poli[(i + 1) % poli.size()]; // ultimul punct leagă cu primul
			drawLine(rezultat, p1, p2, culoare);
		}

		char text[20];
		sprintf(text, "%.1f%%", procentAlb);
		putText(rezultat, text, cv::boundingRect(poli).tl() + cv::Point(5, 15),FONT_HERSHEY_SIMPLEX, 0.5, culoare, 1);
	}

	imshow("Rezultat locuri parcare", rezultat);
	waitKey(0);

}

void testLocuriCuProcente() {
	std::string imagineNume = "images/29.png";
	std::string fisierPoligoane = "parking_polygons_selected.txt";

	// Încarcă imaginea originală
	Mat img = imread(imagineNume);
	if (img.empty()) {
		printf("Nu s-a putut încărca imaginea %s\n", imagineNume.c_str());
		return;
	}
	imshow("1. Imagine originala", img);

	// Grayscale ponderat
	Mat imgGray = Mat(img.rows, img.cols, CV_8UC1);
	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			uchar b = img.at<Vec3b>(i, j)[0];
			uchar g = img.at<Vec3b>(i, j)[1];
			uchar r = img.at<Vec3b>(i, j)[2];
			imgGray.at<uchar>(i, j) = b * 0.12 + g * 0.58 + r * 0.29;
		}
	}
	imshow("2. Grayscale ponderat", imgGray);


	// Canny edge detection
	Mat imgCanny = CannyReturn(imgGray);
	imshow("3. Canny", imgCanny);

	// Dilatare
	Mat imgDilatata = Mat(imgCanny.rows, imgCanny.cols, CV_8UC1, Scalar(0)); 

	int di[8] = { -1, -1, -1,  0, 0, 1, 1, 1 };
	int dj[8] = { -1,  0,  1, -1, 1, -1, 0, 1 };

	for (int i = 0; i < imgCanny.rows; i++) {
		for (int j = 0; j < imgCanny.cols; j++) {
			if (imgCanny.at<uchar>(i, j) == 255) {  
				imgDilatata.at<uchar>(i, j) = 255;  
				for (int k = 0; k < 8; k++) {
					int x = i + di[k];
					int y = j + dj[k];
					if (x >= 0 && x < imgCanny.rows && y >= 0 && y < imgCanny.cols) {
						imgDilatata.at<uchar>(x, y) = 255;
					}
				}
			}
		}
	}
	imshow("4. Dilatare1", imgDilatata);

	// Dilatare2
	Mat imgDilatata2 = Mat(imgCanny.rows, imgCanny.cols, CV_8UC1, Scalar(0)); 

	for (int i = 0; i < imgDilatata.rows; i++) {
		for (int j = 0; j < imgDilatata.cols; j++) {
			if (imgDilatata.at<uchar>(i, j) == 255) {  
				imgDilatata2.at<uchar>(i, j) = 255;  
				for (int k = 0; k < 8; k++) {
					int x = i + di[k];
					int y = j + dj[k];
					if (x >= 0 && x < imgDilatata.rows && y >= 0 && y < imgDilatata.cols) {
						imgDilatata2.at<uchar>(x, y) = 255;
					}
				}
			}
		}
	}
	imshow("5. Dilatare2", imgDilatata2);

	auto poligoane = loadParkingPolygons(fisierPoligoane)[imagineNume];

	verificaLocuriParcareCuProcente(imgDilatata2, poligoane);
}


void testPolygonsView() {
	std::string polygonFile = "parking_polygons_selected.txt";
	auto parkingPolygons = loadParkingPolygons(polygonFile);

	std::string imgName = "images/29.png";
	cv::Mat img = cv::imread(imgName);
	if (img.empty()) {
		printf("Nu s-a putut încărca imaginea %s\n", imgName.c_str());
		return;
	}

	for (const auto& poly : parkingPolygons[imgName]) {
		const std::vector<cv::Point>& points = poly;
		cv::polylines(img, points, true, cv::Scalar(0, 255, 0), 2);
	}

	cv::imshow("Poligoane parcare", img);
	cv::waitKey(0);
}


int main()
{
	cv::utils::logging::setLogLevel(cv::utils::logging::LOG_LEVEL_FATAL);
	projectPath = _wgetcwd(0, 0);

	int op;
	do
	{
		system("cls");
		destroyAllWindows();
		printf("Menu:\n");
		printf(" 1 - Open image\n");
		printf(" 2 - Open BMP images from folder\n");
		printf(" 3 - Image negative\n");
		printf(" 4 - Image negative (fast)\n");
		printf(" 5 - BGR->Gray\n");
		printf(" 6 - BGR->Gray (fast, save result to disk) \n");
		printf(" 7 - BGR->HSV\n");
		printf(" 8 - Resize image\n");
		printf(" 9 - Canny edge detection\n");
		printf(" 10 - Edges in a video sequence\n");
		printf(" 11 - Snap frame from live video\n");
		printf(" 12 - Mouse callback demo\n");
		printf(" 13 - Negative Image\n");
		printf(" 14 - nivelGriFactorAditiv\n");
		printf(" 15 - nivelGriFactorMultiplicativ\n");
		printf(" 16 - imagineColorARVG\n");
		printf(" 17 - matriceInversata\n");
		printf(" 18 - oglindireImagine\n");
		printf(" 19 - oglindireImagineJos\n");
		printf(" 20 - oglindireImagineColor\n");
		printf(" 21 - oglindireImagineCamera\n");
		printf(" 22 - imagineDescompusa\n");
		printf(" 23 - imagineDescompusaMedia\n");
		printf(" 24 - imagineDescompusaPonderata\n");
		printf(" 25 - imagineBinara\n");
		printf(" 26 - imagineHSV\n");
		printf(" 27 - histograma\n");
		printf(" 28 - imagineMultiLevelThreshold\n");
		printf(" 29 - imagineFloydSteinberg\n");
		printf(" 30 - trasaturiGeometrice\n");
		printf(" 31 - traversare\n");
		printf(" 32 - urmarireContur\n");
		printf(" 33 - dilatarea\n");
		printf(" 34 - eroziune\n");
		printf(" 35 - deschidere\n");
		printf(" 36 - inchidere\n");
		printf(" 37 - intensitateMedieDeviatieStandard\n");
		printf(" 38 - binarizareAutomata\n");
		printf(" 39 - contrast\n");
		printf(" 40 - corectieGamma\n");
		printf(" 41 - egalizareHistograma\n");
		printf(" 42 - filtruMedie\n");
		printf(" 43 - filtruGauss\n");
		printf(" 44 - treceSus1\n");
		printf(" 45 - treceSus2\n");
		printf(" 46 - treceSus3\n");
		printf(" 47 - filtreSpatiale\n");
		printf(" 48 - filtruGaussian\n");
		printf(" 49 - detectareParcari\n");
		printf(" 50 - gradient\n");
		printf(" 51 - Canny\n");
		printf(" 52 - testarePoligoane\n");
		printf(" 0 - Exit\n\n");
		printf("Option: ");
		scanf("%d", &op);
		switch (op)
		{
		case 1:
			testOpenImage();
			break;
		case 2:
			testOpenImagesFld();
			break;
		case 3:
			testNegativeImage();
			break;
		case 4:
			testNegativeImageFast();
			break;
		case 5:
			testColor2Gray();
			break;
		case 6:
			testImageOpenAndSave();
			break;
		case 7:
			testBGR2HSV();
			break;
		case 8:
			testResize();
			break;
		case 9:
			testCanny();
			break;
		case 10:
			testVideoSequence();
			break;
		case 11:
			testSnap();
			break;
		case 12:
			testMouseClick();
			break;
		case 13:
			negative_image();
			break;
		case 14:
			nivelGriFactorAditiv();
			break;
		case 15:
			nivelGriFactorMultiplicativ();
			break;
		case 16:
			imagineColorARVG();
			break;
		case 17:
			matriceInversata();
			break;
		case 18:
			oglindireImagine();
			break;
		case 19:
			oglindireImagineJos();
			break;
		case 20:
			oglindireImagineColor();
			break;
		case 21:
			oglindireImagineCamera();
			break;
		case 22:
			imagineDescompusa();
			break;
		case 23:
			imagineDescompusaMedia();
			break;
		case 24:
			imagineDescompusaPonderata();
			break;
		case 25:
			imagineBinara();
			break;
		case 26:
			imagineHSV();
			break;
		case 27:
			histograma();
			break;
		case 28:
			imagineMultiLevelThreshold();
			break;
		case 29:
			Floyd_Steinberg();
			break;
		case 30:
			trasaturiGeometrice();
			break;
		case 31:
			traversareLatime();
			break;
		case 32:
			urmarireContur();
			break;
		case 33:
			dilatarea();
			break;
		case 34:
			eroziunea();
			break;
		case 35:
			deschidere();
			break;
		case 36:
			inchidere();
			break;
		case 37:
			intensitateMedieDeviatieStandard();
			break;
		case 38:
			binarizareAutomata();
			break;
		case 39:
			contrast();
			break;
		case 40:
			corectieGamma();
			break;
		case 41:
			egalizareHistograma();
			break;
		case 42:
			filtreTreceJos(Medie);
			break;
		case 43:
			filtreTreceJos(Gauss);
			break;
		case 44:
			filtreTreceSus(treceSus1);
			break;
		case 45:
			filtreTreceSus(treceSus2);
			break;
		case 46:
			filtreTreceSus(treceSus3);
			break;
		case 47:
			filtreSpatiale();
			break;
		case 48:
			filtruGaussian();
			break;
		case 49:
			testLocuriCuProcente();
			break;
		case 50:
			gradient();
			break;
		case 51:
			Canny();
			break;
		case 52:
			testPolygonsView();
			break;

		}
	} while (op != 0);
	return 0;
}