#include <opencv2/opencv.hpp>
using namespace cv;
using namespace std;


int hmin = 0, smin = 20, vmin = 20;
int hmax = 22, smax = 255, vmax = 255;

int main()
{
    Mat img1 = imread("picture/1.jpg");
    Mat img2 = imread("picture/2.jpg");
    Mat img3 = imread("picture/3.jpg");
    Mat img4 = imread("picture/4.jpg");
    Mat img5 = imread("picture/5.jpg");

    Mat imgHSV1 , imgHSV2, imgHSV3, imgHSV4, imgHSV5;
    Mat imgs1 , imgs2, imgs3, imgs4 ,imgs5;
    Mat mask1 , mask2, mask3, mask4, mask5;

    int hmin = 0, smin = 20, vmin = 20;
    int hmax = 180, smax = 255, vmax = 255;

    resize(img1,imgs1,Size(0,0),0.125,0.125);
    resize(img2,imgs2,Size(0,0),0.125,0.125);
    resize(img3,imgs3,Size(0,0),0.125,0.125);
    resize(img4,imgs4,Size(0,0),0.125,0.125);
    resize(img5,imgs5,Size(0,0),0.125,0.125);
    

    cvtColor(imgs1,imgHSV1,COLOR_BGR2HSV);
    cvtColor(imgs2,imgHSV2,COLOR_BGR2HSV);
    cvtColor(imgs3,imgHSV3,COLOR_BGR2HSV);
    cvtColor(imgs4,imgHSV4,COLOR_BGR2HSV);
    cvtColor(imgs5,imgHSV5,COLOR_BGR2HSV);

    namedWindow("Trackbars",WINDOW_AUTOSIZE);
    // resizeWindow("Trackbars", 640, 200);
    createTrackbar("Hue Min", "Trackbars", &hmin, 180);
    createTrackbar("Hue Max", "Trackbars", &hmax, 180);
    createTrackbar("Sat Min", "Trackbars", &smin, 255);
    createTrackbar("Sat Max", "Trackbars", &smax, 255);
    createTrackbar("Val Min", "Trackbars", &vmin, 255);
    createTrackbar("Val Max", "Trackbars", &vmax, 255);
while (true)
{
    Scalar lower(hmin,smin,vmin);
    Scalar upper(hmax,smax,vmax);

    inRange(imgHSV1,lower,upper,mask1);
    inRange(imgHSV2,lower,upper,mask2);
    inRange(imgHSV3,lower,upper,mask3);
    inRange(imgHSV4,lower,upper,mask4);
    inRange(imgHSV5,lower,upper,mask5);

    imshow("imgs1",imgs1);
    imshow("mask1",mask1);

    imshow("imgs2",imgs2);
    imshow("mask2",mask2);

    imshow("imgs3",imgs3);
    imshow("mask3",mask3);

    imshow("imgs4",imgs4);
    imshow("mask4",mask4);

    imshow("imgs5",imgs5);
    imshow("mask5",mask5);










    waitKey(1);
}

}
