#include <iostream>
#include <opencv2/opencv.hpp>
#include <string>

class ImageProcessor {
private:
  cv::Mat image;

public:
  bool load(const std::string &path) {
    image = cv::imread(path, cv::IMREAD_COLOR);
    if (image.empty()) {
      std::cerr << "Failed to load image:" << path << std::endl;
      return false;
    }
    return true;
  }

  void modifyRGB() {
    if (image.empty()) {
      std::cerr << "Image not loaded!" << std::endl;
      return;
    }

    for (int y = 0; y < image.rows; ++y) {
      for (int x = 0; x < image.cols; ++x) {
        cv::Vec3b &pixel = image.at<cv::Vec3b>(y, x);
        // Invert the RGB values
        pixel[2] = 255 - pixel[2]; // Red
        pixel[1] = 255 - pixel[1]; // Green
        pixel[0] = 255 - pixel[0]; // Blue}
      }
    }
  }
  void save(const std::string &outputPath) const {
    if (image.empty()) {
      std::cerr << "No image to save!" << std::endl;
      return;
    }
    cv::imwrite(outputPath, image);
    std::cout << "Saved modified image: " << outputPath << std::endl;
  }
};

int main() {
  ImageProcessor processor;
  if (!processor.load("./img/4/background.jpg"))
    return 1;

  // Increase red by 30, decrease green by 10, blue stays same
  processor.modifyRGB();
  processor.save("./img/4/out.png");

  return 0;
}
