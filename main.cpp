//
// OpenCv Camera Face detector Test1  1405.04.16 By AHD
//

#include <opencv2/opencv.hpp>
#include <opencv2/objdetect.hpp>
#include <iostream>
#include <chrono>
#include "delay.h"

int main() {
    // Load cascades
    cv::CascadeClassifier face_cascade;
    cv::CascadeClassifier eye_cascade;
    
    // Download these files from OpenCV GitHub
    std::string face_cascade_path = "haarcascade_frontalface_default.xml";
    std::string eye_cascade_path = "haarcascade_eye.xml";
    
    if (!face_cascade.load(face_cascade_path)) {
        std::cout << "Error loading face cascade!" << std::endl;
        delay_ms(3000);
        return -1;
    }
    if (!eye_cascade.load(eye_cascade_path)) {
        std::cout << "Error loading eye cascade! (optional)" << std::endl;
    }
    
    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cout << "Error opening camera!" << std::endl;
        delay_ms(3000);
        return -1;
    }
    
    // Set camera properties
    cap.set(cv::CAP_PROP_FRAME_WIDTH, 640);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 480);
    
    std::cout << "Face & Eye Detection Started!" << std::endl;
    std::cout << "Controls: 'q' = quit, 's' = screenshot, 'f' = toggle face detection" << std::endl;
    
    cv::Mat frame, gray;
    bool detect_faces = true;
    auto last_time = std::chrono::steady_clock::now();
    int frame_count = 0;
    double fps = 0.0;
    
    while (true) {
        auto current_time = std::chrono::steady_clock::now();
        cap >> frame;
        
        if (frame.empty()) break;
        
        cv::flip(frame, frame, 1);
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        cv::equalizeHist(gray, gray);
        
        if (detect_faces) {
            std::vector<cv::Rect> faces;
            face_cascade.detectMultiScale(gray, faces, 1.1, 3, 0, cv::Size(30, 30));
            
            for (const auto& face : faces) {
                // Draw face rectangle
                cv::rectangle(frame, face, cv::Scalar(0, 255, 0), 2);
                
                // Region of interest for eyes (upper half of face)
                cv::Mat faceROI = gray(face);
                std::vector<cv::Rect> eyes;
                
                // Detect eyes within face region
                eye_cascade.detectMultiScale(
                    faceROI, eyes, 1.1, 3, 0, 
                    cv::Size(15, 15));
                
                for (const auto& eye : eyes) {
                    cv::Point eye_center(
                        face.x + eye.x + eye.width/2,
                        face.y + eye.y + eye.height/2
                    );
                    cv::circle(frame, eye_center, 
                              (eye.width + eye.height) / 4,
                              cv::Scalar(255, 0, 0), 2);
                }
                
                // Draw face center and size
                cv::Point center(face.x + face.width/2, face.y + face.height/2);
                cv::circle(frame, center, 5, cv::Scalar(0, 0, 255), -1);
                
                std::string size_text = cv::format("%dx%d", face.width, face.height);
                cv::putText(frame, size_text, 
                          cv::Point(face.x, face.y + face.height + 20),
                          cv::FONT_HERSHEY_SIMPLEX, 0.4, 
                          cv::Scalar(255, 255, 255), 1);
            }
            
            // Display count
            cv::putText(frame, "Faces: " + std::to_string(faces.size()),
                       cv::Point(10, 30), cv::FONT_HERSHEY_SIMPLEX, 
                       0.7, cv::Scalar(0, 255, 0), 2);
        }
        
        // Calculate and display FPS
        frame_count++;
        if (frame_count >= 10) {
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>
                          (current_time - last_time).count();
            fps = (frame_count * 1000.0) / duration;
            frame_count = 0;
            last_time = current_time;
        }
        
        cv::putText(frame, cv::format("FPS: %.1f", fps),
                   cv::Point(10, 60), cv::FONT_HERSHEY_SIMPLEX, 
                   0.5, cv::Scalar(255, 255, 0), 1);
        
        cv::imshow("Face & Eye Detection", frame);
        
        char key = (char)cv::waitKey(1);
        if (key == 'q' || key == 27) break;
        else if (key == 's') {
            std::string filename = "face_detection_" + 
                                  std::to_string(std::time(nullptr)) + ".png";
            cv::imwrite(filename, frame);
            std::cout << "Saved: " << filename << std::endl;
        }
        else if (key == 'f') {
            detect_faces = !detect_faces;
            std::cout << "Face detection: " << 
                     (detect_faces ? "ON" : "OFF") << std::endl;
        }
    }
    
    cap.release();
    cv::destroyAllWindows();
    return 0;
}
