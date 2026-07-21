#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main() {
    string filename;
    Mat image, processed;

    cout << "===== IMAGE PROCESSING TOOL =====\n";

    // Load Image
    cout << "Enter image file path: ";
    cin >> filename;

    image = imread(filename);

    if (image.empty()) {
        cout << "Error: Could not load image!\n";
        return 1;
    }

    processed = image.clone();

    int choice;

    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Display Image\n";
        cout << "2. Convert to Grayscale\n";
        cout << "3. Blur Image\n";
        cout << "4. Sharpen Image\n";
        cout << "5. Adjust Brightness\n";
        cout << "6. Adjust Contrast\n";
        cout << "7. Crop Image\n";
        cout << "8. Resize Image\n";
        cout << "9. Save Image\n";
        cout << "10. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            // Display Image
            imshow("Image Processing Tool", processed);
            waitKey(0);
            destroyAllWindows();
            break;

        case 2:
            // Grayscale
            cvtColor(processed, processed, COLOR_BGR2GRAY);

            cout << "Image converted to grayscale.\n";

            imshow("Grayscale Image", processed);
            waitKey(0);
            destroyAllWindows();
            break;

        case 3:
            // Blur
            GaussianBlur(
                processed,
                processed,
                Size(5, 5),
                0
            );

            cout << "Blur filter applied.\n";

            imshow("Blurred Image", processed);
            waitKey(0);
            destroyAllWindows();
            break;

        case 4:
            // Sharpen
            {
                Mat sharpened;

                Mat kernel = (Mat_<float>(3, 3) <<
                    0, -1, 0,
                    -1, 5, -1,
                    0, -1, 0
                );

                filter2D(
                    processed,
                    sharpened,
                    -1,
                    kernel
                );

                processed = sharpened;

                cout << "Sharpen filter applied.\n";

                imshow("Sharpened Image", processed);
                waitKey(0);
                destroyAllWindows();
            }
            break;

        case 5:
            // Brightness
            {
                int brightness;

                cout << "Enter brightness value (-100 to 100): ";
                cin >> brightness;

                processed.convertTo(
                    processed,
                    -1,
                    1,
                    brightness
                );

                cout << "Brightness adjusted.\n";
            }
            break;

        case 6:
            // Contrast
            {
                double contrast;

                cout << "Enter contrast value (0.5 to 3.0): ";
                cin >> contrast;

                processed.convertTo(
                    processed,
                    -1,
                    contrast,
                    0
                );

                cout << "Contrast adjusted.\n";
            }
            break;

        case 7:
            // Crop
            {
                int x, y, width, height;

                cout << "Enter x coordinate: ";
                cin >> x;

                cout << "Enter y coordinate: ";
                cin >> y;

                cout << "Enter width: ";
                cin >> width;

                cout << "Enter height: ";
                cin >> height;

                if (x >= 0 && y >= 0 &&
                    x + width <= processed.cols &&
                    y + height <= processed.rows) {

                    Rect roi(x, y, width, height);

                    processed = processed(roi).clone();

                    cout << "Image cropped successfully.\n";
                }
                else {
                    cout << "Invalid crop dimensions!\n";
                }
            }
            break;

        case 8:
            // Resize
            {
                int width, height;

                cout << "Enter new width: ";
                cin >> width;

                cout << "Enter new height: ";
                cin >> height;

                resize(
                    processed,
                    processed,
                    Size(width, height)
                );

                cout << "Image resized successfully.\n";
            }
            break;

        case 9:
            // Save Image
            {
                string output;

                cout << "Enter output filename: ";
                cin >> output;

                if (imwrite(output, processed)) {
                    cout << "Image saved successfully!\n";
                }
                else {
                    cout << "Error saving image!\n";
                }
            }
            break;

        case 10:
            cout << "Exiting Image Processing Tool...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 10);

    return 0;
}