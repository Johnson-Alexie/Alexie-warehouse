#include <opencv2/opencv.hpp>
using namespace cv;
using namespace std;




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
    Mat imgBlur1, imgBlur2, imgBlur3, imgBlur4, imgBlur5;



    int hmin = 19, smin = 49, vmin = 40;
    int hmax = 180, smax = 255, vmax = 255;

    resize(img1,imgs1,Size(0,0),0.125,0.125);
    resize(img2,imgs2,Size(0,0),0.125,0.125);
    resize(img3,imgs3,Size(0,0),0.125,0.125);
    resize(img4,imgs4,Size(0,0),0.125,0.125);
    resize(img5,imgs5,Size(0,0),0.125,0.125);

    GaussianBlur(imgs1,imgBlur1,Size(5,5),3,0);
    GaussianBlur(imgs2,imgBlur2,Size(5,5),3,0);
    GaussianBlur(imgs3,imgBlur3,Size(5,5),3,0);
    GaussianBlur(imgs4,imgBlur4,Size(5,5),3,0);
    GaussianBlur(imgs5,imgBlur5,Size(5,5),3,0);
    

    cvtColor(imgBlur1,imgHSV1,COLOR_BGR2HSV);
    cvtColor(imgBlur2,imgHSV2,COLOR_BGR2HSV);
    cvtColor(imgBlur3,imgHSV3,COLOR_BGR2HSV);
    cvtColor(imgBlur4,imgHSV4,COLOR_BGR2HSV);
    cvtColor(imgBlur5,imgHSV5,COLOR_BGR2HSV);
    imshow("imgHSV5",imgHSV5);
    
    vector<Mat> ch;
    split(imgHSV5,ch);
    Ptr<CLAHE> clahe = createCLAHE(3.5,Point(10,10));
    clahe->apply(ch[2],ch[2]);
    merge(ch,imgHSV5);
    imshow("imgHSV5_CLAHE",imgHSV5);



    namedWindow("Trackbars",WINDOW_AUTOSIZE);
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

    Scalar p3low(29,60,40);
    Scalar p3upp(180,255,255);

    Scalar p4low(29,40,45);
    Scalar p4upp(160,254,200);

    inRange(imgHSV1,lower,upper,mask1);
    inRange(imgHSV2,lower,upper,mask2);
    inRange(imgHSV3,p3low,p3upp,mask3);
    inRange(imgHSV4,p4low,p4upp,mask4);
    inRange(imgHSV5,lower,upper,mask5);

    Mat kernel = getStructuringElement(MORPH_ELLIPSE, Size(1,1));
    Mat kernel2 = getStructuringElement(MORPH_ELLIPSE, Size(3,3));

    erode(mask1,mask1,kernel,Point(-1,-1),5);
    morphologyEx(mask1, mask1, MORPH_OPEN, kernel,Point(-1,-1),2);
    morphologyEx(mask1, mask1, MORPH_CLOSE, kernel);

    morphologyEx(mask2, mask2, MORPH_OPEN, kernel,Point(-1,-1),2);
    morphologyEx(mask2, mask2, MORPH_CLOSE, kernel);

    erode(mask1,mask1,kernel2,Point(-1,-1),3);
    morphologyEx(mask3, mask3, MORPH_OPEN, kernel,Point(-1,-1),4);
    morphologyEx(mask3, mask3, MORPH_CLOSE, kernel);

    morphologyEx(mask4, mask4, MORPH_OPEN, kernel,Point(-1,-1),4);
    morphologyEx(mask4, mask4, MORPH_CLOSE, kernel);

    morphologyEx(mask5, mask5, MORPH_OPEN, kernel2,Point(-1,-1),2);
    morphologyEx(mask5, mask5, MORPH_CLOSE, kernel);


    //imshow("imgs1",imgs1);
    //imshow("mask1",mask1);

    //imshow("imgs2",imgs2);
    //imshow("mask2",mask2);

    //imshow("imgs3",imgs3);
    //imshow("mask3",mask3);

    //imshow("imgs4",imgs4);
    //imshow("mask4",mask4);

    imshow("imgs5",imgs5);
    imshow("mask5",mask5);


//图一----------------------------------------------------------------------------
    Mat dist1;
    distanceTransform(mask1,dist1,DIST_L2, 5);
    normalize(dist1,dist1,0,1.0,NORM_MINMAX);

    Mat peaks8u1;
    threshold(dist1,peaks8u1,0.6,255,THRESH_BINARY);
    peaks8u1.convertTo(peaks8u1, CV_8U);


    dilate(peaks8u1, peaks8u1, kernel2,Point(-1,-1),1);
    //imshow("peaks8u1",peaks8u1);

    Mat markers1;
    int n = connectedComponents(peaks8u1, markers1);



    Mat result1  = imgs1.clone();

    int areaMin1 = 10, areaMax1 = 1000;
    int count1 = 0;
    int n_seeds1 = n-1;

    for(int i = 0;i <= n_seeds1;i++)
    {
        Mat single = (markers1 == i);
        vector<vector<Point>> cs;
        findContours(single, cs, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
        
        double area = contourArea(cs[0]);
        if (area < areaMin1 || area > areaMax1) continue;

        Point2f ctr;
        float rad;

        minEnclosingCircle(cs[0], ctr ,rad);
    
        circle(result1, ctr, rad*1.9f, Scalar(0, 255, 0), 2);

        char id[8];
        snprintf(id, sizeof(id), "%d", count1 + 1);
        putText(result1, id, ctr,
        FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 0, 255), 2);


        count1++;

    }

    char text[32];
    snprintf(text, sizeof(text), "Count: %d", count1);
    putText(result1, text, Point(20, 40),
        FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 0, 255), 2);


    imshow("result1",result1);

//图二----------------------------------------------------------------------------

    Mat dist2;
    distanceTransform(mask2,dist2,DIST_L2, 5);
    normalize(dist2,dist2,0,1.0,NORM_MINMAX);

    Mat peaks8u2;
    threshold(dist2,peaks8u2,0.4,255,THRESH_BINARY);
    peaks8u2.convertTo(peaks8u2, CV_8U);


    dilate(peaks8u2, peaks8u2, kernel2,Point(-1,-1),1);
    //imshow("peaks8u2",peaks8u2);

    Mat markers2;
    int n2 = connectedComponents(peaks8u2, markers2);

    

    Mat result2  = imgs2.clone();

    int areaMin2 = 10, areaMax2 = 40;
    int count2 = 0;
    int n_seeds2 = n2-1;

    for(int i = 0;i <= n_seeds2;i++)
    {
        Mat single = (markers2 == i);
        vector<vector<Point>> cs;
        findContours(single, cs, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
        
        double area = contourArea(cs[0]);
        if (area < areaMin2 || area > areaMax2) continue;

        double perimeter = arcLength(cs[0],true);

        double circularity = 4.0 * CV_PI * area / (perimeter * perimeter);  //圆度检测
        if(circularity < 0.65) continue;


        Point2f ctr;
        float rad;

        minEnclosingCircle(cs[0], ctr ,rad);


        circle(result2, ctr, rad*2.4f, Scalar(0, 255, 0), 2);

        char id[8];
        snprintf(id, sizeof(id), "%d", count2 + 1);
        putText(result2, id, ctr,
        FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 0, 255), 2);

        count2++;

    }

    char text2[32];1;
    snprintf(text2, sizeof(text2), "Count: %d", count2);
    putText(result2, text2, Point(20, 40),
        FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 0, 255), 2);


    imshow("result2",result2);

//图三----------------------------------------------------------------------------

    Mat dist3;
    distanceTransform(mask3,dist3,DIST_L2, 5);
    normalize(dist3,dist3,0,1.0,NORM_MINMAX);

    Mat peaks8u3;
    threshold(dist3,peaks8u3,0.25,255,THRESH_BINARY);
    peaks8u3.convertTo(peaks8u3, CV_8U);


    dilate(peaks8u3, peaks8u3, kernel2,Point(-1,-1),1);
    //imshow("peaks8u3",peaks8u3);

    Mat markers3;
    int n3 = connectedComponents(peaks8u3, markers3);

    

    Mat result3  = imgs3.clone();

    int areaMin3 = 1, areaMax3 = 100;
    int count3 = 0;
    int n_seeds3 = n3-1;

    for(int i = 0;i <= n_seeds3;i++)
    {
        Mat single = (markers3 == i);
        vector<vector<Point>> cs;
        findContours(single, cs, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
        
        double area = contourArea(cs[0]);
        if (area < areaMin3 || area > areaMax3) continue;

        double perimeter = arcLength(cs[0],true);

        double circularity = 4.0 * CV_PI * area / (perimeter * perimeter);  //圆度检测
        if(circularity < 0.65) continue;


        Point2f ctr;
        float rad;

        minEnclosingCircle(cs[0], ctr ,rad);

        if(area > 30)
        {
            circle(result3, ctr, rad*1.5f, Scalar(0, 255, 0), 2);
        }
        else
        {
            circle(result3, ctr, rad*2.5f, Scalar(0, 255, 0), 2);
        }
        
        char id[8];
        snprintf(id, sizeof(id), "%d", count3 + 1);
        putText(result3, id, ctr,
        FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 0, 255), 2);

        count3++;

    }

    char text3[32];
    snprintf(text3, sizeof(text3), "Count: %d", count3);
    putText(result3, text3, Point(20, 40),
        FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 0, 255), 2);


    imshow("result3",result3);

//图四----------------------------------------------------------------------------

    Mat dist4;
    distanceTransform(mask4,dist4,DIST_L2, 5);
    normalize(dist4,dist4,0,1.0,NORM_MINMAX);

    Mat peaks8u4;
    threshold(dist4,peaks8u4,0.3,255,THRESH_BINARY);
    peaks8u4.convertTo(peaks8u4, CV_8U);


    dilate(peaks8u4, peaks8u4, kernel2,Point(-1,-1),1);
    //imshow("peaks8u4",peaks8u4);

    Mat markers4;
    int n4 = connectedComponents(peaks8u4, markers4);

    

    Mat result4  = imgs4.clone();

    int areaMin4 = 1, areaMax4 = 70;
    int count4 = 0;
    int n_seeds4 = n4-1;

    for(int i = 0;i <= n_seeds4;i++)
    {
        Mat single = (markers4 == i);
        vector<vector<Point>> cs;
        findContours(single, cs, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
        
        double area = contourArea(cs[0]);
        if (area < areaMin4 || area > areaMax4) continue;

        double perimeter = arcLength(cs[0],true);

        double circularity = 4.0 * CV_PI * area / (perimeter * perimeter);  //圆度检测
        if(circularity < 0.52) continue;


        Point2f ctr;
        float rad;

        minEnclosingCircle(cs[0], ctr ,rad);

        if(area > 25)
        {
            circle(result4, ctr, rad*1.5f, Scalar(0, 255, 0), 2);
        }
        else
        {
            circle(result4, ctr, rad*2.5f, Scalar(0, 255, 0), 2);
        }

        char id[8];
        snprintf(id, sizeof(id), "%d", count4 + 1);
        putText(result4, id, ctr,
        FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 0, 255), 2);

        count4++;
    }

    char text4[32];
    snprintf(text4, sizeof(text4), "Count: %d", count4);
    putText(result4, text4, Point(20, 40),
        FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 0, 255), 2);


    imshow("result4",result4);

//图五----------------------------------------------------------------------------


    Mat dist5;
    distanceTransform(mask5,dist5,DIST_L2, 5);
    normalize(dist5,dist5,0,1.0,NORM_MINMAX);

    Mat peaks8u5;
    threshold(dist5,peaks8u5,0.2,255,THRESH_BINARY);
    peaks8u5.convertTo(peaks8u5, CV_8U);


    dilate(peaks8u5, peaks8u5, kernel2,Point(-1,-1),1);
    imshow("peaks8u5",peaks8u5);

    Mat markers5;
    int n5 = connectedComponents(peaks8u5, markers5);

    

    Mat result5  = imgs5.clone();

    int areaMin5 = 1, areaMax5 = 500;
    int count5 = 0;
    int n_seeds5 = n5-1;

    for(int i = 0;i <= n_seeds5 ;i++)
    {
        Mat single = (markers5 == i);
        vector<vector<Point>> cs;
        findContours(single, cs, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
        
        double area = contourArea(cs[0]);
        if (area < areaMin5 || area > areaMax5) continue;

        double perimeter = arcLength(cs[0],true);

        double circularity = 4.0 * CV_PI * area / (perimeter * perimeter);  //圆度检测
        if(circularity < 0.55) continue;


        Point2f ctr;
        float rad;

        minEnclosingCircle(cs[0], ctr ,rad);

        // if(area <= 50 && area >= 10 )
        // {
        //     circle(result5, ctr, rad*3.5f, Scalar(0, 255, 0), 2);
        // }
        // else if (area <= 10)
        // {
        //     circle(result5, ctr, rad*9.5f, Scalar(0, 255, 0), 2);
        // }
        // else if(area >= 50)
        // {
        //     circle(result5, ctr, rad*1.5f, Scalar(0, 255, 0), 2);
        // }

        circle(result5, ctr, rad*1.5f, Scalar(0, 255, 0), 2);

        char id[8];
        snprintf(id, sizeof(id), "%d", count5 + 1);
        putText(result5, id, ctr,
        FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 0, 255), 2);

        count5++;

    }

    char text5[32];
    snprintf(text5, sizeof(text5), "Count: %d", count5);
    putText(result5, text5, Point(20, 40),
        FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 0, 255), 2);


    imshow("result5",result5);


    waitKey(1);
}

}
