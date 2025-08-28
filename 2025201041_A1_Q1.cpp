#include <opencv2/opencv.hpp>
#include <iostream>
#include <cfloat> 

using namespace std;

double min(double a,double b){
    if(a<b){
        return a;
    }
    return b;
}

struct Pixel {
    unsigned char b, g, r;
};

int main() {
    string imagesrc;
    int tar_height;
    int tar_width;
    getline(cin,imagesrc);

    cin>>tar_height;
    cin.ignore();
    cin>>tar_width;
    cin.ignore();

    cv::Mat img = cv::imread(imagesrc, cv::IMREAD_COLOR);
    if (img.empty()) {
        cout << "Error: cannot open image '" << imagesrc << "'." << endl;
        return 1;
    }

    int height = img.rows;
    int width = img.cols;

    if (tar_height > height || tar_width > width) {
        cout << "Error: Target dimensions must be smaller than the original image dimensions." << endl;
        return 1;
    }

    Pixel** imageData = new Pixel*[height];
    for (int i = 0; i < height; ++i) {
        imageData[i] = new Pixel[width];
    }

    for (int row = 0; row < height; ++row) {
        for (int col = 0; col < width; ++col) {
            cv::Vec3b pixel_from_mat = img.at<cv::Vec3b>(row, col);
            imageData[row][col].b = pixel_from_mat[0];
            imageData[row][col].g = pixel_from_mat[1];
            imageData[row][col].r = pixel_from_mat[2];
        }
    }

    cout << "Image data has been loaded into our custom grid!" << endl;

    // vertical seam path
    while(width!=tar_width){

         double** energy_grid = new double*[height];
        for (int i = 0; i < height; ++i) {
            energy_grid[i] = new double[width];
        }

        for(int i=0;i<height;i++){
            for(int j=0;j<width;j++){
                if(i==0||j==0||(i==height-1)||(j==width-1)){
                    energy_grid[i][j]=1000.0;
                }
                else{
                    int db_y = int(imageData[i+1][j].b) - int(imageData[i-1][j].b);
                    int dg_y = int(imageData[i+1][j].g) - int(imageData[i-1][j].g);
                    int dr_y = int(imageData[i+1][j].r) - int(imageData[i-1][j].r);
                    int db_x = int(imageData[i][j+1].b) - int(imageData[i][j-1].b);
                    int dg_x = int(imageData[i][j+1].g) - int(imageData[i][j-1].g);
                    int dr_x = int(imageData[i][j+1].r) - int(imageData[i][j-1].r);

                    double delyaq = double(db_y*db_y + dg_y*dg_y + dr_y*dr_y);
                    double delxaq = double(db_x*db_x + dg_x*dg_x + dr_x*dr_x);
                    energy_grid[i][j]=delxaq+delyaq;
                }
            }
        }

        double** cumulative_energy = new double*[height];
        for (int i = 0; i < height; ++i) {
            cumulative_energy[i] = new double[width];
        }

        for(int i=0;i<height;i++){
            for(int j=0;j<width;j++){
                if(i==0){
                    cumulative_energy[i][j]=energy_grid[i][j];
                }
                else{
                    double p=DBL_MAX;
                    double q=DBL_MAX;
                    double r=DBL_MAX;
                    if(j-1>=0){
                        p=cumulative_energy[i-1][j-1];
                    }
                    q=cumulative_energy[i-1][j];
                    if(j+1<width){
                        r=cumulative_energy[i-1][j+1];
                    }
                    cumulative_energy[i][j]=energy_grid[i][j]+min(p,min(q,r));
                }
            }
        }

        int* ver_seampath = new int [height];

        double min_val=cumulative_energy[height-1][0];
        int min_index=0;

        for(int j=1;j<width;j++){
            if(cumulative_energy[height-1][j]<min_val){
                min_val=cumulative_energy[height-1][j];
                min_index=j;
            }
        }
        ver_seampath[height-1]=min_index;

        for(int i=height-2;i>=0;i--){
            int prev_col=ver_seampath[i+1];

            double left = DBL_MAX;
            double mid  = DBL_MAX;
            double right= DBL_MAX;

            if (prev_col-1 >= 0)    left  = cumulative_energy[i][prev_col-1];
            mid = cumulative_energy[i][prev_col];
            if (prev_col+1 < width) right = cumulative_energy[i][prev_col+1];

            if (left <= mid && left <= right)       ver_seampath[i] = prev_col - 1;
            else if (mid <= left && mid <= right)   ver_seampath[i] = prev_col;
            else                                     ver_seampath[i] = prev_col + 1;
        }

        Pixel** newImageData = new Pixel*[height];
        for (int i = 0; i < height; i++) {
            newImageData[i] = new Pixel[width - 1];
        }

        for (int i = 0; i < height; ++i) {
            int new_col = 0;
            for (int j = 0; j < width; ++j) {
                if(j==ver_seampath[i]) continue;
                newImageData[i][new_col]=imageData[i][j];
                new_col++;
            }
        }

        // cleanup
        for (int i = 0; i < height; i++) {
            delete[] imageData[i];
        }
        delete[] imageData;

        imageData = newImageData;
        width--;

        for(int i=0;i<height;i++){
            delete[] energy_grid[i];
        }
        delete[] energy_grid;

        for(int i=0;i<height;i++){
            delete[] cumulative_energy[i];
        }
        delete[] cumulative_energy;

        delete[] ver_seampath;
    }

    // horizontal seam
    while (height != tar_height) {

        double** energy_grid = new double*[height];
        for (int i = 0; i < height; ++i) {
            energy_grid[i] = new double[width];
        }

        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (i == 0 || j == 0 || (i == height - 1) || (j == width - 1)) {
                    energy_grid[i][j] = 1000.0;
                } else {
                    int db_y = int(imageData[i + 1][j].b) - int(imageData[i - 1][j].b);
                    int dg_y = int(imageData[i + 1][j].g) - int(imageData[i - 1][j].g);
                    int dr_y = int(imageData[i + 1][j].r) - int(imageData[i - 1][j].r);
                    int db_x = int(imageData[i][j + 1].b) - int(imageData[i][j - 1].b);
                    int dg_x = int(imageData[i][j + 1].g) - int(imageData[i][j - 1].g);
                    int dr_x = int(imageData[i][j + 1].r) - int(imageData[i][j - 1].r);
                    double delyaq = double(db_y*db_y + dg_y*dg_y + dr_y*dr_y);
                    double delxaq = double(db_x*db_x + dg_x*dg_x + dr_x*dr_x);
                    energy_grid[i][j] = delxaq + delyaq;
                }
            }
        }

        double** cumulative_energy = new double*[height];
        for (int i = 0; i < height; ++i) {
            cumulative_energy[i] = new double[width];
        }

        for (int j = 0; j < width; j++) {
            for (int i = 0; i < height; i++) {
                if (j == 0) {
                    cumulative_energy[i][j] = energy_grid[i][j];
                } else {
                    double p = DBL_MAX;
                    double q = DBL_MAX;
                    double r = DBL_MAX;
                    if (i - 1 >= 0) {
                        p = cumulative_energy[i - 1][j - 1];
                    }
                    q = cumulative_energy[i][j - 1];
                    if (i + 1 < height) {
                        r = cumulative_energy[i + 1][j - 1];
                    }
                    cumulative_energy[i][j] = energy_grid[i][j] + min(p, min(q, r));
                }
            }
        }

        int* hor_seampath = new int[width];
        double min_val = cumulative_energy[0][width - 1];
        int min_index = 0;

        for (int i = 1; i < height; i++) {
            if (cumulative_energy[i][width - 1] < min_val) {
                min_val = cumulative_energy[i][width - 1];
                min_index = i;
            }
        }
        hor_seampath[width - 1] = min_index;

        for (int j = width - 2; j >= 0; j--) {
            int prev_row = hor_seampath[j + 1];
            double p = DBL_MAX, q = DBL_MAX, r = DBL_MAX;

            if (prev_row > 0) p = cumulative_energy[prev_row - 1][j];
            q = cumulative_energy[prev_row][j];
            if (prev_row < height - 1) r = cumulative_energy[prev_row + 1][j];

            if (p <= q && p <= r) {
                hor_seampath[j] = prev_row - 1;
            } else if (q <= p && q <= r) {
                hor_seampath[j] = prev_row;
            } else {
                hor_seampath[j] = prev_row + 1;
            }
        }

        Pixel** newImageData = new Pixel*[height - 1];
        for (int i = 0; i < height - 1; i++) {
            newImageData[i] = new Pixel[width];
        }

        for (int j = 0; j < width; ++j) {
            int new_row = 0;
            for (int i = 0; i < height; ++i) {
                if (i == hor_seampath[j]) {
                    continue;
                }
                newImageData[new_row][j] = imageData[i][j];
                new_row++;
            }
        }

        //cleanup
        for (int i = 0; i < height; i++) { delete[] energy_grid[i]; }
        delete[] energy_grid;
        for (int i = 0; i < height; i++) { delete[] cumulative_energy[i]; }
        delete[] cumulative_energy;
        delete[] hor_seampath;
        for (int i = 0; i < height; i++) { delete[] imageData[i]; }
        delete[] imageData;

        imageData = newImageData;
        height--;
    }

    // displaying image
    cv::Mat outputImage(height, width, CV_8UC3);

    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            const Pixel &p = imageData[i][j];
            outputImage.at<cv::Vec3b>(i, j) = cv::Vec3b(p.b, p.g, p.r);
        }
    }

    bool success = cv::imwrite("output_image.png", outputImage);
    if (success) {
        std::cout << "Successfully saved the output image!" << std::endl;
    } else {
        std::cout << "Error: Failed to save the image." << std::endl;
    }

    return 0;
}
