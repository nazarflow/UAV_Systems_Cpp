#include <iostream>
#include <opencv2/opencv.hpp>

// Початкові значення слайдерів (Trackbars)
int h_min = 0, h_max = 179;
int s_min = 0, s_max = 255;
int v_min = 0, v_max = 255;

int main() {
    cv::VideoCapture cap("videoplayback_1.mp4");

    if (!cap.isOpened()) {
        std::cerr << "Error with open video/camera stream" << std::endl;
        return -1;
    }

    // Створюємо вікно з трекбарами для зручного підбору HSV в реальному часі
    const std::string trackbarWin = "HSV Controls";
    cv::namedWindow(trackbarWin, cv::WINDOW_AUTOSIZE);

    cv::createTrackbar("Hue Min", trackbarWin, &h_min, 179);
    cv::createTrackbar("Hue Max", trackbarWin, &h_max, 179);
    cv::createTrackbar("Sat Min", trackbarWin, &s_min, 255);
    cv::createTrackbar("Sat Max", trackbarWin, &s_max, 255);
    cv::createTrackbar("Val Min", trackbarWin, &v_min, 255);
    cv::createTrackbar("Val Max", trackbarWin, &v_max, 255);

    cv::Mat frame, blurred, hsv_frame, mask;

    while (true) {
        cap >> frame;

        if (frame.empty()) {
            cap.set(cv::CAP_PROP_POS_FRAMES, 0);
            continue;
        }

        cv::GaussianBlur(frame, blurred, cv::Size(5, 5), 0);

        cv::cvtColor(blurred, hsv_frame, cv::COLOR_BGR2HSV);

        cv::Scalar lower_bound(h_min, s_min, v_min);
        cv::Scalar upper_bound(h_max, s_max, v_max);
        cv::inRange(hsv_frame, lower_bound, upper_bound, mask);

       
        cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(5, 5));
        cv::morphologyEx(mask, mask, cv::MORPH_OPEN, kernel);

        cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel);

        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        cv::Mat detectionFrame = frame.clone();
        for (size_t i = 0; i < contours.size(); i++) {
            double area = cv::contourArea(contours[i]);
            if (area > 150.0) {
                cv::Rect boundingBox = cv::boundingRect(contours[i]);
                cv::rectangle(detectionFrame, boundingBox, cv::Scalar(0, 255, 0), 2);
                cv::putText(detectionFrame, "Target", cv::Point(boundingBox.x, boundingBox.y - 5),
                            cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0, 255, 0), 2);
            }
        }

        cv::imshow("Target Mask", mask);
        cv::imshow("Target Detection View", detectionFrame);

        char c = (char)cv::waitKey(25);
        if (c == 27 || c == 'q') {
            break;
        }
    }

    cap.release();
    cv::destroyAllWindows();

    return 0;
}