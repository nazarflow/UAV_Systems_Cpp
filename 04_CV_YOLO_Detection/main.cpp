#include <iostream>
#include <fstream>
#include <vector>
#include <opencv2/opencv.hpp>
#include <opencv2/dnn.hpp> 

int main() {
    std::vector<std::string> classes;
    std::ifstream ifs("coco.names");
    if (!ifs.is_open()) {
        std::cerr << "Error: no such coco.names" << std::endl;
        return -1;
    }
    std::string line;
    while (std::getline(ifs, line)) {
        classes.push_back(line);
    }

    cv::dnn::Net net = cv::dnn::readNetFromDarknet("yolov3-tiny.cfg", "yolov3-tiny.weights");
    
    net.setPreferableBackend(cv::dnn::DNN_BACKEND_OPENCV);
    net.setPreferableTarget(cv::dnn::DNN_TARGET_CPU);

    cv::VideoCapture cap("videoplayback_1.mp4");
    if (!cap.isOpened()) {
        std::cerr << "Error with open video stream" << std::endl;
        return -1;
    }

    cv::Mat frame;
    while (true) {
        cap >> frame;
        if (frame.empty()) {
            cap.set(cv::CAP_PROP_POS_FRAMES, 0); 
            continue;
        }

        cv::Mat blob;
        cv::dnn::blobFromImage(frame, blob, 1/255.0, cv::Size(416, 416), cv::Scalar(0,0,0), true, false);
        
        net.setInput(blob);

        std::vector<cv::Mat> outs;
        net.forward(outs, net.getUnconnectedOutLayersNames());

        for (size_t i = 0; i < outs.size(); ++i) {
            float* data = (float*)outs[i].data;
            for (int j = 0; j < outs[i].rows; ++j, data += outs[i].cols) {
                
                cv::Mat scores = outs[i].row(j).colRange(5, outs[i].cols);
                cv::Point classIdPoint;
                double confidence;
                cv::minMaxLoc(scores, 0, &confidence, 0, &classIdPoint);



                if (confidence > 0.5)  { 
                    if ( classes[classIdPoint.x] == "aeroplane"){
                        int centerX = (int)(data[0] * frame.cols);
                        int centerY = (int)(data[1] * frame.rows);
                        int width = (int)(data[2] * frame.cols);
                        int height = (int)(data[3] * frame.rows);
                        
                        int left = centerX - width / 2;
                        int top = centerY - height / 2;

                        cv::rectangle(frame, cv::Rect(left, top, width, height), cv::Scalar(0, 255, 0), 2);
                        
                        std::string label = classes[classIdPoint.x] + ": " + std::to_string(confidence).substr(0, 4);
                        cv::putText(frame, label, cv::Point(left, top - 10), cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 255), 2);
                    }
                }
            }
        }

        cv::imshow("YOLOv3 Target Detection", frame);

        char c = (char)cv::waitKey(1); 
        if (c == 27 || c == 'q') {
            break;
        }
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}