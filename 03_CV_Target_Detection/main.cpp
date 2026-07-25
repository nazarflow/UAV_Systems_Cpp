#include <iostream>
#include <opencv2/opencv.hpp>

int main(){
    cv::VideoCapture cap("videoplayback.mp4");

    if (!cap.isOpened()){
        std::cerr << "Error with open video/camera stream" << std::endl;
        return -1; // Повертаємо -1 (помилка), а не false, бо main має тип int
    }
    else {
        std::cout << " Good! " << std::endl;
    }

    cv::Mat frame;

    while (true){
        cap >> frame;

        if(frame.empty()){
            std::cout << " ------- " << std::endl;
            break; // Відео закінчилось, виходимо з циклу
        }

        cv::imshow("Target Detection View", frame);
        
        char c = (char)cv::waitKey(25);
        if (c == 27 || c == 'q') {
            break; // Користувач натиснув ESC або 'q', виходимо з циклу
        }
    } 

    cap.release();
    cv::destroyAllWindows();

    return 0;
}