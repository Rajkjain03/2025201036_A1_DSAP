// Question 1: Seam Carving
// For image processing functions like cvtColor
#include <opencv2/highgui.hpp> // Often useful for displaying images
#include <opencv2/core.hpp>    // Core OpenCV functionalities
#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp> 
#include<iostream>
using namespace std;
using namespace cv;

Mat VerticalSeamHandleFunction(const Mat &image, const Mat& energyMap) {
    int rows = energyMap.rows;
    int cols = energyMap.cols;
    
    // Create dp to store the (energy + best above) sum 
    Mat dp(rows, cols, CV_64F);
    // Create dp to store the index of best path possible for every index
    Mat dp2(rows, cols, CV_32S);
    
    // Initialize first row.
    for (int j = 0; j < cols; j++) {
        // First row valu will be same.
        dp.at<double>(0, j) = energyMap.at<double>(0, j);
    }
    
    // Fill dp1table
    for (int i = 1; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            //store the value of min Energy value from above 3 elements 
            double minEng = dp.at<double>(i-1, j);
            //store the index of min Energy value from above 3 elements 
            int indCount = j;
            
            //checking north east cases except starting 0th index.
            if (j > 0 && dp.at<double>(i-1, j-1) < minEng) {
                minEng = dp.at<double>(i-1, j-1);
                indCount = j-1;
            }
            //checking north west cases except ending 0th index. 
            if (j < cols-1 && dp.at<double>(i-1, j+1) < minEng) {
                minEng = dp.at<double>(i-1, j+1);
                indCount = j+1;
            }
            
            dp.at<double>(i, j) = energyMap.at<double>(i, j) + minEng;
            dp2.at<int>(i, j) = indCount;
        }
    }
    
    // Find minimum in last row
    // stores the min col index
    int colMinInd = 0;
    //stores the minimum value 
    double minVal = dp.at<double>(rows-1, 0);
    for (int j = 1; j < cols; j++) {
        if (dp.at<double>(rows-1, j) < minVal) {
            minVal = dp.at<double>(rows-1, j);
            colMinInd = j;
        }
    }
    
    // Create seam array
    int* rem = new int[rows];
    rem[rows-1] = colMinInd;
    for (int i = rows-2; i >= 0; i--) {
        rem[i] = dp2.at<int>(i+1, rem[i+1]);
    }

    // Remove seam
    Mat result(image.rows, image.cols-1, image.type());
    
    for (int i = 0; i < image.rows; i++) {
        int seamCol = rem[i];
        int k = 0;
        for (int j = 0; j < cols; j++) {
            if (j != seamCol) {
                Vec3b p = image.at<Vec3b>(i, j);
                result.at<Vec3b>(i, k) = p;
                k++;
            }
        }
    }
    
    delete[] rem;  // Clean up memory
    return result;
}

// Find horizontal seam with minimum energy using dynamic programming
Mat HorizontalSeamHandleFunction(const Mat &image, const Mat& energy) {
    int rows = energy.rows;
    int cols = energy.cols;
    
    // Create dp to store the (energy + best above) sum  
    Mat dp(rows, cols, CV_64F);
    // Create dp to store the index of best path possible for every index 
    Mat dp2(rows, cols, CV_32S);
    
    // Initialize first column
    for (int i = 0; i < rows; i++) {
        dp.at<double>(i, 0) = energy.at<double>(i, 0);
    }
    
    // Fill dp1table
    for (int j = 1; j < cols; j++) {
        for (int i = 0; i < rows; i++) {
            double minEng = dp.at<double>(i, j-1);
            int indCount = i;
            
            // Check upper diagonal
            if (i > 0 && dp.at<double>(i-1, j-1) < minEng) {
                minEng = dp.at<double>(i-1, j-1);
                indCount = i-1;
            }
            
            // Check lower diagonal
            if (i < rows-1 && dp.at<double>(i+1, j-1) < minEng) {
                minEng = dp.at<double>(i+1, j-1);
                indCount = i+1;
            }
            
            dp.at<double>(i, j) = energy.at<double>(i, j) + minEng;
            dp2.at<int>(i, j) = indCount;
        }
    }
    
    // Find minimum in last column
    int minRow = 0;
    double minVal = dp.at<double>(0, cols-1);
    for (int i = 1; i < rows; i++) {
        if (dp.at<double>(i, cols-1) < minVal) {
            minVal = dp.at<double>(i, cols-1);
            minRow = i;
        }
    }
    
    // Create seam array - REPLACED VectorImplementation
    int* rem = new int[cols];
    rem[cols-1] = minRow;
    for (int j = cols-2; j >= 0; j--) {
        rem[j] = dp2.at<int>(rem[j+1], j+1);
    }

    // Remove seam
    Mat result(image.rows-1, image.cols, image.type());
    
    for (int j = 0; j < cols; j++) {
        int seamRow = rem[j];
        int rowMinInd = 0;
        
        for (int i = 0; i < image.rows; i++) {
            if (i != seamRow) {
                Vec3b p = image.at<Vec3b>(i, j);
                result.at<Vec3b>(rowMinInd, j) = p;
                rowMinInd++;
            }
        }
    }
    
    // Clean up memory
    delete[] rem;  
    return result;
}

    
// Calculate energy using dual-gradient energy function
    Mat energyMapCalc(Mat& image) {
        //converting the input color image into a grayscale image.
        Mat g;
        //cvtColor -> OpenCV function for converting color spaces
        cvtColor(image, g, COLOR_BGR2GRAY);
        
        //Calculating Gradients with the Sobel Operator. -> rate of change of p intensity in both the horizontal and vertical directions.
        Mat sobelx, sobely, energy;
        //sobelx and sobely -> The output matrices that will store the gradient values.
        //CV_64F -> depth of o/p image.
        //(1, 0) for sobelx calculates the derivative in the x-direction
        //(0, 1) for sobely calculates the derivative in the y-direction 
        //3 -> default kernel size.
        Sobel(g, sobelx, CV_64F, 1, 0, 3);
        Sobel(g, sobely, CV_64F, 0, 1, 3);
        
        //combines the horizontal (sobelx) and vertical (sobely) gradients to find the overall "energy".
        // magnitude -> This OpenCV function performs the calculation square root of sum of square of each sobel.
        magnitude(sobelx, sobely, energy);
        
        return energy;
    }


int main(int argc, char* argv[]){

    // Checking if the user provided an image path or not.
    if (argc != 2) {
        cout << "Error enter correct arguments" << endl;
        return -1;
    }

    // Taking image path from command-line argument
    char *imgPath = argv[1];
    int width, height;

    // Load the image
    //Mat is data structure in OpenCv represent matrix to hoold image data.
    Mat image = imread(imgPath, IMREAD_COLOR);

    //checking the inputs and image loaded properly or not.
    //image.cols -> will return the no. of ps in column.
    //image.rows -> will return the no. of ps in rows.
    //image.empty() -> will check if the image is empty or not.
    if (image.empty() ) {
        cout << "Error"  << endl;
        return -1;
    }

    //Current Image ps
    cout << "Input Image size: " << image.cols << "x" << image.rows << endl;

    //Taking input from user
    cout << "Enter width(in ps) and height(in ps) of final image: ";
    cin >> width >> height ;

    if(width <= 0 || height <= 0 || width > image.cols || height > image.rows){
        cout << "Error: enter correct width and height.";
        return -1;
    }

    //vertical seam
    //calculating energy for each seam and removing that seam until we get the final output
    while (image.cols > width) {
        Mat energy = energyMapCalc(image);
        image = VerticalSeamHandleFunction(image,energy);
        // cout << "Removed vertical seam. Current size: " << image.cols << "x" << image.rows << endl;
        imshow("Carving...",image);
        waitKey(5);
    }

    //Horizontal
    //calculating energy for each seam and removing that seam until we get the final output
    while (image.rows > height) {
        Mat energy = energyMapCalc(image);
        image = HorizontalSeamHandleFunction(image,energy);
        // cout << "Removed horizontal seam. Current size: " << image.cols << "x" << image.rows << endl
        imshow("Carving...",image);
        waitKey(5);
    }

    destroyAllWindows();

    cout << "Output Image size: " << image.cols << "x" << image.rows << endl;
    
    // Save the result
    string optPath = "result.jpg";
    //storing the result in jpg format into result.jpg
    
    bool res;
    try {
        res = imwrite(optPath, image);
    }
    catch (const runtime_error& e) {
       cout << "Caught an exception: " << e.what() << endl;
    }

    //Check if the save operation was successful
    if (res) {
        cout << "Success : " << optPath << endl;
    } else {
        cout << "Error: Failed to save the image." << endl;
        return -1;
    }

    //displaying resulted image
    imshow("Resulted Image.....", image);
    
    //waitKey(0) -> pauses the execution and waits indefinitely until you press any key on your keyboard.
    waitKey(0);
   // destroyAllWindows() -> closes all the windows that have been created by OpenCV . It's the standard cleanup command. 
    destroyAllWindows();
    
    return 0;
}
